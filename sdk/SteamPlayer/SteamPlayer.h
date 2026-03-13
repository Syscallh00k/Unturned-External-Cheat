#ifndef UNTURNED_STEAMPLAYER_H
#define UNTURNED_STEAMPLAYER_H

namespace unturned {
    namespace sdk {
        class SteamPlayer final {
        public:
            [[nodiscard]] auto GetPlayer() -> Player * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::steam_player->FindField(xorstr_("_player"))->Offset();

                Player *ret = drv->Read<Player *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetSteamPlayerID() -> SteamPlayerID * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::steam_player->FindField(xorstr_("_playerID"))->Offset();

                SteamPlayerID *ret = drv->Read<SteamPlayerID *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            auto GetSkillset() -> structs::EPlayerSkillset {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::steam_player->FindField(xorstr_("_skillset"))->Offset();

                int ret = drv->Read<int>((std::uint64_t) this + offset);

                return (structs::EPlayerSkillset) ret;
            }

            auto GetModel() -> TransformInternal {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return 0;

                if (!offset)
                    offset = classes::steam_player->FindField(xorstr_("_model"))->Offset();

                std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!raw_trans || raw_trans > 0x100400000000)
                    return 0;

                return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
            }
        };
    }
}

#endif //UNTURNED_STEAMPLAYER_H
