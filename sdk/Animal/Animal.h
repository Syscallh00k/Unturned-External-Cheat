#ifndef UNTURNED_ANIMAL_H
#define UNTURNED_ANIMAL_H

namespace unturned::sdk {
    class Animal {
    public:
        [[nodiscard]] auto GetSkeleton() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::animal->FindField(xorstr_("skeleton"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetAnimalAsset() -> AnimalAsset * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::animal->FindField(xorstr_("_asset"))->Offset();

            std::uint64_t raw = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw)
                return 0;

            return (AnimalAsset *) raw;
        }

        [[nodiscard]] auto GetLastUpdatedPosition() -> uVec3 {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return uVec3();

            if (!offset)
                offset = classes::animal->FindField(xorstr_("lastUpdatedPos"))->Offset();


            return drv->Read<uVec3>((std::uint64_t) this + offset);
        }

        auto GetHealth() -> int {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::animal->FindField(xorstr_("health"))->Offset();

            return drv->Read<int>((std::uint64_t) this + offset);
        }

        auto GetIsDead() -> bool {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::animal->FindField(xorstr_("isDead"))->Offset();

            return drv->Read<bool>((std::uint64_t) this + offset);
        }

        [[nodiscard]] auto GetFirstRenderer() -> SkinnedMeshRenderer * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::animal->FindField(xorstr_("renderer_0"))->Offset();

            std::uint64_t managed = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!managed)
                return {};

            std::uint64_t native = drv->Read<std::uint64_t>(managed + 0x10);
            if (!native)
                return {};

            return reinterpret_cast<SkinnedMeshRenderer *>(native);
        }

        [[nodiscard]] auto GetSecondRenderer() -> SkinnedMeshRenderer * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::animal->FindField(xorstr_("renderer_1"))->Offset();

            std::uint64_t managed = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!managed)
                return {};

            std::uint64_t native = drv->Read<std::uint64_t>(managed + 0x10);
            if (!native)
                return {};

            return reinterpret_cast<SkinnedMeshRenderer *>(native);
        }

        [[nodiscord]] auto GetBounds(float expansion = 1.0f) -> BoxBounds {
            BoxBounds ret = {FLT_MAX, FLT_MIN, FLT_MAX, FLT_MIN};
            sdk::TransformInternal skeleton = this->GetSkeleton();

            if (!skeleton.IsValid()) return BoxBounds::null();

            for (auto j: structs::BoundBones::animal_bones) {
                TransformInternal transform = skeleton.GetBoneByIndex(j);
                uVec3 position = transform.Position();
                uVec2 screen;

                if (WorldToScreen(position, screen) && !screen.IsZero()) {
                    uVec2 bone_screen = screen;

                    if (bone_screen.x < ret.left)
                        ret.left = bone_screen.x;
                    if (bone_screen.x > ret.right)
                        ret.right = bone_screen.x;
                    if (bone_screen.y < ret.top)
                        ret.top = bone_screen.y;
                    if (bone_screen.y > ret.bottom)
                        ret.bottom = bone_screen.y;
                    ret.on_screen = true;
                }
            }


            if (ret.left == FLT_MAX)
                return BoxBounds::null();
            if (ret.right == FLT_MIN)
                return BoxBounds::null();
            if (ret.top == FLT_MAX)
                return BoxBounds::null();
            if (ret.bottom == FLT_MIN)
                return BoxBounds::null();

            ret.left -= expansion;
            ret.right += expansion;
            ret.top -= expansion;
            ret.bottom += expansion;

            return ret;
        }
    };
}
#endif //UNTURNED_ANIMAL_H