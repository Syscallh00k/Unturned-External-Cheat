#ifndef UNTURNED_ANIMALASSET_H
#define UNTURNED_ANIMALASSET_H

namespace unturned::sdk {
    class AnimalAsset final {
    public:
        auto GetAnimalName() -> std::string {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return xorstr_("INVALID");

            if (!offset)
                offset = classes::animal_asset->FindField(xorstr_("_animalName"))->Offset();

            uintptr_t raw_name = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_name)
                return xorstr_("INVALID");

            return drv->ReadWstr(raw_name + 0x14);
        }
    };
}
#endif //UNTURNED_ANIMALASSET_H
