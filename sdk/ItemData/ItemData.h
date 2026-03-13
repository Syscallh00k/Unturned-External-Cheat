#ifndef UNTURNED_ITEMDATA_H
#define UNTURNED_ITEMDATA_H

namespace unturned::sdk {
    class ItemData final {
    public:
        auto GetInstanceID() -> int16_t {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item_data->FindField(xorstr_("_instanceID"))->
                        Offset();

            return drv->Read<int16_t>((std::uint64_t) this + offset);
        }

        auto IsDropped() -> bool {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item_data->FindField(xorstr_("_isDropped"))->
                        Offset();

            return drv->Read<bool>((std::uint64_t) this + offset);
        }

        auto GetPosition() -> uVec3 {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item_data->FindField(xorstr_("_point"))->
                        Offset();

            return drv->Read<uVec3>((std::uint64_t) this + offset);
        }

        [[nodiscard]] auto GetItem() -> Item * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item_data->FindField(xorstr_("_item"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return (Item *) ret;
        }
    };
}
#endif //UNTURNED_ITEMDATA_H
