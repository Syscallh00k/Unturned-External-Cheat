#ifndef UNTURNED_CSTEAMID_H
#define UNTURNED_CSTEAMID_H

namespace unturned::sdk {
    class CSteamID final {
    public:
        auto GetSteamID() -> std::uint64_t {
            if (!(std::uint64_t) this)
                return {};

            return drv->Read<std::uint64_t>((std::uint64_t) this + 0x10);
        }

        auto SetSteamID(std::uint64_t id) -> void {
            if (!(std::uint64_t) this)
                return;

            drv->Write<std::uint64_t>((std::uint64_t) this + 0x10, id);
        }
    };
}
#endif //UNTURNED_CSTEAMID_H
