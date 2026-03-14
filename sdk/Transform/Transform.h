#ifndef UNTURNED_TRANSFORM_H
#define UNTURNED_TRANSFORM_H

namespace unturned::sdk {
    class TransformInternal {
#pragma region Internal Structs
        struct TransformAccess {
            uintptr_t hierarchy_addr;
            int index;
        };

        class TrsX {
        public:
            uVec3 t;

        private:
            char pad_000c[4];

        public:
            uVec4 q;
            uVec3 s;

        private:
            char pad_0014[4];
        };
#pragma endregion

#pragma region List
        template<typename T>
        class ResizableBuffer {
        public:
            T *buffer;
            int capacity;

            ResizableBuffer() : buffer(nullptr), capacity(100) {
                buffer = new T[capacity];
            }

            auto UpdateBuffer(uintptr_t address, int cap) -> void {
                if (cap > this->capacity) {
                    if (buffer) delete[] buffer;
                    buffer = new T[cap];
                    this->capacity = cap;
                }
                if (drv->debug)
                    ReadProcessMemory(drv->target_module, (LPVOID) address, buffer, cap * sizeof(T), nullptr);
                else
                    drv->ReadMemory(address, buffer, cap * sizeof(T));
            }

            T &operator[](int index) {
                if (index < 0 || index >= capacity) {
                    Log::Message(Log::Error, xorstr_("[ResizableBuffer] Index Out Of Bounds: %d / %d"), index,
                                 capacity);
                    static T dummy{};
                    return dummy;
                }
                return buffer[index];
            }
        };
#pragma endregion

        inline static thread_local ResizableBuffer<TrsX> trs_buffer;
        inline static thread_local ResizableBuffer<int> parent_indices_buffer;

        uintptr_t address;
        TransformAccess transform_access;
        uintptr_t local_transforms;
        uintptr_t parent_indices;

        auto UpdateTrsBuffer() -> void {
            int count = drv->Read<int>(transform_access.hierarchy_addr + 0x10);
            trs_buffer.UpdateBuffer(local_transforms, count);
        }

        auto UpdateParentIndicesBuffer() -> void {
            int count = drv->Read<int>(transform_access.hierarchy_addr + 0x10);
            parent_indices_buffer.UpdateBuffer(parent_indices, count);
        }

    public:
        TransformInternal(uintptr_t addr) {
            this->address = addr;
            this->transform_access = drv->Read<TransformAccess>(addr + 0x38);
            this->local_transforms = drv->Read<uintptr_t>(transform_access.hierarchy_addr + 0x18);
            this->parent_indices = drv->Read<uintptr_t>(transform_access.hierarchy_addr + 0x20);
        }

        auto IsValid() -> bool {
            return address != 0 && transform_access.hierarchy_addr != 0;
        }

        auto GetParent() -> TransformInternal {
            if (!IsValid()) return TransformInternal(0);
            int parent_idx = drv->Read<int>(parent_indices + transform_access.index * sizeof(int));
            if (parent_idx < 0) return TransformInternal(0);
            auto t = *this;
            t.transform_access.index = parent_idx;
            return t;
        }

        auto IsChildOf(const TransformInternal &potential_parent) -> bool {
            if (!potential_parent.address) return false;
            if (transform_access.hierarchy_addr != potential_parent.transform_access.hierarchy_addr) return false;
            int count = drv->Read<int>(transform_access.hierarchy_addr + 0x10);
            if (count <= 0 || count > 4096) return false;
            parent_indices_buffer.UpdateBuffer(parent_indices, count);
            int idx = parent_indices_buffer[transform_access.index];
            for (int depth = 0; depth < 32 && idx >= 0; depth++) {
                if (idx == potential_parent.transform_access.index) return true;
                idx = parent_indices_buffer[idx];
            }
            return false;
        }

        auto GetLocalPosition() -> uVec3 {
            return drv->Read<TrsX>(local_transforms + transform_access.index * sizeof(TrsX)).t;
        }

        auto GetLocalScale() -> uVec3 {
            return drv->Read<TrsX>(local_transforms + transform_access.index * sizeof(TrsX)).s;
        }

        auto GetLocalRotation() -> uVec4 {
            return drv->Read<TrsX>(local_transforms + transform_access.index * sizeof(TrsX)).q;
        }

        auto SetLocalPosition(const uVec3 &pos) -> void {
            uintptr_t addr = local_transforms + transform_access.index * sizeof(TrsX);
            drv->Write<uVec3>(addr + offsetof(TrsX, t), pos);
        }

