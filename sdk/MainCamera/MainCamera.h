#ifndef UNTURNED_MAINCAMERA_H
#define UNTURNED_MAINCAMERA_H

namespace unturned::sdk {
    class MainCamera {
    public:
        template<typename T>
        [[nodiscard]] T GetInstance() {
            if (!this)
                return {};

            return drv->Read<T>((std::uint64_t) this + 0x10);
        }
    };
}
#endif //UNTURNED_MAINCAMERA_H
