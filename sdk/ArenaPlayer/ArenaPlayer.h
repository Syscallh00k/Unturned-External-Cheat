#ifndef UNTURNED_ARENAPLAYER_H
#define UNTURNED_ARENAPLAYER_H

namespace unturned::sdk {
    class ArenaPlayer final {
    public:
        [[nodiscard]] auto GetSteamPlayer() -> SteamPlayer * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::arena_player->FindField(xorstr_("_steamPlayer"))->Offset();

            SteamPlayer *ret = drv->Read<SteamPlayer *>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return ret;
        }

        auto HasDied() -> bool {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::arena_player->FindField(xorstr_("_hasDied"))->Offset();

            return drv->Read<bool>((std::uint64_t) this + offset);
        }
    };
}
#endif //UNTURNED_ARENAPLAYER_H
