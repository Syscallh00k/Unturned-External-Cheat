#ifndef UNTURNED_DISSEMBLER_H
#define UNTURNED_DISSEMBLER_H

namespace unturned::disassembler {
    [[nodiscard]] auto GetProcessPath() noexcept -> std::string {
        HANDLE process_handle = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE,
                                            (DWORD) global::process_id);
        if (!process_handle) {
            Log::Message(Log::Error, xorstr_("Failed To Open Process For Query"));
            Sleep(1500);
            return std::string();
        }

        TCHAR exe_path[MAX_PATH] = {};
        if (GetModuleFileNameEx(process_handle, NULL, exe_path, MAX_PATH) == 0) {
            Log::Message(Log::Error, xorstr_("Failed To Get Process Path"));
            CloseHandle(process_handle);
            Sleep(1500);
            return std::string();
        }

        CloseHandle(process_handle);
        return !std::string(exe_path).empty() ? std::string(exe_path) : xorstr_("INVALID");
    }

    auto RvaToOffset(uint8_t *buf, uint32_t rva) -> uint32_t {
        auto *dos = reinterpret_cast<IMAGE_DOS_HEADER *>(buf);
        auto *nt = reinterpret_cast<IMAGE_NT_HEADERS64 *>(buf + dos->e_lfanew);
        auto *sections = IMAGE_FIRST_SECTION(nt);

        for (uint16_t i = 0; i < nt->FileHeader.NumberOfSections; i++) {
            uint32_t sec_va = sections[i].VirtualAddress;
            uint32_t sec_raw = sections[i].PointerToRawData;
            uint32_t sec_sz = sections[i].SizeOfRawData;

            if (rva >= sec_va && rva < sec_va + sec_sz)
                return (rva - sec_va) + sec_raw;
        }
        return 0;
    }

    auto GetExport(const std::string &dll_path, const std::string &export_name) -> std::uint64_t {
        std::ifstream file(dll_path, std::ios::binary);
        if (!file) {
            Log::Message(Log::Error, xorstr_("Failed to open: %s"), 1, 1, dll_path.c_str());
            return 0;
        }

        std::vector<uint8_t> buf((std::istreambuf_iterator<char>(file)), {});
        uint8_t *base = buf.data();

        auto *dos = reinterpret_cast<IMAGE_DOS_HEADER *>(base);
        auto *nt = reinterpret_cast<IMAGE_NT_HEADERS64 *>(base + dos->e_lfanew);

        auto &exp_dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
        uint32_t exp_offset = RvaToOffset(base, exp_dir.VirtualAddress);
        if (!exp_offset) {
            Log::Message(Log::Error, xorstr_("Failed to resolve export directory offset"), 1, 1);
            return 0;
        }

        auto *exp = reinterpret_cast<IMAGE_EXPORT_DIRECTORY *>(base + exp_offset);
        auto *names = reinterpret_cast<uint32_t *>(base + RvaToOffset(base, exp->AddressOfNames));
        auto *ordinals = reinterpret_cast<uint16_t *>(base + RvaToOffset(base, exp->AddressOfNameOrdinals));
        auto *funcs = reinterpret_cast<uint32_t *>(base + RvaToOffset(base, exp->AddressOfFunctions));

        Log::Message(Log::Information, xorstr_("mono-2.0-bdwgc.dll parsed, %u exports"), 1, 1, exp->NumberOfNames);

        for (uint32_t i = 0; i < exp->NumberOfNames; i++) {
            uint32_t name_offset = RvaToOffset(base, names[i]);
            if (!name_offset) continue;

            const char *name = reinterpret_cast<const char *>(base + name_offset);
            if (export_name == name) {
                uint32_t rva = funcs[ordinals[i]];
                Log::Message(Log::Success, xorstr_("Found %s at RVA: 0x%X"), 1, 1, export_name.c_str(), rva);
                return rva;
            }
        }

        Log::Message(Log::Error, xorstr_("Export not found: %s"), 1, 1, export_name.c_str());
        return 0;
    }

    class PEModule {
    public:
        std::vector<uint8_t> buf;
        uint8_t *base = nullptr;
        uint64_t mapped_base = 0;

        auto Load(const std::string &dll_path) -> bool {
            std::ifstream file(dll_path, std::ios::binary);
            if (!file) {
                Log::Message(Log::Error, xorstr_("PEModule: failed to open %s"), 1, 1, dll_path.c_str());
                return false;
            }

            buf = std::vector<uint8_t>((std::istreambuf_iterator<char>(file)), {});
            base = buf.data();

            auto *dos = reinterpret_cast<IMAGE_DOS_HEADER *>(base);
            auto *nt = reinterpret_cast<IMAGE_NT_HEADERS64 *>(base + dos->e_lfanew);
            mapped_base = nt->OptionalHeader.ImageBase;

            Log::Message(Log::Success, xorstr_("PEModule: loaded %s, preferred base: 0x%llX, size: %zu"),
                         1, 1, dll_path.c_str(), mapped_base, buf.size());
            return true;
        }

        auto RvaToPtr(uint32_t rva) -> uint8_t * {
            uint32_t offset = RvaToOffset(base, rva);
            if (!offset) return nullptr;
            return base + offset;
        }

        auto SectionSize(uint32_t rva) -> uint32_t {
            auto *dos = reinterpret_cast<IMAGE_DOS_HEADER *>(base);
            auto *nt = reinterpret_cast<IMAGE_NT_HEADERS64 *>(base + dos->e_lfanew);
            auto *sections = IMAGE_FIRST_SECTION(nt);

            for (uint16_t i = 0; i < nt->FileHeader.NumberOfSections; i++) {
                if (rva >= sections[i].VirtualAddress &&
                    rva < sections[i].VirtualAddress + sections[i].SizeOfRawData)
                    return sections[i].SizeOfRawData - (rva - sections[i].VirtualAddress);
            }
            return 0;
        }
    };

    class PDBResolver {
        HANDLE process = nullptr;
        uint64_t module_base = 0;
        bool initialized = false;

        static BOOL CALLBACK EnumSymbolsCallback(PSYMBOL_INFO symInfo, ULONG symbolSize, PVOID userContext) {
            auto *self = static_cast<PDBResolver *>(userContext);
            uint32_t rva = static_cast<uint32_t>(symInfo->Address - self->module_base);
            Log::Message(Log::Success, xorstr_("PDBResolver: '%s' RVA: 0x%X"), 1, 1, symInfo->Name, rva);
            return TRUE;
        }

    public:
        auto Load(const std::string &dll_path, const std::string &pdb_search_path,
                  uint64_t fake_base = 0x10000000) -> bool {
            process = GetCurrentProcess();

            SymSetOptions(SYMOPT_UNDNAME | SYMOPT_LOAD_LINES | SYMOPT_EXACT_SYMBOLS | SYMOPT_DEBUG);

            if (!SymInitialize(process, pdb_search_path.c_str(), FALSE)) {
                Log::Message(Log::Error, xorstr_("PDBResolver: SymInitialize failed: %lu"), 1, 1, GetLastError());
                return false;
            }

            initialized = true;

            module_base = SymLoadModuleEx(process, nullptr, dll_path.c_str(),
                                          nullptr, fake_base, 0, nullptr, 0);
            if (!module_base) {
                DWORD err = GetLastError();
                Log::Message(Log::Error, xorstr_("PDBResolver: SymLoadModuleEx failed: %lu"), 1, 1, err);
                SymCleanup(process);
                initialized = false;
                return false;
            }

            IMAGEHLP_MODULE64 mod_info = {};
            mod_info.SizeOfStruct = sizeof(IMAGEHLP_MODULE64);
            if (SymGetModuleInfo64(process, module_base, &mod_info)) {
                Log::Message(Log::Information,
                             xorstr_("PDBResolver: sym type = %d (4=PDB, 3=PDB_no_type_info, 2=COFF, 1=export)"), 1, 1,
                             mod_info.SymType);
                Log::Message(Log::Information, xorstr_("PDBResolver: loaded PDB '%s'"), 1, 1, mod_info.LoadedPdbName);
            }

            if (mod_info.SymType != SymPdb) {
                Log::Message(Log::Error, xorstr_(
                                 "PDBResolver: PDB not loaded — fell back to exports. Check pdb_search_path and that the PDB GUID matches the DLL."));
                SymUnloadModule64(process, module_base);
                SymCleanup(process);
                initialized = false;
                return false;
            }

            Log::Message(Log::Success, xorstr_("PDBResolver: loaded PDB for %s at fake base: 0x%llX"),
                         1, 1, dll_path.c_str(), module_base);
            return true;
        }

        auto LoadWithExplicitPDB(const std::string &dll_path, const std::string &pdb_path,
                                 uint64_t fake_base = 0x10000000) -> bool {
            process = GetCurrentProcess();

            SymSetOptions(SYMOPT_UNDNAME | SYMOPT_LOAD_LINES | SYMOPT_DEBUG | 0x40 | SYMOPT_IGNORE_IMAGEDIR);

            std::string pdb_dir = std::filesystem::path(pdb_path).parent_path().string();

            if (!SymInitialize(process, pdb_dir.c_str(), FALSE)) {
                Log::Message(Log::Error, xorstr_("PDBResolver: SymInitialize failed: %lu"), 1, 1, GetLastError());
                return false;
            }

            initialized = true;

            module_base = SymLoadModuleEx(process, nullptr, pdb_path.c_str(),
                                          nullptr, fake_base, 0, nullptr, 0);
            if (!module_base) {
                DWORD err = GetLastError();
                if (err != ERROR_SUCCESS) {
                    Log::Message(Log::Error, xorstr_("PDBResolver: SymLoadModuleEx failed: %lu"), 1, 1, err);
                    SymCleanup(process);
                    initialized = false;
                    return false;
                }
                module_base = fake_base;
            }

            IMAGEHLP_MODULE64 mod_info = {};
            mod_info.SizeOfStruct = sizeof(IMAGEHLP_MODULE64);
            SymGetModuleInfo64(process, module_base, &mod_info);

            Log::Message(Log::Information, xorstr_("PDBResolver: sym type = %d (3=PDB, 4=export fallback)"), 1, 1,
                         mod_info.SymType);
            Log::Message(Log::Information, xorstr_("PDBResolver: loaded PDB '%s'"), 1, 1, mod_info.LoadedPdbName);

            if (mod_info.SymType != SymPdb) {
                Log::Message(Log::Error, xorstr_("PDBResolver: failed to load PDB, sym type = %d"), 1, 1,
                             mod_info.SymType);
                SymUnloadModule64(process, module_base);
                SymCleanup(process);
                initialized = false;
                return false;
            }

            Log::Message(Log::Success, xorstr_("PDBResolver: PDB loaded for %s from %s"), 1, 1,
                         dll_path.c_str(), pdb_path.c_str());
            return true;
        }

        auto GetSymbolRVA(const std::string &name) -> std::optional<uint32_t> {
            uint8_t buf[sizeof(SYMBOL_INFO) + MAX_SYM_NAME * sizeof(TCHAR)] = {};
            auto *sym = reinterpret_cast<SYMBOL_INFO *>(buf);
            sym->SizeOfStruct = sizeof(SYMBOL_INFO);
            sym->MaxNameLen = MAX_SYM_NAME;

            if (!SymFromName(process, name.c_str(), sym)) {
                Log::Message(Log::Error, xorstr_("PDBResolver: symbol not found '%s': %lu"),
                             1, 1, name.c_str(), GetLastError());
                return std::nullopt;
            }

            uint32_t rva = static_cast<uint32_t>(sym->Address - module_base);
            Log::Message(Log::Success, xorstr_("PDBResolver: '%s' RVA: 0x%X"), 1, 1, name.c_str(), rva);
            return rva;
        }

        auto GetSymbolSize(const std::string &name) -> std::optional<uint64_t> {
            uint8_t buf[sizeof(SYMBOL_INFO) + MAX_SYM_NAME * sizeof(TCHAR)] = {};
            auto *sym = reinterpret_cast<SYMBOL_INFO *>(buf);
            sym->SizeOfStruct = sizeof(SYMBOL_INFO);
            sym->MaxNameLen = MAX_SYM_NAME;

            if (!SymFromName(process, name.c_str(), sym)) return std::nullopt;
            return sym->Size;
        }

        auto EnumSymbols(const std::string &pattern) -> void {
            SymEnumSymbols(process, module_base, pattern.empty() ? nullptr : pattern.c_str(),
                           [](SYMBOL_INFO *sym, ULONG, void *user) -> BOOL {
                               auto *self = static_cast<PDBResolver *>(user);
                               uint32_t rva = static_cast<uint32_t>(sym->Address - self->module_base);
                               Log::Message(Log::Information, xorstr_("  [SYM] %-80s  RVA: 0x%X"), 1, 1, sym->Name,
                                            rva);
                               return TRUE;
                           },
                           this);
        }

        auto DumpAllSymbols() -> void {
            SymEnumSymbols(process, module_base, nullptr, EnumSymbolsCallback, this);
        }

        auto SearchSymbols(const std::string &wildcard) -> std::vector<std::pair<std::string, uint32_t> > {
            struct Ctx {
                uint64_t base;
                std::vector<std::pair<std::string, uint32_t> > results;
            };

            Ctx ctx{module_base, {}};

            SymEnumSymbols(process, module_base, wildcard.c_str(),
                           [](SYMBOL_INFO *sym, ULONG, void *user) -> BOOL {
                               auto *ctx = static_cast<Ctx *>(user);
                               uint32_t rva = static_cast<uint32_t>(sym->Address - ctx->base);
                               ctx->results.emplace_back(sym->Name, rva);
                               return TRUE;
                           },
                           &ctx);

            return ctx.results;
        }

        auto Cleanup() -> void {
            if (!initialized) return;
            SymUnloadModule64(process, module_base);
            SymCleanup(process);
            initialized = false;
        }
    };

    using InsnVisitor = std::function<bool(
        const ZydisDecodedInstruction &instr,
        const ZydisDecodedOperand *operands,
        uint64_t instrRVA
    )>;

    class Walker {
        ZydisDecoder decoder;
        ZydisFormatter formatter;

    public:
        Walker() {
            ZydisDecoderInit(&decoder, ZYDIS_MACHINE_MODE_LONG_64, ZYDIS_STACK_WIDTH_64);
            ZydisFormatterInit(&formatter, ZYDIS_FORMATTER_STYLE_INTEL);
        }

        auto Walk(const uint8_t *ptr, size_t max_bytes, uint64_t start_rva, InsnVisitor visitor) -> void {
            ZydisDecodedInstruction instr;
            ZydisDecodedOperand operands[ZYDIS_MAX_OPERAND_COUNT];
            size_t offset = 0;

            while (offset < max_bytes) {
                if (!ZYAN_SUCCESS(ZydisDecoderDecodeFull(&decoder, ptr + offset, max_bytes - offset, &instr, operands)))
                    break;

                if (visitor(instr, operands, start_rva + offset))
                    break;

                offset += instr.length;
            }
        }

        auto FindRipLea(const uint8_t *fn_ptr, size_t fn_size, uint64_t fn_rva) -> std::optional<uint32_t> {
            std::optional<uint32_t> result;

            Walk(fn_ptr, fn_size, fn_rva, [&](const ZydisDecodedInstruction &instr,
                                              const ZydisDecodedOperand *ops,
                                              uint64_t instr_rva) -> bool {
                if (instr.mnemonic != ZYDIS_MNEMONIC_LEA) return false;
                if (ops[1].type != ZYDIS_OPERAND_TYPE_MEMORY) return false;
                if (ops[1].mem.base != ZYDIS_REGISTER_RIP) return false;

                result = static_cast<uint32_t>(instr_rva + instr.length + ops[1].mem.disp.value);
                return true;
            });

            return result;
        }

        auto FindRipMov(const uint8_t *fn_ptr, size_t fn_size, uint64_t fn_rva) -> std::optional<uint32_t> {
            std::optional<uint32_t> result;

            Walk(fn_ptr, fn_size, fn_rva, [&](const ZydisDecodedInstruction &instr,
                                              const ZydisDecodedOperand *ops,
                                              uint64_t instr_rva) -> bool {
                if (instr.mnemonic != ZYDIS_MNEMONIC_MOV) return false;
                if (ops[0].type != ZYDIS_OPERAND_TYPE_MEMORY) return false;
                if (ops[0].mem.base != ZYDIS_REGISTER_RIP) return false;

                result = static_cast<uint32_t>(instr_rva + instr.length + ops[0].mem.disp.value);
                return true;
            });

            return result;
        }

        auto FindNthRipLea(const uint8_t *fn_ptr, size_t fn_size, uint64_t fn_rva, int nth) -> std::optional<uint32_t> {
            std::optional<uint32_t> result;
            int count = 0;

            Walk(fn_ptr, fn_size, fn_rva, [&](const ZydisDecodedInstruction &instr,
                                              const ZydisDecodedOperand *ops,
                                              uint64_t instr_rva) -> bool {
                if (instr.mnemonic != ZYDIS_MNEMONIC_LEA) return false;
                if (ops[1].type != ZYDIS_OPERAND_TYPE_MEMORY) return false;
                if (ops[1].mem.base != ZYDIS_REGISTER_RIP) return false;

                if (count++ < nth) return false;

                result = static_cast<uint32_t>(instr_rva + instr.length + ops[1].mem.disp.value);
                return true;
            });

            return result;
        }

        auto FindNthRipMov(const uint8_t *fn_ptr, size_t fn_size, uint64_t fn_rva, int nth) -> std::optional<uint32_t> {
            std::optional<uint32_t> result;
            int count = 0;

            Walk(fn_ptr, fn_size, fn_rva, [&](const ZydisDecodedInstruction &instr,
                                              const ZydisDecodedOperand *ops,
                                              uint64_t instr_rva) -> bool {
                if (instr.mnemonic != ZYDIS_MNEMONIC_MOV) return false;
                if (ops[1].type != ZYDIS_OPERAND_TYPE_MEMORY) return false;
                if (ops[1].mem.base != ZYDIS_REGISTER_RIP) return false;

                if (count++ < nth) return false;

                result = static_cast<uint32_t>(instr_rva + instr.length + ops[1].mem.disp.value);
                return true;
            });

            return result;
        }

        auto Dump(const uint8_t *fn_ptr, size_t fn_size, uint64_t fn_va) -> void {
            Walk(fn_ptr, fn_size, fn_va, [&](const ZydisDecodedInstruction &instr,
                                             const ZydisDecodedOperand *ops,
                                             uint64_t instr_rva) -> bool {
                char buf[256];
                ZydisFormatterFormatInstruction(&formatter, &instr, ops, instr.operand_count_visible,
                                                buf, sizeof(buf), instr_rva, nullptr);
                Log::Message(Log::Information, xorstr_("+0x%02llX | %s"), 1, 1,
                             instr_rva - fn_va, buf);
                return false;
            });
        }
    };

    auto ScanUnityPlayer(const std::string &symbol_name, int nth_lea = 0) -> std::uint64_t {
        HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE,
                                      (DWORD) global::process_id);
        if (!hProcess) {
            Log::Message(Log::Error, xorstr_("Failed to open target process, error: %lu"), 1, 1, GetLastError());
            uSleep(1500);
            return 0;
        }

        std::filesystem::path game_dir = std::filesystem::path(GetProcessPath()).parent_path();
        std::filesystem::path unity_dll = game_dir / xorstr_("UnityPlayer.dll");
        std::string pdb_dir = xorstr_("L:\\Current Projects\\Unturned\\pdbs");

        PEModule pe;
        if (!pe.Load(unity_dll.string())) {
            CloseHandle(hProcess);
            return 0;
        }

        PDBResolver pdb;
        if (!pdb.Load(unity_dll.string(), pdb_dir)) {
            CloseHandle(hProcess);
            return 0;
        }

        auto rva = pdb.GetSymbolRVA(symbol_name);
        auto size = pdb.GetSymbolSize(symbol_name);
        pdb.Cleanup();

        if (!rva || !size) {
            Log::Message(Log::Error, xorstr_("Symbol not found: %s"), 1, 1, symbol_name.c_str());
            CloseHandle(hProcess);
            return 0;
        }

        uint8_t *fn_ptr = pe.RvaToPtr(*rva);
        if (!fn_ptr) {
            Log::Message(Log::Error, xorstr_("RvaToPtr failed for RVA: 0x%X"), 1, 1, *rva);
            CloseHandle(hProcess);
            return 0;
        }

        uint32_t fn_size = *size > 0 ? static_cast<uint32_t>(*size) : pe.SectionSize(*rva);

        Walker walker;
        walker.Dump(fn_ptr, fn_size, *rva);

        auto result = walker.FindNthRipLea(fn_ptr, fn_size, *rva, nth_lea);
        if (!result) {
            Log::Message(Log::Error, xorstr_("Pattern not found in %s"), 1, 1, symbol_name.c_str());
            CloseHandle(hProcess);
            return 0;
        }

        Log::Message(Log::Success, xorstr_("Result RVA: 0x%X"), 1, 1, *result);
        CloseHandle(hProcess);
        return *result;
    }

    auto ScanModule(const std::string &dll_path, const std::string &pdb_path,
                    const std::string &symbol_name, int nth_lea = 0) -> std::uint64_t {
        PEModule pe;
        if (!pe.Load(dll_path))
            return 0;

        PDBResolver pdb;
        if (!pdb.LoadWithExplicitPDB(dll_path, pdb_path))
            return 0;

        auto rva = pdb.GetSymbolRVA(symbol_name);
        auto size = pdb.GetSymbolSize(symbol_name);
        pdb.Cleanup();

        if (!rva) {
            Log::Message(Log::Error, xorstr_("Symbol not found: %s"), 1, 1, symbol_name.c_str());
            return 0;
        }

        uint8_t *fn_ptr = pe.RvaToPtr(*rva);
        if (!fn_ptr) {
            Log::Message(Log::Error, xorstr_("RvaToPtr failed for RVA: 0x%X"), 1, 1, *rva);
            return 0;
        }

        uint32_t fn_size = (size && *size > 0) ? static_cast<uint32_t>(*size) : pe.SectionSize(*rva);

        Walker walker;
        auto result = walker.FindNthRipLea(fn_ptr, fn_size, *rva, nth_lea);
        if (!result) {
            Log::Message(Log::Error, xorstr_("LEA pattern not found in %s"), 1, 1, symbol_name.c_str());
            return 0;
        }

        Log::Message(Log::Success, xorstr_("Result RVA: 0x%X"), 1, 1, *result);
        return *result;
    }

    auto GetFunction(const std::string &dll_path, const std::string &pdb_path,
                     const std::string &symbol_name) -> std::uint64_t {
        PDBResolver pdb;
        if (!pdb.LoadWithExplicitPDB(dll_path, pdb_path))
            return 0;

        auto rva = pdb.GetSymbolRVA(symbol_name);
        pdb.Cleanup();

        if (!rva) {
            Log::Message(Log::Error, xorstr_("Function not found: %s"), 1, 1, symbol_name.c_str());
            return 0;
        }

        return *rva;
    }

    auto GetVariable(const std::string &dll_path, const std::string &pdb_path,
                     const std::string &var_name) -> std::uint64_t {
        PDBResolver pdb;
        if (!pdb.LoadWithExplicitPDB(dll_path, pdb_path))
            return 0;

        auto rva = pdb.GetSymbolRVA(var_name);
        pdb.Cleanup();

        if (!rva) {
            Log::Message(Log::Error, xorstr_("Variable not found: %s"), 1, 1, var_name.c_str());
            return 0;
        }

        return *rva;
    }

    auto GetRootDomain() -> std::uint64_t {
        HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE,
                                      (DWORD) global::process_id);
        if (!hProcess) {
            Log::Message(Log::Error, xorstr_("Failed to open target process, error: %lu"), 1, 1, GetLastError());
            uSleep(1500);
            return 0;
        }
        std::string exe_path = GetProcessPath();

        std::filesystem::path mono_path = std::filesystem::path(exe_path).parent_path()
                                          / xorstr_("MonoBleedingEdge\\EmbedRuntime\\mono-2.0-bdwgc.dll");

        Log::Message(Log::Information, xorstr_("PE path: %s"), 1, 1,
                     std::filesystem::path(exe_path).parent_path().string().c_str());
        Log::Message(Log::Information, xorstr_("DLL path: %s"), 1, 1, mono_path.string().c_str());
        uSleep(1500);

        uint64_t rva = GetExport(mono_path.string(), xorstr_("mono_get_root_domain"));
        if (!rva) return 0;

        uint64_t fn_va = global::process_module + rva;
        Log::Message(Log::Success, xorstr_("mono_get_root_domain VA: 0x%llX"), 1, 1, fn_va);

        uint8_t fn_bytes[256] = {};
        SIZE_T bytes_read = 0;
        if (unturned::drv->debug) {
            if (!ReadProcessMemory(hProcess, (LPCVOID) fn_va, fn_bytes, sizeof(fn_bytes), &bytes_read)) {
                Log::Message(Log::Error, xorstr_("ReadProcessMemory failed, error: %lu"), 1, 1, GetLastError());
                CloseHandle(hProcess);
                return 0;
            }
            CloseHandle(hProcess);
        } else {
            drv->ReadMemory(fn_va, fn_bytes, sizeof(fn_bytes));
            bytes_read = sizeof(fn_bytes);
        }

        uint8_t *fn = fn_bytes;

        ZydisDecoder decoder;
        ZydisDecoderInit(&decoder, ZYDIS_MACHINE_MODE_LONG_64, ZYDIS_STACK_WIDTH_64);

        ZydisFormatter formatter;
        ZydisFormatterInit(&formatter, ZYDIS_FORMATTER_STYLE_INTEL);

        ZydisDecodedInstruction instr;
        ZydisDecodedOperand operands[ZYDIS_MAX_OPERAND_COUNT];

        ZyanUSize offset = 0;
        while (offset < bytes_read) {
            if (!ZYAN_SUCCESS(
                ZydisDecoderDecodeFull(&decoder, fn + offset, bytes_read - offset, &instr, operands))) {
                Log::Message(Log::Warning, xorstr_("Failed to decode at offset %llu"), 1, 1, (uint64_t) offset);
                break;
            }

            char asm_buf[256];
            ZydisFormatterFormatInstruction(&formatter, &instr, operands, instr.operand_count_visible, asm_buf,
                                            sizeof(asm_buf), fn_va + offset, nullptr);
            Log::Message(Log::Information, xorstr_("+0x%02llX | %s"), 1, 1, (uint64_t) offset, asm_buf);

            if (instr.mnemonic == ZYDIS_MNEMONIC_MOV &&
                instr.operand_count >= 2 &&
                operands[1].type == ZYDIS_OPERAND_TYPE_MEMORY &&
                operands[1].mem.base == ZYDIS_REGISTER_RIP) {
                uint64_t next_ip = fn_va + offset + instr.length;
                uint64_t abs_va = next_ip + (uint64_t) (int64_t) operands[1].mem.disp.value;
                uint64_t result_rva = abs_va - global::process_module;

                return result_rva;
            }

            offset += instr.length;
        }

        return 0;
    }
}
#endif //UNTURNED_DISSEMBLER_H