        auto SetLocalScale(const uVec3 &scale) -> void {
            uintptr_t addr = local_transforms + transform_access.index * sizeof(TrsX);
            drv->Write<uVec3>(addr + offsetof(TrsX, s), scale);
        }

        auto SetLocalRotation(const uVec4 &rot) -> void {
            uintptr_t addr = local_transforms + transform_access.index * sizeof(TrsX);
            drv->Write<uVec4>(addr + offsetof(TrsX, q), rot);
        }

        auto GetWorldScale() -> uVec3 {
            UpdateTrsBuffer();
            UpdateParentIndicesBuffer();
            auto world_s = trs_buffer[transform_access.index].s;
            auto idx = parent_indices_buffer[transform_access.index];
            while (idx >= 0) {
                world_s = world_s * trs_buffer[idx].s;
                idx = parent_indices_buffer[idx];
            }
            return world_s;
        }

        auto SetWorldScale(const uVec3 &world_s) -> void {
            if (!IsValid()) return;
            UpdateTrsBuffer();
            UpdateParentIndicesBuffer();
            uVec3 parent_scale = {1.f, 1.f, 1.f};
            auto idx = parent_indices_buffer[transform_access.index];
            while (idx >= 0) {
                parent_scale = parent_scale * trs_buffer[idx].s;
                idx = parent_indices_buffer[idx];
            }
            SetLocalScale({
                parent_scale.x != 0.f ? world_s.x / parent_scale.x : 0.f,
                parent_scale.y != 0.f ? world_s.y / parent_scale.y : 0.f,
                parent_scale.z != 0.f ? world_s.z / parent_scale.z : 0.f
            });
        }

        auto SetWorldPosition(const uVec3 &world_pos) -> void {
            if (!IsValid()) return;
            UpdateTrsBuffer();
            UpdateParentIndicesBuffer();
            uVec3 local_pos = world_pos;
            int count = drv->Read<int>(transform_access.hierarchy_addr + 0x10);
            int idx = parent_indices_buffer[transform_access.index];
            while (idx >= 0 && idx < count) {
                auto parent = trs_buffer[idx];
                local_pos = parent.q.Conjugate() * (local_pos - parent.t);
                local_pos = local_pos / parent.s;
                idx = parent_indices_buffer[idx];
            }
            SetLocalPosition(local_pos);
        }

        auto SetWorldRotation(const uVec3 &euler_degrees) -> void {
            if (!IsValid()) return;
            float rx = euler_degrees.x * (3.14159265f / 180.f) * 0.5f;
            float ry = euler_degrees.y * (3.14159265f / 180.f) * 0.5f;
            float rz = euler_degrees.z * (3.14159265f / 180.f) * 0.5f;
            uVec4 world_rot = uVec4(
                sinf(rx) * cosf(ry) * cosf(rz) + cosf(rx) * sinf(ry) * sinf(rz),
                cosf(rx) * sinf(ry) * cosf(rz) - sinf(rx) * cosf(ry) * sinf(rz),
                cosf(rx) * cosf(ry) * sinf(rz) - sinf(rx) * sinf(ry) * cosf(rz),
                cosf(rx) * cosf(ry) * cosf(rz) + sinf(rx) * sinf(ry) * sinf(rz)
            ).Normalized();
            UpdateTrsBuffer();
            UpdateParentIndicesBuffer();
            uVec4 parent_rot = {0.f, 0.f, 0.f, 1.f};
            int idx = parent_indices_buffer[transform_access.index];
            while (idx >= 0) {
                parent_rot = trs_buffer[idx].q * parent_rot;
                idx = parent_indices_buffer[idx];
            }
            SetLocalRotation((parent_rot.Conjugate() * world_rot).Normalized());
        }

