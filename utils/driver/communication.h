#ifndef UNTURNED_COMMUNICATION_H
#define UNTURNED_COMMUNICATION_H

#define Legend_Cr3 CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1337, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define Legend_Read CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1336, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define Legend_Write CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1335, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define Legend_Allocate CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1334, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define Legend_Protect CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1333, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define Legend_Copy CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1332, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define Legend_Free CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1331, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define Legend_Inject CTL_CODE(FILE_DEVICE_UNKNOWN, 0x133B, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)

namespace unturned {
    struct RequestData {
        DWORD process_id;
        UINT64 address;
        UINT64 buffer;
        size_t size;
        ULONG allocation_type;
        ULONG protect;
        DWORD current_process_id;
        UINT64 current_address;
        wchar_t dll_path[260];
    };

    typedef NTSTATUS (NTAPI*pNtOpenFile)(
        PHANDLE FileHandle,
        ACCESS_MASK DesiredAccess,
        POBJECT_ATTRIBUTES ObjectAttributes,
        PIO_STATUS_BLOCK IoStatusBlock,
        ULONG ShareAccess,
        ULONG OpenOptions
    );

    class RdyBoost {
    public:
        HANDLE driver_rdy;
        uintptr_t process_ID;
        bool debug = true;
        HANDLE target_module;

        auto StartService() -> void {
            system(xorstr_("sc start rdyboost"));
            system(xorstr_("sc query rdyboost"));
        }

        auto StopService() -> void {
            system(xorstr_("sc stop rdyboost"));
            system(xorstr_("sc query rdyboost"));
        }

        RdyBoost(bool _debug = false) {
            debug = _debug;

            if (!debug) {
                HMODULE ntdll = GetModuleHandleA(xorstr_("ntdll.dll"));
                auto NtOpenFile = (pNtOpenFile) GetProcAddress(ntdll, xorstr_("NtOpenFile"));

                if (!NtOpenFile) {
                    Log::Message(Log::Error, xorstr_("Failed To Get NtOpenFile"));
                    Sleep(2500);
                    exit(-1);
                }

                UNICODE_STRING deviceName;
                WCHAR devicePath[] = L"\\Device\\RdyBoost";
                deviceName.Buffer = devicePath;
                deviceName.Length = sizeof(devicePath) - sizeof(WCHAR);
                deviceName.MaximumLength = sizeof(devicePath);

                OBJECT_ATTRIBUTES objAttr;
                InitializeObjectAttributes(&objAttr, &deviceName, OBJ_CASE_INSENSITIVE, NULL, NULL);

                HANDLE hDevice;
                IO_STATUS_BLOCK ioStatus;

                NTSTATUS status = NtOpenFile(
                    &hDevice,
                    GENERIC_READ | GENERIC_WRITE,
                    &objAttr,
                    &ioStatus,
                    0,
                    0
                );

                if (!NT_SUCCESS(status)) {
                    printf("NtOpenFile failed: 0x%X\n", status);
                    Log::Message(Log::Error, xorstr_("NtOpenFile Error 0x%X"), 1, 1, status);
                    Sleep(2500);
                    exit(-1);
                }

                Log::Message(Log::Success, xorstr_("ReadyBoost IOCTL Handle 0x%llx"), 1, 1, hDevice);

                driver_rdy = hDevice;
            }
        }

        auto InitCr3() -> void {
            RequestData request = {};
            DWORD bytesReturned = 0;


            DeviceIoControl(
                driver_rdy,
                Legend_Cr3,
                &request,
                sizeof(request),
                &request,
                sizeof(request),
                &bytesReturned,
                nullptr
            );
        }

        bool InjectDLL(const wchar_t *path) {
            RequestData req = {};
            req.process_id = process_ID;
            wcscpy_s(req.dll_path, 260, path);

            DWORD bytes = 0;
            return DeviceIoControl(
                driver_rdy,
                Legend_Inject,
                &req, sizeof(req),
                &req, sizeof(req),
                &bytes,
                nullptr
            );
        }

