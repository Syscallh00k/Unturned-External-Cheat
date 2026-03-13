#ifndef UNTURNED_USEABLEGUN_H
#define UNTURNED_USEABLEGUN_H

namespace unturned {
    namespace sdk {
        class UseableGun final {
        public:
            [[nodiscard]] auto GetBullets() -> List * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::useable_gun->FindField(xorstr_("bullets"))->Offset();

                std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return (List *) ret;
            }

            [[nodiscard]] auto GetFirstAttachments() -> Attachment * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::useable_gun->FindField(xorstr_("firstAttachments"))->Offset();

                std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return (Attachment *) ret;
            }

            [[nodiscard]] auto GetThirdAttachments() -> Attachment * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::useable_gun->FindField(xorstr_("thirdAttachments"))->Offset();

                std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return (Attachment *) ret;
            }

            auto SetAimAccuracy(int accuracy) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::useable_gun->FindField(xorstr_("_aimAccuracy"))->Offset();
                }
                drv->Write<int>((std::uint64_t) this + offset, accuracy);
            }

            auto SetMaxAimAccuracy(int accuracy) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::useable_gun->FindField(xorstr_("maxAimingAccuracy"))->Offset();
                }
                drv->Write<int>((std::uint64_t) this + offset, accuracy);
            }

            auto SetIsSprinting(bool sprinting) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::useable_gun->FindField(xorstr_("isSprinting"))->Offset();
                }
                drv->Write<bool>((std::uint64_t) this + offset, sprinting);
            }

            auto SetSteadyAccuracy(int accuracy) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::useable_gun->FindField(xorstr_("steadyAccuracy"))->Offset();
                }
                drv->Write<int>((std::uint64_t) this + offset, accuracy);
            }

            auto SetSwayTime(float time) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::useable_gun->FindField(xorstr_("swayTime"))->Offset();
                }
                drv->Write<float>((std::uint64_t) this + offset, time);
            }
        };
    }
}

#endif //UNTURNED_USEABLEGUN_H
