#ifndef UNTURNED_PLAYERINPUT_H
#define UNTURNED_PLAYERINPUT_H

namespace unturned {
    namespace sdk {
        class PlayerInput final {
        public:
            auto GetTick() -> float {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset) {
                    offset = classes::player_input->FindField(xorstr_("_tick"))->Offset();
                }
                return drv->Read<float>((std::uint64_t) this + offset);
            }

            auto SetTick(float tick) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::player_input->FindField(xorstr_("_tick"))->Offset();
                }

                drv->Write<float>((std::uint64_t) this + offset, tick);
            }
        };
    }
}

#endif //UNTURNED_PLAYERINPUT_H