        typedef NTSTATUS (NTAPI*RtlAdjustPrivilege_t)(
            ULONG Privilege,
            BOOLEAN Enable,
            BOOLEAN CurrentThread,
            PBOOLEAN Enabled
        );

        [[nodiscard]] auto EnableSeDebugPrivilege() -> bool {
            HMODULE ntdll = GetModuleHandleA(xorstr_("ntdll.dll"));
            if (!ntdll) return false;

            auto RtlAdjustPrivilege = (RtlAdjustPrivilege_t) GetProcAddress(ntdll, xorstr_("RtlAdjustPrivilege"));
            if (!RtlAdjustPrivilege) return false;

            BOOLEAN enabled;
            NTSTATUS status = RtlAdjustPrivilege(20, TRUE, FALSE, &enabled);

            return status == 0;
        }

        [[nodiscard]] auto IsElevated() -> BOOL {
            BOOL fRet = FALSE;
            HANDLE hToken = NULL;
            if (OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY, &hToken)) {
                TOKEN_ELEVATION Elevation;
                DWORD cbSize = sizeof(TOKEN_ELEVATION);
                if (GetTokenInformation(hToken, TokenElevation, &Elevation, sizeof(Elevation), &cbSize)) {
                    fRet = Elevation.TokenIsElevated;
                }
            }
            if (hToken) {
                CloseHandle(hToken);
            }
            return fRet;
        }

        [[nodiscard]] auto FindProcess(LPCTSTR process_name) -> INT32 {
            PROCESSENTRY32 pt;
            HANDLE hsnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
            pt.dwSize = sizeof(PROCESSENTRY32);
            if (Process32First(hsnap, &pt)) {
                do {
                    if (!lstrcmpi(pt.szExeFile, process_name)) {
                        CloseHandle(hsnap);
                        return pt.th32ProcessID;
                    }
                } while (Process32Next(hsnap, &pt));
            }
            CloseHandle(hsnap);

            return {NULL};
        }

        [[nodiscard]] auto GetModule(const wchar_t *name) -> std::uintptr_t {
            const auto handle = OpenProcess(PROCESS_QUERY_INFORMATION, 0, process_ID);

            auto current = 0ull;
            auto mbi = MEMORY_BASIC_INFORMATION();

            while (VirtualQueryEx(handle, reinterpret_cast<void *>(current), &mbi, sizeof(MEMORY_BASIC_INFORMATION))) {
                if (mbi.Type == MEM_MAPPED || mbi.Type == MEM_IMAGE) {
                    const auto buffer = malloc(1024);
                    auto bytes = std::size_t();

                    const static auto ntdll = GetModuleHandle(xorstr_("ntdll"));

                    const static auto nt_query_virtual_memory_fn =
                            reinterpret_cast<NTSTATUS(__stdcall*)(HANDLE, void *, std::int32_t, void *, std::size_t,
                                                                  std::size_t *)>(
                                GetProcAddress(ntdll, (xorstr_("NtQueryVirtualMemory"))));

                    if (nt_query_virtual_memory_fn(handle, mbi.BaseAddress, 2, buffer, 1024, &bytes) != 0 ||
                        !wcsstr(static_cast<UNICODE_STRING *>(buffer)->Buffer, name) ||
                        wcsstr(static_cast<UNICODE_STRING *>(buffer)->Buffer, xorstr_(L".mui"))) {
                        free(buffer);
                        goto skip;
                    }

                    free(buffer);
                    CloseHandle(handle);

                    return reinterpret_cast<std::uintptr_t>(mbi.BaseAddress);
                }

            skip:
                current = reinterpret_cast<std::uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
            }

            CloseHandle(handle);
            return 0ull;
        }

        [[nodiscard]] bool IsValid(uint64_t address) const {
            if (address == 0 || address == 0xCCCCCCCCCCCCCCCC || address == 0xFFFFFFFFFFFFFFFF)
                return false;

            if (address <= 0x400000 || address > 0x7FFFFFFFFFFFFFFF)
                return false;

            return true;
        }

