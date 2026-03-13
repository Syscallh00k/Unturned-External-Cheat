#ifndef UNTURNED_LEVELLIGHTING_H
#define UNTURNED_LEVELLIGHTING_H

namespace unturned {
    namespace sdk {
        struct LevelLighting {
        public:
            [[nodiscard]] auto GetSun() -> TransformInternal {
                if (!(std::uint64_t) this)
                    return 0;

                std::uint64_t ret = encryption::mono::GetStaticField<std::uint64_t>(
                    classes::level_lighting, xorstr_("gun"));
                if (!ret)
                    return 0;

                return (TransformInternal) ret;
            }

            [[nodiscard]] auto GetInit() -> bool {
                if (!(std::uint64_t) this)
                    return 0;

                return encryption::mono::GetStaticField<bool>(
                    classes::level_lighting, xorstr_("init"));
            }

            auto SetTime(float time) -> void {
                if (!(std::uint64_t) this)
                    return;

                drv->Write<float>(encryption::mono::GetStaticField<std::uint64_t>(
                                      classes::level_lighting, xorstr_("_time")), time);
            }

            auto SetSnowDuration(float duration) -> void {
                if (!(std::uint64_t) this)
                    return;

                drv->Write<float>(encryption::mono::GetStaticField<std::uint64_t>(
                                      classes::level_lighting, xorstr_("snowDur")), duration);
            }

            auto SetRainDuration(float duration) -> void {
                if (!(std::uint64_t) this)
                    return;

                drv->Write<float>(encryption::mono::GetStaticField<std::uint64_t>(
                                      classes::level_lighting, xorstr_("rainDur")), duration);
            }

            auto SetAtmosphericFog(float fog) -> void {
                if (!(std::uint64_t) this)
                    return;

                drv->Write<float>(encryption::mono::GetStaticField<std::uint64_t>(
                                      classes::level_lighting, xorstr_("cachedAtmosphericFog")), fog);
            }

            auto SetCanRain(bool can) -> void {
                if (!(std::uint64_t) this)
                    return;

                drv->Write<bool>(encryption::mono::GetStaticField<std::uint64_t>(
                                     classes::level_lighting, xorstr_("canRain")), can);
            }

            auto SetCanSnow(bool can) -> void {
                if (!(std::uint64_t) this)
                    return;

                drv->Write<bool>(encryption::mono::GetStaticField<std::uint64_t>(
                                     classes::level_lighting, xorstr_("canSnow")), can);
            }
        };

        LevelLighting lighting;
    }
}

#endif //UNTURNED_LEVELLIGHTING_H
