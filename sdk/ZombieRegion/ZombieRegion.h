#ifndef UNTURNED_ZOMBIEREGION_H
#define UNTURNED_ZOMBIEREGION_H

namespace unturned {
    namespace sdk {
        class ZombieRegion final {
        public:
            [[nodiscard]] auto GetZombies() -> List * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::zombie_region->FindField(xorstr_("_zombies"))->Offset();

                return (List *) drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            }
        };
    }
}

#endif //UNTURNED_ZOMBIEREGION_H