        template<typename T>
        [[nodiscard]] auto Read(uintptr_t address) -> T {
            T buffer{};

            if (debug) {
                ReadProcessMemory(target_module, (LPVOID) address, &buffer, sizeof(T), nullptr);
            } else {
                RequestData request = {};
                request.process_id = process_ID;
                request.address = address;
                request.buffer = (UINT64) &buffer;
                request.size = sizeof(T);

                DWORD bytesReturned = 0;
                DeviceIoControl(
                    driver_rdy,
                    Legend_Read,
                    &request,
                    sizeof(request),
                    &request,
                    sizeof(request),
                    &bytesReturned,
                    nullptr
                );
            }

            return buffer;
        }

        auto ReadMemory(uintptr_t address, void *buffer, size_t size) -> bool {
            if (debug) {
                SIZE_T bytesRead = 0;
                return ReadProcessMemory(target_module, (LPVOID)address, buffer, size, &bytesRead);
            } else {
                RequestData request = {};
                request.process_id = process_ID;
                request.address = address;
                request.buffer = (UINT64)buffer;
                request.size = size;

                DWORD bytesReturned = 0;
                return DeviceIoControl(
                    driver_rdy,
                    Legend_Read,
                    &request,
                    sizeof(request),
                    &request,
                    sizeof(request),
                    &bytesReturned,
                    nullptr
                );
            }
        }

        template<typename T>
        [[nodiscard]] std::vector<T> ReadVec(uint64_t address, size_t count) {
            std::vector<T> buffer(count);
            size_t bytes = count * sizeof(T);

            if (debug)
                ReadProcessMemory(target_module, (LPVOID) address, buffer.data(), bytes, nullptr);
            else
                ReadMemory(address, buffer.data(), bytes);

            return buffer;
        }

        template<typename T>
        [[nodiscard]] std::vector<T> ReadList(uint64_t address, size_t count) {
            std::vector<T> buffer(count);

            if (!address)
                return buffer;

            uintptr_t first = Read<uintptr_t>(address + 0x10);
            if (!first)
                return buffer;

            size_t bytes = count * sizeof(T);

            if (debug)
                ReadProcessMemory(target_module, (LPVOID) (first + 0x20), buffer.data(), bytes, nullptr);
            else
                ReadMemory(first + 0x20, buffer.data(), bytes);

            return buffer;
        }

        template<typename T>
        auto Write(uintptr_t address, T value) -> bool {
            if (debug) {
                SIZE_T bytesWritten = 0;
                return WriteProcessMemory(
                    target_module,
                    (LPVOID) address,
                    &value,
                    sizeof(T),
                    &bytesWritten
                );
            } else {
                RequestData request = {};
                request.process_id = process_ID;
                request.address = address;
                request.buffer = (UINT64) &value;
                request.size = sizeof(T);


                DWORD bytesReturned = 0;
                return DeviceIoControl(
                    driver_rdy,
                    Legend_Write,
                    &request,
                    sizeof(request),
                    &request,
                    sizeof(request),
                    &bytesReturned,
                    nullptr
                );
            }
        }

        auto WriteMemory(DWORD pid, uintptr_t address, void *buffer, size_t size) -> bool {
            RequestData request{};
            request.process_id = pid;
            request.address = address;
            request.buffer = (UINT64) buffer;
            request.size = size;

            DWORD bytes_returned = 0;
            BOOL result = DeviceIoControl(
                driver_rdy,
                Legend_Write,
                &request,
                sizeof(request),
                &request,
                sizeof(request),
                &bytes_returned,
                nullptr
            );

            if (!result) {
                printf("[-] DeviceIoControl failed: %d\n", GetLastError());
                return false;
            }
            return true;
        }

