#ifndef UNTURNED_GAMEOBJECT_H
#define UNTURNED_GAMEOBJECT_H

namespace unturned::sdk {
    class GameObject {
    public:
        [[nodiscard]] auto GetTransform() -> TransformInternal {
            if (!(std::uint64_t) this) return 0;
            std::uint64_t component_array = drv->Read<std::uint64_t>((std::uint64_t) this + 0x30);
            printf("component_array = %llx\n", (std::uint64_t) this);
            if (!component_array) return 0;
            std::uint64_t transform_component = drv->Read<std::uint64_t>(component_array + 0x8);
            return TransformInternal(drv->Read<std::uint64_t>(transform_component + 0x38));
        }

        [[nodiscard]] auto GetComponentCount() -> int {
            if (!(std::uint64_t) this) return 0;
            return (int) drv->Read<std::uint64_t>((std::uint64_t) this + 0x40);
        }

        [[nodiscard]] auto GetComponentPtr(int index) -> std::uint64_t {
            if (!(std::uint64_t) this) return 0;
            std::uint64_t comp_array = drv->Read<std::uint64_t>((std::uint64_t) this + 0x30);
            if (!comp_array) return 0;
            return drv->Read<std::uint64_t>(comp_array + 0x8 + index * 0x10);
        }

        [[nodiscard]] auto GetComponents() -> std::vector<Component *> {
            if (!(std::uint64_t) this) return {};
            std::vector<Component *> ret_list{};
            auto comp_list = drv->Read<uintptr_t>((std::uint64_t) this + 0x30);
            int count = GetComponentCount();
            for (int i = 0; i < count && i < 32; i++) {
                auto component = drv->Read<uintptr_t>(comp_list + 0x8 + i * 0x10);
                if (!component) continue;
                ret_list.push_back((Component *) component);
            }
            return ret_list;
        }

        [[nodiscard]] auto IsSameHierarchy(GameObject *other) -> bool {
            if (!other) return false;
            auto t1 = GetTransform();
            auto t2 = other->GetTransform();
            if (!t1.IsValid() || !t2.IsValid()) return false;
            return t1.GetHierarchyAddress() == t2.GetHierarchyAddress();
        }

        [[nodiscard]] auto IsChildOf(GameObject *potential_parent) -> bool {
            if (!potential_parent) return false;
            auto child_transform = GetTransform();
            auto parent_transform = potential_parent->GetTransform();
            if (!child_transform.IsValid() || !parent_transform.IsValid()) return false;
            return child_transform.IsChildOf(parent_transform);
        }

        [[nodiscard]] auto GetComponentsInChildren() -> std::vector<std::uint64_t> {
            std::vector<std::uint64_t> result;
            CollectComponentsRecursive((std::uint64_t) this, result, 0);
            return result;
        }

        static auto CollectComponentsRecursive(std::uint64_t native_go, std::vector<std::uint64_t> &out,
                                               int depth) -> void {
            if (!native_go || depth > 16) return;

            std::uint64_t comp_array = drv->Read<std::uint64_t>(native_go + 0x30);
            if (!comp_array) return;

            std::uint64_t comp_count = drv->Read<std::uint64_t>(native_go + 0x40);

            std::uint64_t transform_native = 0;

            for (std::uint64_t i = 0; i < comp_count && i < 32; i++) {
                std::uint64_t comp = drv->Read<std::uint64_t>(comp_array + 0x8 + i * 0x10);
                if (!comp) continue;

                if (i == 0) transform_native = comp;
                else out.push_back(comp);
            }

            if (!transform_native) return;

            std::uint64_t child_array = drv->Read<std::uint64_t>(transform_native + 0x70);
            std::uint64_t child_count = drv->Read<std::uint64_t>(transform_native + 0x80);

            if (!child_array || !child_count || child_count > 512) return;

            for (std::uint64_t i = 0; i < child_count; i++) {
                std::uint64_t child_transform = drv->Read<std::uint64_t>(child_array + i * 0x8);
                if (!child_transform) continue;

                std::uint64_t child_go = drv->Read<std::uint64_t>(child_transform + 0x30);
                if (!child_go) continue;

                CollectComponentsRecursive(child_go, out, depth + 1);
            }
        }

        [[nodiscard]] auto GetComponentByTypeID(int type_id) -> std::uint64_t {
            if (!(std::uint64_t) this) return 0;

            std::uint64_t comp_array = drv->Read<std::uint64_t>((std::uint64_t) this + 0x30);
            if (!comp_array) return 0;

            int count = GetComponentCount();

            for (int i = 0; i < count && i < 32; i++) {
                std::uint32_t entry_type = drv->Read<std::uint32_t>(comp_array + i * 0x10);
                if ((int) entry_type == type_id) {
                    return drv->Read<std::uint64_t>(comp_array + i * 0x10 + 0x08);
                }
            }
            return 0;
        }

        [[nodiscard]] auto GetSkinnedMeshRenderer() -> sdk::SkinnedMeshRenderer * {
            static int smr_type_id = -1;
            if (smr_type_id == -1)
                smr_type_id = encryption::mono::FindTypeID(xorstr_("SkinnedMeshRenderer"));
            if (smr_type_id == -1) return nullptr;

            std::uint64_t comp = GetComponentByTypeID(smr_type_id);
            return comp ? (sdk::SkinnedMeshRenderer *) comp : nullptr;
        }

        [[nodiscard]] auto GetRenderer() -> std::uint64_t {
            static int renderer_type_id = -1;
            if (renderer_type_id == -1)
                renderer_type_id = encryption::mono::FindTypeID(xorstr_("Renderer"));
            if (renderer_type_id == -1) return 0;
            return GetComponentByTypeID(renderer_type_id);
        }
    };
}
#endif //UNTURNED_GAMEOBJECT_H
