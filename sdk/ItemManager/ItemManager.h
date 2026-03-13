#ifndef UNTURNED_ITEMMANAGER_H
#define UNTURNED_ITEMMANAGER_H

namespace unturned::sdk {
    class ItemManager final {
    public:
        [[nodiscard]] auto GetItemRegion() -> List * {
            if (!(std::uint64_t) this)
                return {};

            std::uint64_t ret = encryption::mono::GetStaticField<std::uint64_t>(
                classes::item_manager, xorstr_("<regions>k__BackingField"));
            if (!ret)
                return {};

            return (List *) ret;
        }
    };
}
#endif //UNTURNED_ITEMMANAGER_H