        auto AimAt(uVec3 target_position) -> void {
            if (!IsValid()) return;
            int count = drv->Read<int>(transform_access.hierarchy_addr + 0x10);
            if (transform_access.index < 0 || transform_access.index >= count) return;
            std::vector<TrsX> local_trs(count);
            std::vector<int> local_parents(count);
            if (drv->debug) {
                ReadProcessMemory(drv->target_module, (LPVOID) local_transforms, local_trs.data(), count * sizeof(TrsX),
                                  nullptr);
                ReadProcessMemory(drv->target_module, (LPVOID) parent_indices, local_parents.data(),
                                  count * sizeof(int), nullptr);
            } else {
                drv->ReadMemory(local_transforms, local_trs.data(), count * sizeof(TrsX));
                drv->ReadMemory(parent_indices, local_parents.data(), count * sizeof(int));
            }
            uVec3 current_pos = local_trs[transform_access.index].t;
            int idx = local_parents[transform_access.index];
            while (idx >= 0 && idx < count) {
                auto &p = local_trs[idx];
                current_pos = p.q * current_pos * p.s + p.t;
                idx = local_parents[idx];
            }
            uVec3 dir = (target_position - current_pos).Normalized();
            uVec3 fwd = {0.f, 0.f, 1.f};
            uVec3 cross = fwd.Cross(dir);
            float dot = fwd.Dot(dir);
            float w = sqrtf(fwd.LengthSqr() * dir.LengthSqr()) + dot;
            uVec4 world_rot = uVec4{cross.x, cross.y, cross.z, w}.Normalized();
            uVec4 parent_rot = {0.f, 0.f, 0.f, 1.f};
            idx = local_parents[transform_access.index];
            while (idx >= 0 && idx < count) {
                parent_rot = local_trs[idx].q * parent_rot;
                idx = local_parents[idx];
            }
            SetLocalRotation((parent_rot.Conjugate() * world_rot).Normalized());
        }

        template<typename T>
        [[nodiscard]] auto FindComponentsByName(const std::string &comp_name) -> std::vector<T> {
            std::unordered_map<std::uint32_t, std::string> type_names;

            std::uint64_t type_manager = drv->Read<std::uint64_t>(global::unity_player + offsets::unity::type_manager);
            if (type_manager) {
                std::uint64_t table_ptr = drv->Read<std::uint64_t>(type_manager + 0x18);
                std::uint32_t cap = drv->Read<std::uint32_t>(type_manager + 0x20) + 1;

                for (std::uint32_t i = 0; i < cap && i < 4096; i++) {
                    std::uint64_t entry = table_ptr + i * 0x18;
                    std::uint32_t hash = drv->Read<std::uint32_t>(entry);
                    if (!hash || hash == 0xFFFFFFFF) continue;

                    std::uint64_t name_ptr = drv->Read<std::uint64_t>(entry + 0x08);
                    std::uint64_t rtti_ptr = drv->Read<std::uint64_t>(entry + 0x10);
                    if (!name_ptr || !rtti_ptr) continue;

                    std::uint32_t type_id = drv->Read<std::uint32_t>(rtti_ptr + 0x30);
                    std::string name = drv->ReadCharString(name_ptr);
                    if (!name.empty()) type_names[type_id] = name;
                }
            }

            std::vector<T> result;
            if (!address) return result;

            auto try_get = [&](std::uint64_t go) {
                if (!go) return;
                std::uint64_t entries = drv->Read<std::uint64_t>(go + 0x30);
                std::uint64_t count = drv->Read<std::uint64_t>(go + 0x40);
                if (!entries || !count || count > 64) return;

                for (std::uint64_t i = 0; i < count; i++) {
                    std::uint32_t type = drv->Read<std::uint32_t>(entries + i * 0x10);
                    std::uint64_t ptr = drv->Read<std::uint64_t>(entries + i * 0x10 + 0x08);
                    if (!ptr) continue;

                    auto it = type_names.find(type);
                    if (it != type_names.end() && it->second == comp_name)
                        result.push_back((T) ptr);
                }
            };

            try_get(drv->Read<std::uint64_t>(address + 0x30));

            std::uint64_t child_array = drv->Read<std::uint64_t>(address + 0x70);
            std::uint64_t child_count = drv->Read<std::uint64_t>(address + 0x80);

            for (std::uint64_t i = 0; i < child_count && i < 64; i++) {
                std::uint64_t child_transform = drv->Read<std::uint64_t>(child_array + i * 0x8);
                if (!child_transform) continue;
                std::uint64_t child_go = drv->Read<std::uint64_t>(child_transform + 0x30);
                if (!child_go) continue;
                try_get(child_go);
            }

            return result;
        }

