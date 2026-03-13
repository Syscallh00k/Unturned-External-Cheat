#ifndef UNTURNED_PLAYERLIFE_H
#define UNTURNED_PLAYERLIFE_H

namespace unturned {
    namespace sdk {
        class PlayerLife final {
        public:
            auto GetFood() -> float {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_food"))->Offset();

                return drv->Read<float>((std::uint64_t) this + offset);
            }

            auto GetHealth() -> byte {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_health"))->Offset();

                return drv->Read<byte>((std::uint64_t) this + offset);
            }

            auto IsBleeding() -> bool {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_isBleeding"))->Offset();

                return drv->Read<bool>((std::uint64_t) this + offset);
            }

            auto IsBroken() -> bool {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_isBroken"))->Offset();

                return drv->Read<bool>((std::uint64_t) this + offset);
            }

            auto IsDead() -> bool {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_isDead"))->Offset();

                return drv->Read<bool>((std::uint64_t) this + offset);
            }

            auto GetLastDeath() -> float {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_lastDeath"))->Offset();

                return drv->Read<float>((std::uint64_t) this + offset);
            }

            auto GetLastRespawn() -> float {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_lastRespawn"))->Offset();

                return drv->Read<float>((std::uint64_t) this + offset);
            }

            auto GetOxygen() -> byte {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_oxygen"))->Offset();

                return drv->Read<byte>((std::uint64_t) this + offset);
            }

            auto GetStamina() -> byte {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_stamina"))->Offset();

                return drv->Read<byte>((std::uint64_t) this + offset);
            }

            auto SetStamina(byte value) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_stamina"))->Offset();

                drv->Write<byte>((std::uint64_t) this + offset, value);
            }

            auto GetVirus() -> byte {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_virus"))->Offset();

                return drv->Read<byte>((std::uint64_t) this + offset);
            }

            auto GetWarmth() -> byte {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_warmth"))->Offset();

                return drv->Read<byte>((std::uint64_t) this + offset);
            }

            auto GetWater() -> byte {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_water"))->Offset();

                return drv->Read<byte>((std::uint64_t) this + offset);
            }

            auto GetTemperature() -> structs::EPlayerTemperature {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_life->FindField(xorstr_("_temperature"))->Offset();

                return (structs::EPlayerTemperature) drv->Read<int>((std::uint64_t) this + offset);
            }
        };
    }
}

#endif //UNTURNED_PLAYERLIFE_H
