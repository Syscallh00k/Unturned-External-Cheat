#ifndef UNTURNED_ARRAY_H
#define UNTURNED_ARRAY_H

namespace unturned::sdk {
    class Array {
    public:
        [[nodiscard]] auto GetSize() -> DWORD {
            if (!this)
                return {};

            return drv->Read<DWORD>((std::uint64_t) this + 0x18);
        }

        template<typename T>
        [[nodiscard]] T GetEntry(int position) {
            if (!this)
                return {};

            return drv->Read<T>((std::uint64_t) this + 0x20 + (position * 8));
        }

        auto Value() -> std::uint64_t {
            if (!this)
                return {};

            return (std::uint64_t) this;
        }
    };
}
#endif //UNTURNED_ARRAY_H