        auto DumpComponentNames() -> void {
            std::unordered_map<std::uint32_t, std::string> type_names;

            std::uint64_t type_manager = drv->Read<std::uint64_t>(global::unity_player + offsets::unity::type_manager);
            if (type_manager) {
                std::uint64_t table_ptr = drv->Read<std::uint64_t>(type_manager + 0x18);
                std::uint32_t cap = drv->Read<std::uint32_t>(type_manager + 0x20) + 1;

                for (std::uint32_t i = 0; i < cap && i < 4096; i++) {
                    std::uint64_t entry = table_ptr + i * 0x18;
                    std::uint32_t hash = drv->Read<std::uint32_t>(entry);
                    if (!hash || hash == 0xFFFFFFFF) continue;

                    std::uint64_t name_ptr = drv->Read<std::uint64_t>(entry + 0x08);
                    std::uint64_t rtti_ptr = drv->Read<std::uint64_t>(entry + 0x10);
                    if (!name_ptr || !rtti_ptr) continue;

                    std::uint32_t type_id = drv->Read<std::uint32_t>(rtti_ptr + 0x30);
                    std::string name = drv->ReadCharString(name_ptr);
                    if (!name.empty()) type_names[type_id] = name;
                }
            }

            if (!address) return;

            int go_index = 0;

            auto dump_go = [&](std::uint64_t go) {
                if (!go) return;
                std::uint64_t entries = drv->Read<std::uint64_t>(go + 0x30);
                std::uint64_t count = drv->Read<std::uint64_t>(go + 0x40);
                if (!entries || !count || count > 64) return;

                Log::Message(Log::Information, xorstr_("[GO %d] go=0x%llX\n"), 1, 1, go_index++, go);

                for (std::uint64_t i = 0; i < count; i++) {
                    std::uint32_t type = drv->Read<std::uint32_t>(entries + i * 0x10);
                    std::uint64_t ptr = drv->Read<std::uint64_t>(entries + i * 0x10 + 0x08);
                    auto it = type_names.find(type);
                    std::string name = (it != type_names.end()) ? it->second : "unknown";
                    Log::Message(Log::Information, xorstr_("  [%llu] type=%u name=\"%s\" ptr=0x%llX\n"), 1, 1, i, type,
                                 name.c_str(), ptr);
                }
            };

            dump_go(drv->Read<std::uint64_t>(address + 0x30));

            std::uint64_t child_array = drv->Read<std::uint64_t>(address + 0x70);
            std::uint64_t child_count = drv->Read<std::uint64_t>(address + 0x80);

            for (std::uint64_t i = 0; i < child_count && i < 64; i++) {
                std::uint64_t child_transform = drv->Read<std::uint64_t>(child_array + i * 0x8);
                if (!child_transform) continue;
                std::uint64_t child_go = drv->Read<std::uint64_t>(child_transform + 0x30);
                if (!child_go) continue;
                dump_go(child_go);
            }
        }

        auto Position() -> uVec3 {
            int count = drv->Read<int>(transform_access.hierarchy_addr + 0x10);
            if (transform_access.index < 0 || transform_access.index >= count) return {};
            trs_buffer.UpdateBuffer(local_transforms, count);
            parent_indices_buffer.UpdateBuffer(parent_indices, count);
            auto world_pos = trs_buffer[transform_access.index].t;
            auto idx = parent_indices_buffer[transform_access.index];
            while (idx >= 0 && idx < count) {
                auto parent = trs_buffer[idx];
                world_pos = parent.q * world_pos;
                world_pos = world_pos * parent.s;
                world_pos = world_pos + parent.t;
                idx = parent_indices_buffer[idx];
            }
            return world_pos;
        }

        auto Rotation() -> uVec4 {
            UpdateTrsBuffer();
            UpdateParentIndicesBuffer();
            auto world_rot = trs_buffer[transform_access.index].q;
            auto idx = parent_indices_buffer[transform_access.index];
            while (idx >= 0) {
                world_rot = trs_buffer[idx].q * world_rot;
                idx = parent_indices_buffer[idx];
            }
            return world_rot;
        }

        auto Right() -> uVec3 {
            static uVec3 r = {1, 0, 0};
            return Rotation() * r;
        }

        auto Up() -> uVec3 {
            static uVec3 u = {0, 1, 0};
            return Rotation() * u;
        }

        auto Forward() -> uVec3 {
            static uVec3 f = {0, 0, 1};
            return Rotation() * f;
        }

        auto TransformDirection(uVec3 local_dir) -> uVec3 {
            return Rotation() * local_dir;
        }

        auto InverseTransformDirection(uVec3 world_dir) -> uVec3 {
            return Rotation().Conjugate() * world_dir;
        }

