#ifndef UNTURNED_PDB_H
#define UNTURNED_PDB_H

namespace unturned::dissembler::pdb {
    class PDBResolver {
        HANDLE process = INVALID_HANDLE_VALUE;
        std::uint64_t module = NULL;

    public:
        [[nodiscard]] auto Load(const wchar_t *dll, const wchar_t *search) noexcept
            -> bool {
            process = GetCurrentProcess();
            if (process == INVALID_HANDLE_VALUE) {
                Log::Message(Log::Error, xorstr_("Failed To Get Current Process"));
                return false;
            }

            SymSetOptions(
                SYMOPT_UNDNAME |
                SYMOPT_DEFERRED_LOADS |
                SYMOPT_LOAD_LINES |
                SYMOPT_DEBUG
            );

            char search_path[MAX_PATH];
            WideCharToMultiByte(CP_ACP, 0,
                                search, -1, search_path, MAX_PATH,
                                nullptr, nullptr);

            if (!SymInitialize(process, search_path, FALSE)) {
                Log::Message(Log::Error, xorstr_("Failed To Initialize SymInitialize"));
                return false;
            }

            char dll_path[MAX_PATH];
            WideCharToMultiByte(CP_ACP, 0,
                                dll, -1, dll_path, MAX_PATH,
                                nullptr, nullptr);

            module = SymLoadModuleEx(process,
                                     nullptr, dll_path,
                                     nullptr, 0x10000000,
                                     0, nullptr, 0);

            if (!module) {
                Log::Message(Log::Error, xorstr_("SymLoadModuleEx Failed"));
                return false;
            }

            Log::Message(Log::Success, xorstr_("Fake Module Loaded @ 0x%p"), 1, 1, module);

            return true;
        }

        [[nodiscard]] auto GetSymbolAddress(const char *name) noexcept
            -> std::optional<std::uint32_t> {
            std::uint8_t buffer[sizeof(SYMBOL_INFO) + MAX_SYM_NAME];

            SYMBOL_INFO *symbol = (SYMBOL_INFO *) buffer;

            symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
            symbol->MaxNameLen = MAX_SYM_NAME;

            if (!SymFromName(process, name, symbol)) {
                Log::Message(Log::Error, xorstr_("SymFromName Failed %s"), 1, 1, name);
                return std::nullopt;
            }

            return static_cast<std::uint32_t>(symbol->Address - module);
        }

        [[nodiscard]] auto GetSymbolSize(const char *name) noexcept
            -> std::optional<std::uint64_t> {
            std::uint8_t buffer[sizeof(SYMBOL_INFO) + MAX_SYM_NAME];

            SYMBOL_INFO *symbol = (SYMBOL_INFO *) buffer;
            symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
            symbol->MaxNameLen = MAX_SYM_NAME;

            if (!SymFromName(process, name, symbol)) {
                Log::Message(Log::Error, xorstr_("SymFromName Failed To Get Size"));
                return std::nullopt;
            }
            return symbol->Size;
        }

        auto EnumSymbols(const char *pattern, std::function<void(const char *name, std::uint32_t rva)> cb) noexcept
            -> void {
            struct Ctx {
                uint64_t base;
                decltype(cb) *cb;
            };

            Ctx ctx{module, &cb};

            SymEnumSymbols(process, module, pattern,
                           [](SYMBOL_INFO *symbol, ULONG, void *user) -> BOOL {
                               Ctx *ctx = static_cast<Ctx *>(user);
                               std::uint32_t rva = static_cast<std::uint32_t>(symbol->Address - ctx->base);
                               (*ctx->cb)(symbol->Name, rva);
                               return TRUE;
                           },
                           &ctx
            );
        }
    };
}
#endif //UNTURNED_PDB_H
