#ifndef UNTURNED_PLAYERANIMATOR_H
#define UNTURNED_PLAYERANIMATOR_H

namespace unturned {
    namespace sdk {
        class PlayerAnimator final {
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

            [[nodiscard]] auto GetSkinnedMeshRenderer() -> SkinnedMeshRenderer * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_animator->FindField(xorstr_("firstRenderer_0"))->Offset();

                SkinnedMeshRenderer *ret = drv->Read<SkinnedMeshRenderer *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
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

            [[nodiscord]] auto GetBounds(structs::EPlayerPerspective prespective, float expansion = 1.0f) -> BoxBounds {
                BoxBounds ret = {FLT_MAX, -FLT_MAX, FLT_MAX, -FLT_MAX};

                sdk::TransformInternal skeleton = this->GetThirdSkeleton();

                for (auto j: structs::BoundBones::player_bones) {
                    TransformInternal transform = skeleton.GetBoneByIndex(j);
                    if (!transform.IsValid()) continue;

                    uVec3 position = transform.Position();

                    uVec2 screen;

                    if (WorldToScreen(position, screen) && !position.IsZero()) {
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
}

#endif //UNTURNED_PLAYERANIMATOR_H
