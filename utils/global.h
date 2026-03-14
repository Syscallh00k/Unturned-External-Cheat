#ifndef UNTURNED_GLOBAL_H
#define UNTURNED_GLOBAL_H

#include <windows.h>
#include <vector>
#include <tlhelp32.h>
#include <string>
#include <iostream>
#include <cstdint>
#include <filesystem>
#include <unordered_set>
#include <winternl.h>
#include <TlHelp32.h>
#include <thread>
#include <memory>
#include <fstream>
#include <regex>
#include <atomic>
#include <mutex>
#include <chrono>
#include <codecvt>
#include <unordered_map>
#include <math.h>
#include <functional>
#include <numeric>

#include <Zydis/Zydis.h>

#include <psapi.h>
#pragma comment(lib, "psapi.lib")

#include <d3dx9core.h>
#include <d3d9.h>
#pragma comment(lib, "d3d9.lib")
#pragma comment(lib, "d3dx9.lib")

#include <dwmapi.h>
#pragma comment(lib, "dwmapi")

#include <dbghelp.h>
#pragma comment(lib, "dbghelp.lib")

#include "../imgui/imgui.h"
#include "../imgui/imgui_internal.h"
#include "../imgui/imgui_impl_win32.h"
#include "../imgui/imgui_impl_dx9.h"

#include "../sharedlock/sharedlock.h"

#include "optimization/scheduler.h"

namespace unturned {
    namespace global {
        std::uint64_t process_image;
        std::uint64_t process_module;
        std::uint64_t unity_player;
        std::uint16_t process_id;
        std::string item_data;
        bool skip_sleep = false;

    }

    auto uSleep(float ms) -> void {
        if (global::skip_sleep) return;
        Sleep(ms);
    }
}

#include "features.h"
#include "draw.h"
#include "security/xorstr.h"
#include "offsets.h"
#include "log.h"
#include "math/umath.h"
#include "driver/communication.h"
#include "disection/pdb.h"
#include "disection/disassembler.h"
#include "math/structs.h"
#include "disection/mono.h"
#include "disection/dumper.h"


#endif //UNTURNED_GLOBAL_H
