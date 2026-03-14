#include "overlay/overlay.h"

using namespace unturned;

auto main(int argc, char *argv[]) -> int {
    bool debug_mode = false, verbose = false, hide_window = false, display_help = false;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], xorstr_("-debug")) || !strcmp(argv[i], xorstr_("-d")))
            debug_mode = true;

        if (!strcmp(argv[i], xorstr_("-verbose")) || !strcmp(argv[i], xorstr_("-v")))
            verbose = true;

        if (!strcmp(argv[i], xorstr_("-hide")))
            hide_window = true;

        if (!strcmp(argv[i], xorstr_("-s")))
            global::skip_sleep = true;

        if (!strcmp(argv[i], xorstr_("-help")) || !strcmp(argv[i], xorstr_("-?"))
            || !strcmp(argv[i], xorstr_("-h")))
            display_help = true;
    }

    if (display_help) {
        Log::Message(Log::Information, xorstr_(
                         "useage : <process> <args>\n-debug | -d : Used For Testing In Offline-Mode, Uses API Functions Rather Then The Implemented Bypass\n"
                         "-verbose | -v : Display Verbose In Console\n-s : Skip Sleeps\n-hide : Hide Application Window\n-help | -? | -h : Display Help Menu\n"),
                     0, 0);

        Log::Message(Log::Information, xorstr_("Closing In Five Seconds..."), 0, 0);
        Sleep(5000);
        return -1;
    }

    Log::verbose = verbose;

    SetConsoleMode(GetConsoleWindow(), SW_SHOW);

    if (hide_window)
        SetConsoleMode(GetConsoleWindow(), SW_HIDE);

    system(xorstr_("cls"));

    Log::CreateConsole(xorstr_("Unturned External"));

    Log::Message(Log::LogType::Success, xorstr_("Application Loaded"));

    Log::PrintBanner();

    drv = new RdyBoost(debug_mode);

    if (!drv->IsElevated()) {
        Log::Message(Log::Error, xorstr_("!Please Run This Application As Administrator!"));
        uSleep(2000);
        return -1;
    }
    Log::Message(Log::Information, xorstr_("Process Ran As Administrator"));

    if (!drv->EnableSeDebugPrivilege()) {
        Log::Message(Log::Error, xorstr_("Failed To Raise Process Privilege"));
        uSleep(2000);
        return -1;
    }

    Log::Message(Log::Information, xorstr_("Raised Process Privilege :)"));

    global::screen_size = {(float) GetSystemMetrics(0), (float) GetSystemMetrics(1)};

    Log::Message(Log::Information, xorstr_("Screen Size %dX%d"), 1, 1, (int) global::screen_size.x,
                 (int) global::screen_size.y);

    std::ifstream item_file(xorstr_(R"(L:\Current Projects\Unturned\Item Data - py\items.txt)"));
    if (item_file.is_open()) {
        global::item_data = std::string(
            std::istreambuf_iterator<char>(item_file),
            std::istreambuf_iterator<char>()
        );
        item_file.close();
    }
    Log::Message(Log::Information, "Item Data Loaded Into Process Memory :) -> size %d", 1, 1,
                 global::item_data.size());

    __try {
        if (!debug_mode) {
            Log::Message(Log::LogType::Information, xorstr_("[%] Production Mode Loaded [%]"));

            if (drv->driver_rdy == INVALID_HANDLE_VALUE) {
                Log::Message(Log::LogType::Error, xorstr_("Can't Open Handle To Exploit"));
                uSleep(2000);
                return -1;
            }

            global::process_id = drv->FindProcess(xorstr_("Unturned.exe"));
            if (!global::process_id) {
                Log::Message(Log::LogType::Error, xorstr_("Can't Get Target Process ID"));
                uSleep(2000);
                return -1;
            }
            drv->process_ID = global::process_id;

            Log::Message(Log::LogType::Success, xorstr_("Target Process ID %d"), 1, 1, global::process_id);

            global::process_image = drv->GetModule(xorstr_(L"Unturned.exe"));
            if (!global::process_image) {
                Log::Message(Log::LogType::Error, xorstr_("Can't Get Target Process Base"));
                uSleep(2000);
                return -1;
            }

            Log::Message(Log::LogType::Success, xorstr_("Target Process Image 0x%llx"), 1, 1, global::process_image);

            global::process_module = drv->GetModule(xorstr_(L"mono-2.0-bdwgc.dll"));
            if (!global::process_module) {
                Log::Message(Log::LogType::Error, xorstr_("Can't Get Target Process Module Mono-2.0-bdwgc.dll"));
                uSleep(2000);
                return -1;
            }
            Log::Message(Log::LogType::Success, xorstr_("Target Process Module Mono-2.0-bdwgc.dll 0x%llx"), 1, 1,
                         global::process_module);

            global::unity_player = drv->GetModule(xorstr_(L"UnityPlayer.dll"));
            if (!global::unity_player) {
                Log::Message(Log::LogType::Error, xorstr_("Can't Get Target Process Module UnityPlayer.dll"));
                uSleep(2000);
                return -1;
            }
            Log::Message(Log::LogType::Success, xorstr_("Target Process Module UnityPlayer.dll 0x%llx"), 1, 1,
                         global::unity_player);
        } else {
            Log::Message(Log::LogType::Information, xorstr_("[*] Debug Mode Loaded [*]"));

            global::process_id = drv->FindProcess(xorstr_("Unturned.exe"));
            if (!global::process_id) {
                Log::Message(Log::LogType::Error, xorstr_("Can't Get Target Process ID"));
                uSleep(2000);
                return -1;
            }
            drv->process_ID = global::process_id;

            Log::Message(Log::LogType::Success, xorstr_("Target Process ID %d"), 1, 1, global::process_id);

            drv->target_module = OpenProcess(PROCESS_ALL_ACCESS, 0, global::process_id);
            if (!drv->target_module) {
                Log::Message(Log::LogType::Error, xorstr_("Can't Open Target Process"));
                uSleep(2000);
                return -1;
            }

            global::process_image = drv->GetModule((L"Unturned.exe"));
            if (!global::process_image) {
                Log::Message(Log::LogType::Error, xorstr_("Can't Get Target Process Base"));
                uSleep(2000);
                return -1;
            }
            Log::Message(Log::LogType::Success, xorstr_("Target Process Image 0x%llx"), 1, 1, global::process_image);

            global::process_module = drv->GetModule(xorstr_(L"mono-2.0-bdwgc.dll"));
            if (!global::process_module) {
                Log::Message(Log::LogType::Error, xorstr_("Can't Get Target Process Module Mono-2.0-bdwgc.dll"));
                uSleep(2000);
                return -1;
            }
            Log::Message(Log::LogType::Success, xorstr_("Target Process Module Mono-2.0-bdwgc.dll 0x%llx"), 1, 1,
                         global::process_module);

            global::unity_player = drv->GetModule(xorstr_(L"UnityPlayer.dll"));
            if (!global::unity_player) {
                Log::Message(Log::LogType::Error, xorstr_("Can't Get Target Process Module UnityPlayer.dll"));
                uSleep(2000);
                return -1;
            }
            Log::Message(Log::LogType::Success, xorstr_("Target Process Module UnityPlayer.dll 0x%llx"), 1, 1,
                         global::unity_player);
        }
    }__catch(std::exception& e) {
        Log::Message(Log::Error, xorstr_("[MAIN] Memory Initialization Exception Throw %s"), 1, 1, e.what());
        uSleep(3000);
        return -1;
    }
    uSleep(1500);

    if (!dumper::DumpProcess()) {
        Log::Message(Log::Error, xorstr_("Failed To Dump Offset :("));
        uSleep(3000);
        return -1;
    }

    uSleep(2000);

    if (!sdk::Initialize()) {
        Log::Message(Log::LogType::Error, xorstr_("Can't Initialize SDK"));
        uSleep(2000);
        return -1;
    }

    sdk::cache::mmat.Init();

    uSleep(1000);

    Log::Message(Log::LogType::Thread, xorstr_("Creating Instance Threads"));

    threads::Initialization();

    uSleep(1500);

    Log::Message(Log::LogType::Information, xorstr_("Loading Cheat... Enjoy"));

    if (hide_window) {
        MessageBox(NULL, xorstr_(""), xorstr_("Cheat Loaded"), 0);
        MessageBox(NULL, xorstr_(""), xorstr_("F9 To Close Cheat"), 0);
    }

    if (!SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST)) {
        Log::Message(Log::LogType::Thread, xorstr_("Failed To Set Main Thread Priority To The Highest"));
        uSleep(2000);
        return -1;
    }

    Log::Message(Log::LogType::Thread, xorstr_("Successfully Set Main Thread Priority To The Highest"));

    overlay::Entry();

    Log::Message(Log::LogType::Success, xorstr_("Application Exiting"));
    return 0;
}
