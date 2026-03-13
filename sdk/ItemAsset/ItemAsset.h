#ifndef UNTURNED_ITEMASSET_H
#define UNTURNED_ITEMASSET_H

namespace unturned::sdk {
    class ItemAsset {
    public:
        auto GetItemName() -> std::string {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return xorstr_("INVALID");

            if (!offset)
                offset = classes::item_asset->FindField(xorstr_("_itemName"))->Offset();

            std::uint64_t raw_name = drv->Read<std::uint64_t>((std::uint64_t) this + offset);

            if (!raw_name)
                return xorstr_("INVALID");

            return drv->ReadWstr(raw_name + 0x14);
        }

        auto GetItemDescription() -> std::string {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return xorstr_("INVALID");

            if (!offset)
                offset = classes::item_asset->FindField(xorstr_("_itemDescription"))->Offset();

            std::uint64_t raw_name = drv->Read<std::uint64_t>((std::uint64_t) this + offset);

            if (!raw_name)
                return xorstr_("INVALID");

            return drv->ReadWstr(raw_name + 0x14);
        }

        auto GetItemRarity() -> structs::EItemRarity {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item_asset->FindField(xorstr_("rarity"))->Offset();

            return (structs::EItemRarity) drv->Read<int>((std::uint64_t) this + offset);
        }

        auto GetItemType() -> structs::EItemType {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item_asset->FindField(xorstr_("type"))->Offset();

            return (structs::EItemType) drv->Read<int>((std::uint64_t) this + offset);
        }

        auto GetItemSlot() -> structs::ESlotType {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item_asset->FindField(xorstr_("slot"))->Offset();

            return (structs::ESlotType) drv->Read<int>((std::uint64_t) this + offset);
        }

        [[nodiscard]] auto GetItem() -> GameObject * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item_asset->FindField(xorstr_("_item"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return (GameObject *) drv->Read<std::uint64_t>(ret + 0x10);
        }
    };
}
#endif //UNTURNED_ITEMASSET_H