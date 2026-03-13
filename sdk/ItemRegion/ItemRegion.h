#ifndef UNTURNED_ITEMREGION_H
#define UNTURNED_ITEMREGION_H

namespace unturned::sdk {
    class ItemRegion final {
    public:
        [[nodiscard]] auto GetItemList() -> List * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item_region->FindField(xorstr_("items"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return (List *) ret;
        }

        [[nodiscard]] auto GetItemDrops() -> List * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item_region->FindField(xorstr_("_drops"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return (List *) ret;
        }
    };
}
#endif //UNTURNED_ITEMREGION_H
