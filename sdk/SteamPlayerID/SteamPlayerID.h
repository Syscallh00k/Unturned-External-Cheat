#ifndef UNTURNED_STEAMPLAYERID_H
#define UNTURNED_STEAMPLAYERID_H

namespace unturned {
    namespace sdk {
        class SteamPlayerID final {
        public:
            auto GetCharacterID() -> int {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::steam_playerID->FindField(xorstr_("characterID"))->Offset();

                return drv->Read<int>((std::uint64_t) this + offset);
            }

            auto GetCharacterName() -> std::string {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return xorstr_("INVALID");

                if (!offset)
                    offset = classes::steam_playerID->FindField(xorstr_("_characterName"))->Offset();

                uintptr_t raw_name = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!raw_name)
                    return xorstr_("INVALID");

                return drv->ReadWstr(raw_name + 0x14);
            }

            auto SetCharacterName(wchar_t *name) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::steam_playerID->FindField(xorstr_("_characterName"))->Offset();

                uintptr_t raw_name = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!raw_name)
                    return;

                drv->Write<wchar_t *>(raw_name + 0x14, name);
            }

            auto GetNickName() -> std::string {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return xorstr_("INVALID");

                if (!offset)
                    offset = classes::steam_playerID->FindField(xorstr_("_nickName"))->Offset();

                std::uint64_t raw_name = drv->Read<std::uint64_t>((std::uint64_t) this + offset);

                if (!raw_name)
                    return xorstr_("INVALID");

                return drv->ReadWstr(raw_name + 0x14);
            }

            auto GetPlayerName() -> std::string {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return xorstr_("INVALID");

                if (!offset)
                    offset = classes::steam_playerID->FindField(xorstr_("_playerName"))->Offset();

                uintptr_t raw_name = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!raw_name)
                    return xorstr_("INVALID");

                return drv->ReadWstr(raw_name + 0x14);
            }

            [[nodiscard]] auto GetSteamID() -> CSteamID * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::steam_playerID->FindField(xorstr_("_steamID"))->Offset();

                CSteamID *ret = drv->Read<CSteamID *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }
        };
    }
}

#endif //UNTURNED_STEAMPLAYERID_H
