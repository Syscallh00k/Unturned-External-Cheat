#ifndef UNTURNED_PLAYERMOVEMENT_H
#define UNTURNED_PLAYERMOVEMENT_H

namespace unturned {
    namespace sdk {
        class PlayerMovement final {
        public:
            auto GetHeight() -> float {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_movement->FindField(xorstr_("height"))->Offset();

                int height_mode = drv->Read<int>((std::uint64_t) this + offset);

                switch (height_mode) {
                    case structs::EPlayerHeight::STAND:
                        return 2.f;
                        break;
                    case structs::EPlayerHeight::CROUCH:
                        return 1.2f;
                        break;
                    case structs::EPlayerHeight::PRONE:
                        return 0.8f;
                        break;
                    default:
                        return 2.f;
                        break;
                }
                return 0.0f;
            }

            auto GetLastUpdatePos() -> uVec3 {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_movement->FindField(xorstr_("lastUpdatePos"))->Offset();

                return drv->Read<uVec3>((std::uint64_t) this + offset);
            }
        };
    }
}
#endif //UNTURNED_PLAYERMOVEMENT_H
