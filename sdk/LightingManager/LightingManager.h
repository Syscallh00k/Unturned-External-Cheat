#ifndef UNTURNED_LIGHTINGMANAGER_H
#define UNTURNED_LIGHTINGMANAGER_H

namespace unturned {
    namespace sdk {
        class LightingManager final {
        public:
            auto GetTime() -> uint32_t {
                if (!(std::uint64_t) this)
                    return {};

                return encryption::mono::GetStaticField<uintptr_t>(classes::lighting_manager, xorstr_("_time"));
            }

            auto SetTime(uint32_t time) -> void {
                if (!(std::uint64_t) this)
                    return;

                drv->Write<uint32_t>(
                    encryption::mono::GetStaticField<uintptr_t>(classes::lighting_manager, xorstr_("_time")), time);
            }

            auto GetCycle() -> uint32_t {
                if (!(std::uint64_t) this)
                    return {};

                return encryption::mono::GetStaticField<uintptr_t>(classes::lighting_manager, xorstr_("_cycle"));
            }

            auto SetCycle(uint32_t cycle) -> void {
                if (!(std::uint64_t) this)
                    return;

                drv->Write<uint32_t>(
                    encryption::mono::GetStaticField<uintptr_t>(classes::lighting_manager, xorstr_("_cycle")), cycle);
            }

            auto SetRainDuration(uint32_t duration) -> void {
                if (!(std::uint64_t) this)
                    return;

                drv->Write<uint32_t>(
                    encryption::mono::GetStaticField<uintptr_t>(classes::lighting_manager, xorstr_("rainDuration")),
                    duration);
            }

            auto SetSnowDuration(uint32_t duration) -> void {
                if (!(std::uint64_t) this)
                    return;

                drv->Write<uint32_t>(
                    encryption::mono::GetStaticField<uintptr_t>(classes::lighting_manager, xorstr_("snowDuration")),
                    duration);
            }
        };
    }
}

#endif //UNTURNED_LIGHTINGMANAGER_H
