#ifndef UNTURNED_ITEMBARRELASSET_H
#define UNTURNED_ITEMBARRELASSET_H

namespace unturned::sdk {
    class ItemBarrelAsset final {
    public:
        [[nodiscard]] auto GetBarrel() -> GameObject * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::barrel_asset->FindField(xorstr_("_barrel"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return (GameObject *) ret;
        }
    };
}
#endif //UNTURNED_ITEMBARRELASSET_H
