#ifndef UNTURNED_CAMERA_H
#define UNTURNED_CAMERA_H

namespace unturned::sdk {
    class Camera final {
    public:
        auto GetPosition() -> uVec3 {
            if (!(std::uint64_t) this)
                return {};

            return drv->Read<uVec3>((std::uint64_t) this + 0x454); // maybe 454
        }

        auto GetMatrix() -> vmatrix_t {
            if (!(std::uint64_t) this)
                return {};

            return drv->Read<vmatrix_t>((std::uint64_t) this + 0x30C); // maybe 30c
        }
    };
}
#endif //UNTURNED_CAMERA_H
