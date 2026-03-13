#ifndef UNTURNED_PLAYERLOOK_H
#define UNTURNED_PLAYERLOOK_H

namespace unturned {
    namespace sdk {
        class PlayerLook final {
        public:
            auto SetRecoil(uVec2 recoil) -> void {
                static std::uint64_t offset_one = NULL;
                static std::uint64_t offset_two = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset_one || !offset_two) {
                    offset_one = classes::player_look->FindField(xorstr_("recoil_x"))->Offset();
                    offset_two = classes::player_look->FindField(xorstr_("recoil_y"))->Offset();
                }
                drv->Write<float>((std::uint64_t) this + offset_one, recoil.x);
                drv->Write<float>((std::uint64_t) this + offset_two, recoil.y);
            }

            auto SetFreecam(bool enable) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::player_look->FindField(xorstr_("allowFreecamWithoutAdmin"))->Offset();
                }
                drv->Write<bool>((std::uint64_t) this + offset, enable);
            }

            auto GetHeight() -> float {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset) {
                    offset = classes::player_look->FindField(xorstr_("characterHeight"))->Offset();
                }

                return drv->Read<float>((std::uint64_t) this + offset);
            }

            auto SetFOV(float fov) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::player_look->FindField(xorstr_("mainCameraTargetFieldOfView"))->Offset();
                }
                drv->Write<float>((std::uint64_t) this + offset, fov);
            }

            auto SetPerspective(structs::EPlayerPerspective perspective) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::player_look->FindField(xorstr_("_perspective"))->Offset();
                }
                drv->Write<int>((std::uint64_t) this + offset, perspective);
            }

            auto GetPerspective() -> structs::EPlayerPerspective {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return structs::EPlayerPerspective::FIRST;

                if (!offset) {
                    offset = classes::player_look->FindField(xorstr_("_perspective"))->Offset();
                }
                return (structs::EPlayerPerspective) drv->Read<int>((std::uint64_t) this + offset);
            }

            [[nodiscard]] auto GetCamera() -> Camera * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_look->FindField(xorstr_("_characterCamera"))->Offset();

                Camera *ret = drv->Read<Camera *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetAim() -> TransformInternal {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return 0;

                if (!offset)
                    offset = classes::player_look->FindField(xorstr_("_aim"))->Offset();

                std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!ret)
                    return 0;

                return TransformInternal(drv->Read<std::uint64_t>(ret + 0x10));
            }
        };
    }
}

#endif //UNTURNED_PLAYERLOOK_H
