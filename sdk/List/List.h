#ifndef UNTURNED_LIST_H
#define UNTURNED_LIST_H

namespace unturned {
    namespace sdk {
        class List final {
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

                uintptr_t first = drv->Read<uintptr_t>((std::uint64_t) this + 0x10);
                if (!first)
                    return {};

                return drv->Read<T>(first + 0x20 + (position * 8));
            }

            auto Value() -> std::uint64_t {
                if (!this)
                    return {};

                return (std::uint64_t) this;
            }
        };
    }
}

#endif //UNTURNED_LIST_H
