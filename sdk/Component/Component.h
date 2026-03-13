#ifndef UNTURNED_COMPONENT_H
#define UNTURNED_COMPONENT_H

namespace unturned::sdk {
    class Component final {
    public:
        auto GetBase() -> std::uint64_t {
            if (!(std::uint64_t) this)
                return 0;
            return drv->Read<std::uint64_t>((std::uint64_t) this + 0x28);
        }

        auto GetName() -> std::string {
            std::uint64_t base = this->GetBase();
            if (!base)
                return 0;

            std::uint64_t raw = drv->Read<std::uint64_t>(base + 0x10);
            if (!raw)
                return 0;

            return drv->ReadWstr(raw + 0x14);
        }
    };
}
#endif //UNTURNED_COMPONENT_H
