#ifndef UNTURNED_PLAYERANIMATOR_H
#define UNTURNED_PLAYERANIMATOR_H

namespace unturned::sdk {
    class PlayerAnimator {
    public:
        [[nodiscard]] auto GetCharacterAnimator() -> CharacterAnimator * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::player_animator->FindField(xorstr_("firstAnimator"))->Offset();

            CharacterAnimator *ret = drv->Read<CharacterAnimator *>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return ret;
        }

        [[nodiscard]] auto GetFirstSkeleton() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::player_animator->FindField(xorstr_("_firstSkeleton"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetThirdSkeleton() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::player_animator->FindField(xorstr_("_thirdSkeleton"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetViewModelCameraTransform() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::player_animator->FindField(xorstr_("viewmodelCameraTransform"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetThirdRendererFirst() -> SkinnedMeshRenderer * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::player_animator->FindField(xorstr_("thirdRenderer_0"))->Offset();

            std::uint64_t managed = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!managed)
                return {};

            std::uint64_t native = drv->Read<std::uint64_t>(managed + 0x10);
            if (!native)
                return {};

            return reinterpret_cast<SkinnedMeshRenderer *>(native);
        }

        [[nodiscard]] auto GetThirdRendererSecond() -> SkinnedMeshRenderer * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::player_animator->FindField(xorstr_("thirdRenderer_1"))->Offset();

            std::uint64_t managed = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!managed)
                return {};

            std::uint64_t native = drv->Read<std::uint64_t>(managed + 0x10);
            if (!native)
                return {};

            return reinterpret_cast<SkinnedMeshRenderer *>(native);
        }

        [[nodiscard]] auto GetFirstRenderer() -> SkinnedMeshRenderer * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::player_animator->FindField(xorstr_("firstRenderer_0"))->Offset();

            std::uint64_t managed = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!managed)
                return {};

            std::uint64_t native = drv->Read<std::uint64_t>(managed + 0x10);
            if (!native)
                return {};

            return reinterpret_cast<SkinnedMeshRenderer *>(native);
        }

        auto GetDesiredViewmodelCameraLocalPosition() -> uVec3 {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::player_animator->FindField(xorstr_("desiredViewmodelCameraLocalPosition"))->
                        Offset();

            return drv->Read<uVec3>((std::uint64_t) this + offset);
        }

        auto GetViewmodelCameraLocalPosition() -> uVec3 {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::player_animator->FindField(xorstr_("viewmodelCameraLocalPosition"))->Offset();

            return drv->Read<uVec3>((std::uint64_t) this + offset);
        }

        auto SetScopeSway(uVec3 sway) -> void {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return;

            if (!offset) {
                offset = classes::player_animator->FindField(xorstr_("scopeSway"))->Offset();
            }
            drv->Write<uVec3>((std::uint64_t) this + offset, sway);
        }

        auto SetLean(int value) -> void {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return;

            if (!offset) {
                offset = classes::player_animator->FindField(xorstr_("_lean"))->Offset();
            }
            drv->Write<int>((std::uint64_t) this + offset, value);
        }

        auto SetGesture(structs::EPlayerGesture gesture) -> void {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return;

            if (!offset) {
                offset = classes::player_animator->FindField(xorstr_("_gesture"))->Offset();
            }
            drv->Write<int>((std::uint64_t) this + offset, gesture);
        }

        [[nodiscard]] auto GetBounds(float expansion = 2.0f) -> BoxBounds {
            BoxBounds ret = {FLT_MAX, -FLT_MAX, FLT_MAX, -FLT_MAX};

            sdk::TransformInternal skeleton = this->GetThirdSkeleton();
            if (!skeleton.IsValid()) return BoxBounds::null();

            for (auto j: structs::BoundBones::player_bones) {
                TransformInternal transform = skeleton.GetBoneByIndex(j);
                if (!transform.IsValid()) continue;

                uVec3 position = transform.Position();
                if (position.IsZero()) continue;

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
#endif //UNTURNED_PLAYERANIMATOR_H
