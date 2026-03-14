#ifndef UNTURNED_ZOMBIE_H
#define UNTURNED_ZOMBIE_H

namespace unturned::sdk {
    class Zombie {
    public:
        auto IsDead() -> bool {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("isDead"))->Offset();

            return drv->Read<bool>((std::uint64_t) this + offset);
        }

        auto IsVisible() -> bool {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("isVisible"))->Offset();

            return drv->Read<bool>((std::uint64_t) this + offset);
        }

        auto GetSpeciality() -> structs::EZombieSpeciality {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("speciality"))->Offset();

            return (structs::EZombieSpeciality) drv->Read<int>((std::uint64_t) this + offset);
        }

        [[nodiscard]] auto GetRightHook() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset) offset = classes::zombie->FindField(xorstr_("rightHook"))->Offset();

            std::uint64_t raw = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw) return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw + 0x10));
        }

        [[nodiscard]] auto GetRadiation() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset) offset = classes::zombie->FindField(xorstr_("radiation"))->Offset();

            std::uint64_t raw = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw) return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw + 0x10));
        }

        auto GetHeight() -> float {
            structs::EZombieSpeciality speciality = this->GetSpeciality();

            switch (speciality) {
                case structs::EZombieSpeciality::NORMAL:
                    return 4.0f;
                    break;
                case structs::EZombieSpeciality::CRAWLER:
                    return 1.5f;
                    break;
            }

            return 4.0f;
        }

        auto GetHealth() -> int {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("health"))->Offset();

            return drv->Read<int>((std::uint64_t) this + offset);
        }

        auto GetMaxHealth() -> float {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("maxHealth"))->Offset();

            return drv->Read<float>((std::uint64_t) this + offset);
        }

        auto GetLastUpdatedPosition() -> uVec3 {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("lastUpdatedPos"))->Offset();

            return drv->Read<uVec3>((std::uint64_t) this + offset);
        }

        [[nodiscard]] auto GetPlayer() -> Player * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("player"))->Offset();

            return (Player *) drv->Read<std::uint64_t>((std::uint64_t) this + offset);
        }

        [[nodiscard]] auto GetSkeleton() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("skeleton"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetEyes() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("eyes"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        auto GetFirstRenderer() -> SkinnedMeshRenderer * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("renderer_0"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return 0;

            return drv->Read<SkinnedMeshRenderer *>(ret + 0x10);
        }

        auto GetSecondRenderer() -> SkinnedMeshRenderer * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("renderer_1"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return 0;

            return (SkinnedMeshRenderer *) drv->Read<std::uint64_t>(ret + 0x10);
        }

        [[nodiscard]] auto GetSkinnedMeshRendererOne() -> SkinnedMeshRenderer * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("renderer_0"))->Offset();

            std::uint64_t managed = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!managed)
                return {};

            std::uint64_t native = drv->Read<std::uint64_t>(managed + 0x10);
            if (!native)
                return {};

            return reinterpret_cast<SkinnedMeshRenderer *>(native);
        }

        [[nodiscard]] auto GetSkinnedMeshRendererTwo() -> SkinnedMeshRenderer * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::zombie->FindField(xorstr_("renderer_1"))->Offset();

            std::uint64_t managed = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!managed)
                return {};

            std::uint64_t native = drv->Read<std::uint64_t>(managed + 0x10);
            if (!native)
                return {};

            return reinterpret_cast<SkinnedMeshRenderer *>(native);
        }

        [[nodiscard]] auto GetBounds(float expansion = 2.5f) -> BoxBounds {
            BoxBounds ret = {FLT_MAX, -FLT_MAX, FLT_MAX, -FLT_MAX};

            sdk::TransformInternal skeleton = this->GetSkeleton();
            if (!skeleton.IsValid()) return BoxBounds::null();

            uVec3 root_pos = this->GetLastUpdatedPosition();
            if (root_pos.IsZero()) return BoxBounds::null();

            for (int i = 0; i < (int) structs::BoundBones::zombie_bones.size(); i++) {
                auto j = structs::BoundBones::zombie_bones[i];
                TransformInternal transform = skeleton.GetBoneByIndex(j);
                uVec3 position = transform.Position();

                if (position.IsZero()) continue;
                if (position.DistTo(root_pos) > 8.f) continue;

                uVec2 screen;
                if (!WorldToScreen(position, screen)) continue;

                if (screen.x < ret.left) ret.left = screen.x;
                if (screen.x > ret.right) ret.right = screen.x;
                if (screen.y < ret.top) ret.top = screen.y;
                if (screen.y > ret.bottom) ret.bottom = screen.y;
                ret.on_screen = true;
            }

            if (!ret.on_screen) return BoxBounds::null();
            if (ret.left == FLT_MAX || ret.right == -FLT_MAX ||
                ret.top == FLT_MAX || ret.bottom == -FLT_MAX)
                return BoxBounds::null();

            ret.left -= expansion;
            ret.right += expansion;
            ret.top -= expansion;
            ret.bottom += expansion;

            return ret;
        }
    };
}
#endif //UNTURNED_ZOMBIE_H