        auto Allocate(DWORD pid, size_t size, ULONG allocation_type = MEM_COMMIT | MEM_RESERVE,
                      ULONG protect = PAGE_EXECUTE_READWRITE) -> void * {
            RequestData request = {};
            request.process_id = pid;
            request.address = 0;
            request.size = size;
            request.allocation_type = allocation_type;
            request.protect = protect;


            DWORD bytesReturned = 0;
            printf("[DEBUG] Requesting allocation: pid=%d, size=0x%zx\n", pid, size);

            if (DeviceIoControl(
                driver_rdy,
                Legend_Allocate,
                &request,
                sizeof(request),
                &request,
                sizeof(request),
                &bytesReturned,
                nullptr
            )) {
                if (request.address == 0) {
                    printf("[ERROR] Driver returned NULL address\n");
                    return nullptr;
                }
                printf("[+] Allocated at: 0x%llx\n", request.address);
                return (void *) request.address;
            }

            printf("[ERROR] DeviceIoControl failed: %d (0x%X)\n", GetLastError(), GetLastError());
            return nullptr;
        }

        auto Protect(DWORD pid, void *address, size_t size, ULONG protect) -> bool {
            RequestData request = {};
            request.process_id = pid;
            request.address = (UINT64) address;
            request.size = size;
            request.protect = protect;


            DWORD bytesReturned = 0;
            return DeviceIoControl(
                driver_rdy,
                Legend_Protect,
                &request,
                sizeof(request),
                &request,
                sizeof(request),
                &bytesReturned,
                nullptr
            );
        }

        auto Free(DWORD pid, void *address) -> bool {
            RequestData request = {};
            request.process_id = pid;
            request.address = (UINT64) address;


            DWORD bytesReturned = 0;
            return DeviceIoControl(
                driver_rdy,
                Legend_Free,
                &request,
                sizeof(request),
                &request,
                sizeof(request),
                &bytesReturned,
                nullptr
            );
        }

        auto _CopyMemory(DWORD current_pid, DWORD target_pid, void *current_address, void *target_address,
                         size_t size) -> bool {
            RequestData request = {};
            request.current_process_id = current_pid;
            request.process_id = target_pid;
            request.current_address = (UINT64) current_address;
            request.address = (UINT64) target_address;
            request.size = size;


            DWORD bytesReturned = 0;
            return DeviceIoControl(
                driver_rdy,
                Legend_Copy,
                &request,
                sizeof(request),
                &request,
                sizeof(request),
                &bytesReturned,
                nullptr
            );
        }

        template<typename T>
        [[nodiscard]] T ReadChain(uintptr_t va, std::vector<uint64_t> chain) {
            uint64_t current = va;
            for (size_t i = 0; i < chain.size() - 1; i++)
                current = Read<uint64_t>(current + chain[i]);
            return Read<T>(current + chain[chain.size() - 1]);
        }

        [[nodiscard]] std::string ReadString(uint64_t address, int size) {
            std::unique_ptr<char[]> buffer(new char[size]);
            if (debug)
                ReadProcessMemory(target_module, (LPVOID) address, buffer.get(), size, nullptr);
            else
                ReadMemory(address, buffer.get(), size);

            return std::string(buffer.get());
        }

        [[nodiscard]] auto ReadCharString(uint64_t ptr, size_t maxLen = 128) -> std::string {
            if (!ptr) return "";
            char buf[129] = {};
            ReadMemory(ptr, buf, maxLen);
            buf[maxLen] = 0;
            for (int i = 0; i < (int)maxLen; i++) {
                if (buf[i] == 0) break;
                if (!isprint((unsigned char)buf[i])) return "";
            }
            return std::string(buf);
        }

        [[nodiscard]] std::string ReadWstr(uintptr_t address) {
            wchar_t buffer[1024];

            if (debug)
                ReadProcessMemory(target_module, reinterpret_cast<PVOID>(address), &buffer, sizeof(buffer),
                                  nullptr);
            else
                ReadMemory(address, &buffer, sizeof(buffer));

            std::wstring w_buffer(buffer);
            return std::string(w_buffer.begin(), w_buffer.end());
        }
    };

    RdyBoost *drv;
}

#endif //UNTURNED_COMMUNICATION_H
