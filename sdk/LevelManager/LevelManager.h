#ifndef UNTURNED_LEVELMANAGER_H
#define UNTURNED_LEVELMANAGER_H

namespace unturned {
    namespace sdk {
        class LevelManager final {
        public:
            [[nodiscard]] auto GetArenaPlayers() -> List * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::level_manager->FindField(xorstr_("arenaPlayers"))->Offset();

                List *ret = drv->Read<List *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetAirDrops() -> List * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::level_manager->FindField(xorstr_("airdrops"))->Offset();

                List *ret = drv->Read<List *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            auto IsInit() -> bool {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::level_manager->FindField(xorstr_("isInit"))->Offset();

                return drv->Read<bool>((std::uint64_t) this + offset);
            }
        };
    }
}
#endif //UNTURNED_LEVELMANAGER_H
