#ifndef UNTURNED_TRANSFORM_H
#define UNTURNED_TRANSFORM_H

namespace unturned {
    namespace sdk {
        class TransformInternal {
#pragma region Internal Structs
            struct TransformAccess {
                uintptr_t hierarchyAddr;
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

                auto UpdateBuffer(uintptr_t address, int capacity) -> void {
                    if (capacity > this->capacity) {
                        if (buffer)
                            delete[] buffer;
                        buffer = new T[capacity];
                        this->capacity = capacity;
                    }

                    if (drv->debug)
                        ReadProcessMemory(drv->target_module, (LPVOID) address, buffer, capacity * sizeof(T), nullptr);
                    else
                        drv->ReadMemory(address, buffer, capacity * sizeof(T));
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

            inline static ResizableBuffer<TrsX> trs_buffer;
            inline static ResizableBuffer<int> parent_indices_buffer;

            uintptr_t address;
            TransformAccess transform_access;
            uintptr_t local_transforms;
            uintptr_t parent_indices;

            auto UpdateTrsXBuffer() -> void {
                int count = drv->Read<int>(transform_access.hierarchyAddr + 0x10);
                trs_buffer.UpdateBuffer(local_transforms, count);
            }

            auto UpdateParentIndicesBuffer() -> void {
                int count = drv->Read<int>(transform_access.hierarchyAddr + 0x10); // was 0x30
                parent_indices_buffer.UpdateBuffer(parent_indices, count);
            }

        public:
            TransformInternal(uintptr_t address) {
                this->address = address;
                this->transform_access = drv->Read<TransformAccess>(address + 0x38);
                this->local_transforms = drv->Read<uintptr_t>(transform_access.hierarchyAddr + 0x18);
                this->parent_indices = drv->Read<uintptr_t>(transform_access.hierarchyAddr + 0x20);
            }

            auto IsValid() -> bool {
                return address != 0;
            }

            auto LocalPosition() -> uVec3 {
                return drv->Read<TrsX>(local_transforms + transform_access.index * sizeof(TrsX)).t;
            }

            auto LocalScale() -> uVec3 {
                return drv->Read<TrsX>(local_transforms + transform_access.index * sizeof(TrsX)).s;
            }


            auto LocalRotation() -> uVec4 {
                return drv->Read<TrsX>(local_transforms + transform_access.index * sizeof(TrsX)).q;
            }

            auto SetLocalPosition(const uVec3 &pos) -> void {
                uintptr_t addr = local_transforms + transform_access.index * sizeof(TrsX);
                drv->Write<uVec3>(addr + offsetof(TrsX, t), pos);
            }

            auto WorldScale() -> uVec3 {
                UpdateTrsXBuffer();
                UpdateParentIndicesBuffer();

                auto world_scale = trs_buffer[transform_access.index].s;
                auto index = parent_indices_buffer[transform_access.index];

                while (index >= 0) {
                    auto parent = trs_buffer[index];
                    world_scale = world_scale * parent.s;
                    index = parent_indices_buffer[index];
                }

                return world_scale;
            }

            auto SetWorldScale(const uVec3 &world_scale) -> void {
                if (!IsValid()) return;

                UpdateTrsXBuffer();
                UpdateParentIndicesBuffer();

                uVec3 parent_scale = {1.f, 1.f, 1.f};
                auto index = parent_indices_buffer[transform_access.index];

                while (index >= 0) {
                    auto parent = trs_buffer[index];
                    parent_scale = parent_scale * parent.s;
                    index = parent_indices_buffer[index];
                }

                uVec3 local_scale = {
                    parent_scale.x != 0.f ? world_scale.x / parent_scale.x : 0.f,
                    parent_scale.y != 0.f ? world_scale.y / parent_scale.y : 0.f,
                    parent_scale.z != 0.f ? world_scale.z / parent_scale.z : 0.f
                };

                SetLocalScale(local_scale);
            }

            auto SetLocalScale(const uVec3 &scale) -> void {
                uintptr_t addr = local_transforms + transform_access.index * sizeof(TrsX);
                drv->Write<uVec3>(addr + offsetof(TrsX, s), scale);
            }

            auto SetLocalRotation(const uVec4 &rot) -> void {
                uintptr_t addr = local_transforms + transform_access.index * sizeof(TrsX);
                drv->Write<uVec4>(addr + offsetof(TrsX, q), rot);
            }

            auto SetWorldPosition(const uVec3 &world_position) -> void {
                if (!IsValid()) return;

                UpdateTrsXBuffer();
                UpdateParentIndicesBuffer();

                uVec3 local_pos = world_position;
                int index = parent_indices_buffer[transform_access.index];

                while (index >= 0 && index < drv->Read<int>(transform_access.hierarchyAddr + 0x10)) {
                    auto parent = trs_buffer[index];
                    local_pos = parent.q.Conjugate() * (local_pos - parent.t);
                    local_pos = local_pos / parent.s;
                    index = parent_indices_buffer[index];
                }

                SetLocalPosition(local_pos);
            }

            auto AimAt(uVec3 target_position) -> void {
                if (!IsValid()) return;

                int count = drv->Read<int>(transform_access.hierarchyAddr + 0x10);
                if (transform_access.index < 0 || transform_access.index >= count) return;

                std::vector<TrsX> local_trs(count);
                std::vector<int> local_parents(count);

                if (drv->debug) {
                    ReadProcessMemory(drv->target_module, (LPVOID) local_transforms,
                                      local_trs.data(), count * sizeof(TrsX), nullptr);
                    ReadProcessMemory(drv->target_module, (LPVOID) parent_indices,
                                      local_parents.data(), count * sizeof(int), nullptr);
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
                uVec3 forward = {0.f, 0.f, 1.f};
                uVec3 cross = forward.Cross(dir);
                float dot = forward.Dot(dir);
                float w = sqrtf(forward.LengthSqr() * dir.LengthSqr()) + dot;

                uVec4 world_rot = uVec4{cross.x, cross.y, cross.z, w}.Normalized();

                uVec4 parent_rot = {0.f, 0.f, 0.f, 1.f};
                idx = local_parents[transform_access.index];
                while (idx >= 0 && idx < count) {
                    parent_rot = local_trs[idx].q * parent_rot;
                    idx = local_parents[idx];
                }

                uVec4 local_rot = parent_rot.Conjugate() * world_rot;
                SetLocalRotation(local_rot.Normalized());
            }


            auto Position() -> uVec3 {
                int count = drv->Read<int>(transform_access.hierarchyAddr + 0x10);
                if (transform_access.index < 0 || transform_access.index >= count)
                    return {};

                trs_buffer.UpdateBuffer(local_transforms, count);
                parent_indices_buffer.UpdateBuffer(parent_indices, count);

                auto world_pos = trs_buffer[transform_access.index].t;
                auto index = parent_indices_buffer[transform_access.index];
                while (index >= 0 && index < count) {
                    auto parent = trs_buffer[index];
                    world_pos = parent.q * world_pos;
                    world_pos = world_pos * parent.s;
                    world_pos = world_pos + parent.t;
                    index = parent_indices_buffer[index];
                }
                return world_pos;
            }


            auto Rotation() -> uVec4 {
                UpdateTrsXBuffer();
                UpdateParentIndicesBuffer();

                auto world_rot = trs_buffer[transform_access.index].q;
                auto index = parent_indices_buffer[transform_access.index];
                while (index >= 0) {
                    auto parent = trs_buffer[index];
                    world_rot = parent.q * world_rot;
                    index = parent_indices_buffer[index];
                }

                return world_rot;
            }

            auto Right() -> uVec3 {
                static uVec3 right = {1, 0, 0};
                return Rotation() * right;
            }

            auto Up() -> uVec3 {
                static uVec3 up = {0, 1, 0};
                return Rotation() * up;
            }

            auto Forward() -> uVec3 {
                static uVec3 forward = {0, 0, 1};
                return Rotation() * forward;
            }

            auto TransformDirection(uVec3 local_direction) -> uVec3 {
                return Rotation() * local_direction;
            }

            auto InverseTransformDirection(uVec3 world_direction) -> uVec3 {
                return Rotation().Conjugate() * world_direction;
            }

            auto TransformPoint(uVec3 local_point) -> uVec3 {
                UpdateTrsXBuffer();
                UpdateParentIndicesBuffer();

                auto world_pos = local_point;
                auto index = transform_access.index;
                while (index >= 0) {
                    auto parent = trs_buffer[index];
                    world_pos = world_pos * parent.s;
                    world_pos = parent.q * world_pos;
                    world_pos = world_pos + parent.t;
                    index = parent_indices_buffer[index];
                }

                return world_pos;
            }

            auto GetHierarchyAddress() -> std::uint64_t {
                return transform_access.hierarchyAddr;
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

                UpdateTrsXBuffer();
                UpdateParentIndicesBuffer();

                uVec4 parent_rot = {0.f, 0.f, 0.f, 1.f};
                int index = parent_indices_buffer[transform_access.index];
                while (index >= 0) {
                    parent_rot = trs_buffer[index].q * parent_rot;
                    index = parent_indices_buffer[index];
                }

                uVec4 local_rot = parent_rot.Conjugate() * world_rot;
                SetLocalRotation(local_rot.Normalized());
            }

            auto InverseTransformPoint(uVec3 world_point) -> uVec3 {
                UpdateTrsXBuffer();
                UpdateParentIndicesBuffer();

                auto world_pos = trs_buffer[transform_access.index].t;
                auto world_rot = trs_buffer[transform_access.index].q;
                auto local_scale = trs_buffer[transform_access.index].s;

                auto index = parent_indices_buffer[transform_access.index];
                while (index >= 0) {
                    auto parent = trs_buffer[index];
                    world_pos = parent.q * world_pos;
                    world_pos = world_pos * parent.s;
                    world_pos = world_pos + parent.t;
                    world_rot = parent.q * world_rot;
                    index = parent_indices_buffer[index];
                }

                auto local = world_rot.Conjugate() * (world_point - world_pos);
                return local / local_scale;
            }

            auto GetIndex() -> int {
                return transform_access.index;
            }

            auto GetTransformName(int index) -> std::string {
                auto transform_array = drv->Read<uintptr_t>(transform_access.hierarchyAddr + 0x30);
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
                auto bone = *this;
                int count = drv->Read<int>(transform_access.hierarchyAddr + 0x10);
                if (index >= count) return TransformInternal(0);
                bone.transform_access.index = index;
                return bone;
            }

            auto Find(const std::string &name) -> TransformInternal {
                int count = drv->Read<int>(transform_access.hierarchyAddr + 0x10);
                parent_indices_buffer.UpdateBuffer(parent_indices, count);

                for (auto i = 0; i < count; i++) {
                    if (i == transform_access.index) continue;

                    auto idx = i;
                    auto is_descendant = false;
                    while (idx >= 0 && idx < count) {
                        // bounds check fixes crash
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
                static bool scanned = false;
                if (!scanned && index == 0) {
                    scanned = true;
                    for (int off = 0x18; off <= 0x60; off += 0x8) {
                        auto arr = drv->Read<uintptr_t>(transform_access.hierarchyAddr + off);
                        auto elem = drv->Read<uintptr_t>(arr + 0x20); // first element
                        auto native = drv->Read<uintptr_t>(elem + 0x10);
                        auto go = drv->Read<uintptr_t>(native + 0x10);
                        auto str = drv->Read<uintptr_t>(go + 0x60);
                        auto len = drv->Read<int>(str + 0x10);
                    }
                }

                auto transform_array = drv->Read<uintptr_t>(transform_access.hierarchyAddr + 0x28);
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
}

#endif //UNTURNED_TRANSFORM_H
