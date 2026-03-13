#ifndef UNTURNED_SKINNEDMESHRENDERER_H
#define UNTURNED_SKINNEDMESHRENDERER_H

namespace unturned {
    namespace sdk {
        class SkinnedMeshRenderer final {
        public:
            auto GetBonesArray() -> uintptr_t {
                if (!(std::uint64_t) this)
                    return 0;
                return drv->Read<uintptr_t>((std::uint64_t) this + 0x18);
            }

            auto GetBoneCount() -> int {
                if (!(std::uint64_t) this)
                    return 0;
                auto bones_array = GetBonesArray();
                if (!bones_array) return 0;
                return drv->Read<int>(bones_array + 0x18);
            }

            auto GetBone(int index) -> TransformInternal {
                if (!(std::uint64_t) this)
                    return 0;
                auto bones_array = GetBonesArray();
                if (!bones_array) return TransformInternal(0);
                auto count = GetBoneCount();
                if (index < 0 || index >= count) return TransformInternal(0);
                auto bone_ptr = drv->Read<uintptr_t>(bones_array + 0x20 + index * 0x8);
                return TransformInternal(bone_ptr);
            }

            auto FindBone(const std::string &name) -> TransformInternal {
                if (!(std::uint64_t) this)
                    return 0;
                auto count = GetBoneCount();
                for (auto i = 0; i < count; i++) {
                    auto bone = GetBone(i);
                    if (!bone.IsValid()) continue;
                    if (bone.GetTransformName(bone.GetIndex()) == name)
                        return bone;
                }
                return TransformInternal(0);
            }

            auto GetMaterialArray() -> uintptr_t {
                if (!(std::uint64_t) this)
                    return 0;
                return drv->Read<uintptr_t>((std::uint64_t) this + 0x20);
            }

            auto GetMaterialCount() -> int {
                if (!(std::uint64_t) this)
                    return 0;
                auto mat_array = GetMaterialArray();
                if (!mat_array) return 0;
                return drv->Read<int>(mat_array + 0x18);
            }

            auto GetMaterial(int index) -> uintptr_t {
                if (!(std::uint64_t) this)
                    return 0;
                auto mat_array = GetMaterialArray();
                if (!mat_array) return 0;
                auto count = GetMaterialCount();
                if (index < 0 || index >= count) return 0;
                return drv->Read<uintptr_t>(mat_array + 0x20 + index * 0x8);
            }

            auto SetMaterial(int index, uintptr_t new_material) -> void {
                if (!(std::uint64_t) this)
                    return;
                auto mat_array = GetMaterialArray();
                if (!mat_array) return;
                auto count = GetMaterialCount();
                if (index < 0 || index >= count) return;
                drv->Write<uintptr_t>(mat_array + 0x20 + index * 0x8, new_material);
            }

            auto SetAllMaterials(uintptr_t new_material) -> void {
                if (!(std::uint64_t) this)
                    return;
                auto count = GetMaterialCount();
                for (auto i = 0; i < count; i++)
                    SetMaterial(i, new_material);
            }
        };
    }
}
#endif //UNTURNED_SKINNEDMESHRENDERER_H
