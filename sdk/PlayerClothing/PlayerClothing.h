#ifndef UNTURNED_PLAYERCLOTHING_H
#define UNTURNED_PLAYERCLOTHING_H

namespace unturned::sdk {
    class PlayerClothing {
    public:
        [[nodiscard]] auto GetHumanClothes() -> HumanClothes * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::player_clothing->FindField(xorstr_("<characterClothes>k__BackingField"))->Offset();

            HumanClothes *ret = drv->Read<HumanClothes *>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return ret;
        }
    };
}
#endif //UNTURNED_PLAYERCLOTHING_H