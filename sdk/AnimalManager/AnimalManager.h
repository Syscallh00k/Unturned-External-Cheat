#ifndef UNTURNED_ANIMALMANAGER_H
#define UNTURNED_ANIMALMANAGER_H

namespace unturned::sdk {
    class AnimalManager final {
    public:
        [[nodiscard]] auto GetAnimals() -> List * {
            if (!(std::uint64_t) this)
                return {};

            std::uint64_t ret = encryption::mono::GetStaticField<std::uint64_t>(
                classes::animal_manager, xorstr_("_animals"));
            if (!ret)
                return {};

            return (List *) ret;
        }
    };
}
#endif //UNTURNED_ANIMALMANAGER_H
