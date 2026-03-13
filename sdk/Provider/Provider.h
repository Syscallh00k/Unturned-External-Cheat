#ifndef UNTURNED_PROVIDER_H
#define UNTURNED_PROVIDER_H

namespace unturned {
    namespace sdk {
        class Provider final {
        public:
            [[nodiscard]] auto GetSteamPlayers() -> List * {
                if (!(std::uint64_t) this)
                    return {};

                std::uint64_t ret = encryption::mono::GetStaticField<std::uint64_t>(
                    classes::provider, xorstr_("_clients"));
                if (!ret)
                    return {};

                return (List *) ret;
            }

            auto GetMaxPlayers() -> DWORD {
                if (!(std::uint64_t) this)
                    return {};

                return encryption::mono::GetStaticField<DWORD>(classes::provider, xorstr_("_maxPlayers"));
            }

            auto IsConnected() -> bool {
                if (!(std::uint64_t) this)
                    return {};

                return encryption::mono::GetStaticField<bool>(classes::provider, xorstr_("_isConnected"));
            }

            auto GetTime() -> std::uint64_t {
                if (!(std::uint64_t) this)
                    return {};

                return encryption::mono::GetStaticField<std::uint64_t>(classes::provider, xorstr_("_time"));
            }
        };
    }
}

#endif //UNTURNED_PROVIDER_H
