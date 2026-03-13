#ifndef UNTURNED_ZOMBIEMANAGER_H
#define UNTURNED_ZOMBIEMANAGER_H

namespace unturned {
    namespace sdk {
        class ZombieManager final {
        public:
            [[nodiscard]] auto GetZombies() -> List * {
                if (!(std::uint64_t) this)
                    return {};

                std::uint64_t ret = encryption::mono::GetStaticField<std::uint64_t>(
                    classes::zombie_manager, xorstr_("_tickingZombies"));
                if (!ret)
                    return {};

                return (List *) ret;
            }

            [[nodiscard]] auto GetZombiesRegion() -> List * {
                if (!(std::uint64_t) this)
                    return {};

                std::uint64_t ret = encryption::mono::GetStaticField<std::uint64_t>(
                    classes::zombie_manager, xorstr_("_regions"));
                if (!ret)
                    return {};

                return (List *) ret;
            }
        };
    }
}
#endif //UNTURNED_ZOMBIEMANAGER_H