        auto TransformPoint(uVec3 local_point) -> uVec3 {
            UpdateTrsBuffer();
            UpdateParentIndicesBuffer();
            auto world_pos = local_point;
            auto idx = transform_access.index;
            while (idx >= 0) {
                auto parent = trs_buffer[idx];
                world_pos = world_pos * parent.s;
                world_pos = parent.q * world_pos;
                world_pos = world_pos + parent.t;
                idx = parent_indices_buffer[idx];
            }
            return world_pos;
        }

        auto InverseTransformPoint(uVec3 world_point) -> uVec3 {
            UpdateTrsBuffer();
            UpdateParentIndicesBuffer();
            auto world_pos = trs_buffer[transform_access.index].t;
            auto world_rot = trs_buffer[transform_access.index].q;
            auto local_s = trs_buffer[transform_access.index].s;
            auto idx = parent_indices_buffer[transform_access.index];
            while (idx >= 0) {
                auto parent = trs_buffer[idx];
                world_pos = parent.q * world_pos;
                world_pos = world_pos * parent.s;
                world_pos = world_pos + parent.t;
                world_rot = parent.q * world_rot;
                idx = parent_indices_buffer[idx];
            }
            return world_rot.Conjugate() * (world_point - world_pos) / local_s;
        }

        auto GetHierarchyAddress() -> std::uint64_t {
            return transform_access.hierarchy_addr;
        }

        auto GetIndex() -> int {
            return transform_access.index;
        }

        auto GetTransformName(int index) -> std::string {
            auto transform_array = drv->Read<uintptr_t>(transform_access.hierarchy_addr + 0x30);
            auto managed_transform = drv->Read<uintptr_t>(transform_array + index * 0x8);
            if (!managed_transform) return {};
            char name_buf[256] = {};
            if (drv->debug)
                ReadProcessMemory(drv->target_module, (LPVOID) (managed_transform + 0x218), name_buf, 255, nullptr);
            else
                drv->ReadMemory((managed_transform + 0x218), name_buf, 255);
            return std::string(name_buf);
        }

        inline static std::unordered_map<std::string, int> bone_indices;

        auto GetBone(const std::string &name) -> TransformInternal {
            auto it = bone_indices.find(name);
            if (it == bone_indices.end()) return TransformInternal(0);
            auto bone = *this;
            bone.transform_access.index = it->second;
            return bone;
        }

        auto GetBoneByIndex(int index) -> TransformInternal {
            int count = drv->Read<int>(transform_access.hierarchy_addr + 0x10);
            if (index >= count) return TransformInternal(0);
            auto bone = *this;
            bone.transform_access.index = index;
            return bone;
        }

        auto Find(const std::string &name) -> TransformInternal {
            int count = drv->Read<int>(transform_access.hierarchy_addr + 0x10);
            parent_indices_buffer.UpdateBuffer(parent_indices, count);
            for (int i = 0; i < count; i++) {
                if (i == transform_access.index) continue;
                int idx = i;
                bool is_descendant = false;
                while (idx >= 0 && idx < count) {
                    if (idx == transform_access.index) {
                        is_descendant = true;
                        break;
                    }
                    idx = parent_indices_buffer[idx];
                }
                if (!is_descendant) continue;
                if (GetTransformName(i) == name) {
                    auto bone = *this;
                    bone.transform_access.index = i;
                    return bone;
                }
            }
            return TransformInternal(0);
        }

        auto GetTransformNameDebug(int index) -> std::string {
            auto transform_array = drv->Read<uintptr_t>(transform_access.hierarchy_addr + 0x28);
            auto managed_transform = drv->Read<uintptr_t>(transform_array + 0x20 + index * 0x8);
            auto native_object = drv->Read<uintptr_t>(managed_transform + 0x10);
            auto game_object = drv->Read<uintptr_t>(native_object + 0x10);
            auto mono_string = drv->Read<uintptr_t>(game_object + 0x60);
            auto length = drv->Read<int>(mono_string + 0x10);
            if (length <= 0 || length > 256) return {};
            auto w_name = std::wstring(length, 0);
            if (drv->debug)
                ReadProcessMemory(drv->target_module, (LPVOID) (mono_string + 0x14), w_name.data(), length * 2,
                                  nullptr);
            else
                drv->ReadMemory((std::uint64_t) (mono_string + 0x14), w_name.data(), length * 2);
            return std::string(w_name.begin(), w_name.end());
        }
    };
}
#endif //UNTURNED_TRANSFORM_H
