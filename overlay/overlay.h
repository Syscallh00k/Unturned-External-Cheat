#ifndef UNTURNED_OVERLAY_H
#define UNTURNED_OVERLAY_H

#include "../threads/thread.h"
#include "menu.h"

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace unturned::overlay {
    IDirect3D9Ex *p_Object = nullptr;
    IDirect3DDevice9Ex *p_Device = nullptr;
    D3DPRESENT_PARAMETERS p_Params = {0};

    HWND GameWnd = nullptr;
    HWND MyWnd = nullptr;

    float width = 1920.f;
    float height = 1080.f;
    bool menuOpen = false;

    float overlay_fps = 0.f;
    float frame_time = 0.f;
    LARGE_INTEGER qpc_freq = {};
    LARGE_INTEGER qpc_last = {};

    RECT cached_rc = {};
    DWORD last_rc_check = 0;

    float proc_cpu = 0.f;
    float proc_ram_mb = 0.f;
    ULARGE_INTEGER cpu_last_sys = {};
    ULARGE_INTEGER cpu_last_usr = {};
    ULARGE_INTEGER cpu_last_wall = {};
    DWORD num_processors = 1;
    DWORD last_stats_check = 0;
    ULONGLONG proc_start_tick = 0;

    auto UpdateFPS() -> void {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        float delta = (float) (now.QuadPart - qpc_last.QuadPart) / (float) qpc_freq.QuadPart;
        qpc_last = now;
        frame_time = delta * 1000.f;
        overlay_fps = overlay_fps * 0.9f + (1.f / delta) * 0.1f;
    }

    auto UpdateProcStats() -> void {
        DWORD now_ms = GetTickCount();
        if (now_ms - last_stats_check < 1000) return;
        last_stats_check = now_ms;

        HANDLE hProc = GetCurrentProcess();

        PROCESS_MEMORY_COUNTERS pmi = {};
        if (GetProcessMemoryInfo(hProc, &pmi, sizeof(pmi)))
            proc_ram_mb = (float) pmi.WorkingSetSize / (1024.f * 1024.f);

        FILETIME ftCreation, ftExit, ftKernel, ftUser, ftNow;
        GetSystemTimeAsFileTime(&ftNow);

        if (GetProcessTimes(hProc, &ftCreation, &ftExit, &ftKernel, &ftUser)) {
            ULARGE_INTEGER sys, usr, wall;
            sys.LowPart = ftKernel.dwLowDateTime;
            sys.HighPart = ftKernel.dwHighDateTime;
            usr.LowPart = ftUser.dwLowDateTime;
            usr.HighPart = ftUser.dwHighDateTime;
            wall.LowPart = ftNow.dwLowDateTime;
            wall.HighPart = ftNow.dwHighDateTime;

            ULONGLONG delta_cpu = (sys.QuadPart - cpu_last_sys.QuadPart)
                                  + (usr.QuadPart - cpu_last_usr.QuadPart);
            ULONGLONG delta_wall = wall.QuadPart - cpu_last_wall.QuadPart;

            if (delta_wall > 0)
                proc_cpu = (float) ((double) delta_cpu / (double) (delta_wall * num_processors) * 100.0);

            cpu_last_sys = sys;
            cpu_last_usr = usr;
            cpu_last_wall = wall;
        }
    }

    auto FormatUptime(char *buf, size_t sz) -> void {
        ULONGLONG elapsed_ms = GetTickCount64() - proc_start_tick;
        DWORD secs = (DWORD) (elapsed_ms / 1000ULL);
        DWORD hrs = secs / 3600;
        DWORD mins = (secs % 3600) / 60;
        DWORD s = secs % 60;
        snprintf(buf, sz, "%02u:%02u:%02u", hrs, mins, s);
    }

    auto __fastcall wnd_proc(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam) -> LRESULT {
        if (ImGui_ImplWin32_WndProcHandler(hWnd, Message, wParam, lParam))
            return TRUE;

        switch (Message) {
            case WM_SYSCOMMAND:
                if ((wParam & 0xfff0) == SC_KEYMENU) return 0;
                break;
            case WM_DESTROY:
                PostQuitMessage(0);
                return 0;
            case WM_CLOSE:
                return 0;
        }
        return DefWindowProc(hWnd, Message, wParam, lParam);
    }

    auto __fastcall SetupWindow() -> bool {
        const char *class_name = ("LegendWnd");

        WNDCLASSEX wClass = {sizeof(WNDCLASSEX)};
        wClass.style = CS_CLASSDC;
        wClass.lpfnWndProc = wnd_proc;
        wClass.hInstance = GetModuleHandleA(nullptr);
        wClass.lpszClassName = class_name;

        if (!RegisterClassEx(&wClass)) {
            Log::Message(Log::LogType::Error, xorstr_("RegisterClassEx failed: %lu"), 1, 1, GetLastError());
            return false;
        }

        while (!GameWnd) {
            GameWnd = FindWindowA(xorstr_("UnityWndClass"), nullptr);
            if (!GameWnd) Sleep(500);
        }

        GetWindowRect(GameWnd, &cached_rc);
        width = static_cast<float>(cached_rc.right - cached_rc.left);
        height = static_cast<float>(cached_rc.bottom - cached_rc.top);

        MyWnd = CreateWindowExA(
            WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW,
            class_name, nullptr, WS_POPUP,
            cached_rc.left, cached_rc.top,
            static_cast<int>(width), static_cast<int>(height),
            nullptr, nullptr, GetModuleHandleA(nullptr), nullptr
        );

        if (!MyWnd) {
            Log::Message(Log::LogType::Error, xorstr_("CreateWindowExA failed: %lu"), 1, 1, GetLastError());
            return false;
        }

        MARGINS margin = {-1};
        DwmExtendFrameIntoClientArea(MyWnd, &margin);
        SetLayeredWindowAttributes(MyWnd, RGB(0, 0, 0), 255, LWA_ALPHA);
        SetWindowPos(MyWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
        ShowWindow(MyWnd, SW_SHOW);
        UpdateWindow(MyWnd);

        return true;
    }

    auto SetupDirectX() -> bool {
        if (FAILED(Direct3DCreate9Ex(D3D_SDK_VERSION, &p_Object))) {
            Log::Message(Log::LogType::Error, xorstr_("Direct3DCreate9Ex failed"));
            return false;
        }

        ZeroMemory(&p_Params, sizeof(p_Params));
        p_Params.Windowed = TRUE;
        p_Params.SwapEffect = D3DSWAPEFFECT_DISCARD;
        p_Params.hDeviceWindow = MyWnd;
        p_Params.MultiSampleQuality = D3DMULTISAMPLE_NONE;
        p_Params.BackBufferFormat = D3DFMT_A8R8G8B8;
        p_Params.BackBufferWidth = static_cast<UINT>(width);
        p_Params.BackBufferHeight = static_cast<UINT>(height);
        p_Params.EnableAutoDepthStencil = TRUE;
        p_Params.AutoDepthStencilFormat = D3DFMT_D16;
        p_Params.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;

        HRESULT hr = p_Object->CreateDeviceEx(
            D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, MyWnd,
            D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED,
            &p_Params, nullptr, &p_Device
        );

        if (FAILED(hr)) {
            Log::Message(Log::LogType::Error, xorstr_("CreateDeviceEx failed: 0x%lx"), 1, 1, hr);
            p_Object->Release();
            return false;
        }

        p_Object->Release();
        p_Object = nullptr;

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui::StyleColorsDark();

        ImGuiIO &io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
        io.IniFilename = nullptr;
        io.LogFilename = nullptr;

        io.Fonts->AddFontFromFileTTF(xorstr_("C:\\Windows\\Fonts\\arial.ttf"), 14.f);

        ImGui_ImplWin32_Init(MyWnd);
        ImGui_ImplDX9_Init(p_Device);

        QueryPerformanceFrequency(&qpc_freq);
        QueryPerformanceCounter(&qpc_last);

        SYSTEM_INFO si = {};
        GetSystemInfo(&si);
        num_processors = si.dwNumberOfProcessors;

        FILETIME ftNow;
        GetSystemTimeAsFileTime(&ftNow);
        cpu_last_wall.LowPart = ftNow.dwLowDateTime;
        cpu_last_wall.HighPart = ftNow.dwHighDateTime;

        proc_start_tick = GetTickCount64();
        last_stats_check = GetTickCount();

        return true;
    }

    auto __fastcall Entry() -> WPARAM {
        if (!SetupWindow()) return 0;
        if (!SetupDirectX()) return 0;

        MSG Message = {};

        while (Message.message != WM_QUIT) {
            while (PeekMessageA(&Message, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&Message);
                DispatchMessageA(&Message);
                if (Message.message == WM_QUIT) goto cleanup;
            }

            if (GetAsyncKeyState(VK_END) & 1) goto cleanup;

            if (GetAsyncKeyState(VK_UP) & 1) {
                menuOpen = !menuOpen;
                LONG style = GetWindowLongA(MyWnd, GWL_EXSTYLE);
                SetWindowLongA(MyWnd, GWL_EXSTYLE,
                               menuOpen
                                   ? (style & ~WS_EX_TRANSPARENT)
                                   : (style | WS_EX_TRANSPARENT));
            }

            ImGui::GetIO().MouseDrawCursor = menuOpen;

            DWORD now_ms = GetTickCount();
            if (now_ms - last_rc_check > 500) {
                last_rc_check = now_ms;
                RECT rc = {};
                GetWindowRect(GameWnd, &rc);
                if (memcmp(&rc, &cached_rc, sizeof(RECT)) != 0) {
                    cached_rc = rc;
                    width = static_cast<float>(rc.right - rc.left);
                    height = static_cast<float>(rc.bottom - rc.top);
                    SetWindowPos(MyWnd, HWND_TOPMOST,
                                 rc.left, rc.top,
                                 static_cast<int>(width), static_cast<int>(height),
                                 SWP_NOREDRAW);
                }
            }

            if (!FindWindowA("UnityWndClass", "Unturned")) {
                Log::Message(Log::Information, xorstr_("Game Closed, Process Closing Now"));
                Sleep(2000);
                exit(-1);
            }

            static bool was_valid = false;
            const bool in_game = sdk::InGame();

            if (!was_valid) {
                was_valid = in_game;
            } else if (!in_game) {
                was_valid = false;
                sdk::cache::a_cache.clear();
                sdk::cache::l_cache.clear();
                sdk::cache::p_cache.clear();
                sdk::cache::z_cache.clear();
                Log::Message(Log::Information, xorstr_("Cleared Lists On Server Disconnect"));
            }

            if (GetAsyncKeyState(VK_F9)) {
                Log::Message(Log::Information, xorstr_("Application Closing..."));
                threads::Shutdown();
                Sleep(3000);
                exit(-1);
            }

            UpdateFPS();
            UpdateProcStats();
            threads::Update();

            ImGui_ImplDX9_NewFrame();
            ImGui_ImplWin32_NewFrame();
            ImGui::NewFrame();

            if (menuOpen) menu::DrawMenu();

            ImDrawList *draw = ImGui::GetBackgroundDrawList();

            {
                ImDrawList *draw = ImGui::GetBackgroundDrawList();

                char buf[128];
                char uptime_buf[32];

                const float left_x = 10.f;
                const float right_x = 1790.f;
                const float start_y = 20.f;
                const float step = 18.f;

                float y = start_y;

                ddraw::OutlineText(draw, ImVec2(left_x, y), IM_COL32(255, 0, 100, 255),
                                   xorstr_("Unturned External By Legend"), false);
                y += step;

                snprintf(buf, sizeof(buf), "Overlay FPS: %.0f  Frame: %.2fms", overlay_fps, frame_time);
                ddraw::OutlineText(draw, ImVec2(left_x, y), IM_COL32(0, 220, 255, 255), buf, false);
                y += step;

                snprintf(buf, sizeof(buf), "%s", in_game ? "In Game" : "Not In Game");
                ddraw::OutlineText(draw, ImVec2(left_x, y), IM_COL32(0, 255, 155, 255), buf, false);
                y += step;

                snprintf(buf, sizeof(buf), "Players: %zu", sdk::cache::p_cache.size());
                ddraw::OutlineText(draw, ImVec2(left_x, y), IM_COL32(0, 255, 155, 255), buf, false);
                y += step;

                snprintf(buf, sizeof(buf), "Zombies: %zu", sdk::cache::z_cache.size());
                ddraw::OutlineText(draw, ImVec2(left_x, y), IM_COL32(155, 255, 0, 255), buf, false);
                y += step;

                snprintf(buf, sizeof(buf), "Items: %zu", sdk::cache::l_cache.size());
                ddraw::OutlineText(draw, ImVec2(left_x, y), IM_COL32(255, 200, 0, 255), buf, false);
                y += step;

                snprintf(buf, sizeof(buf), "Animals: %zu", sdk::cache::a_cache.size());
                ddraw::OutlineText(draw, ImVec2(left_x, y), IM_COL32(122, 44, 200, 255), buf, false);

                float ry = start_y;

                snprintf(buf, sizeof(buf), "CPU: %.1f%%", proc_cpu);
                ddraw::OutlineText(draw, ImVec2(right_x, ry), IM_COL32(255, 140, 0, 255), buf, false);
                ry += step;

                snprintf(buf, sizeof(buf), "RAM: %.1f MB", proc_ram_mb);
                ddraw::OutlineText(draw, ImVec2(right_x, ry), IM_COL32(180, 100, 255, 255), buf, false);
                ry += step;

                FormatUptime(uptime_buf, sizeof(uptime_buf));
                snprintf(buf, sizeof(buf), "Uptime: %s", uptime_buf);
                ddraw::OutlineText(draw, ImVec2(right_x, ry), IM_COL32(100, 220, 180, 255), buf, false);

                float py = 300.f;

                snprintf(buf, sizeof(buf), "PhysX Dynamic Actors: %zu",
                         sdk::physx::g_dynamic_actors ? sdk::physx::g_dynamic_actors->size() : 0);
                ddraw::OutlineText(draw, ImVec2(left_x, py), IM_COL32(255, 120, 0, 255), buf, false);
                py += step;

                static std::uint64_t root_domain = (std::uint64_t) encryption::mono::GetRootDomain();
                snprintf(buf, sizeof(buf), "Root Domain: 0x%zllx", root_domain);
                ddraw::OutlineText(draw, ImVec2(left_x, py), IM_COL32(120, 255, 120, 255), buf, false);
                py += step;

                static std::uint64_t physics_instance = (std::uint64_t) sdk::physx::GetPhysicsInstance();
                snprintf(buf, sizeof(buf), "physx::NpPhysics::mInstance: 0x%zllx", physics_instance);
                ddraw::OutlineText(draw, ImVec2(left_x, py), IM_COL32(200, 120, 255, 255), buf, false);
            }


            if (features::aimbot::fov_circle)
                draw->AddCircle(
                    ImVec2(global::screen_size.x * 0.5f, global::screen_size.y * 0.5f),
                    features::aimbot::fov_size,
                    ImColor(features::aimbot::colors::fov_circle[0], features::aimbot::colors::fov_circle[1],
                            features::aimbot::colors::fov_circle[2], features::aimbot::colors::fov_circle[3]));

            entry::EntryPoint(draw);

            ImGui::EndFrame();

            if (features::visuals::players::local_player::hand_chams) {
                static int old_selection = -1;

                int current_selection = features::visuals::players::local_player::hand_material_selection;

                if (old_selection != current_selection) {
                    std::uint64_t new_id = sdk::cache::mmat.Update(current_selection);
                    if (new_id)
                        features::visuals::players::local_player::hand_material_id = new_id;
                    old_selection = current_selection;
                }
            }

            if (features::visuals::players::local_player::chams) {
                static int old_selection = -1;
                int current_selection = features::visuals::players::local_player::material_selection;

                if (old_selection != current_selection) {
                    std::uint64_t new_id = sdk::cache::mmat.Update(current_selection);
                    if (new_id)
                        features::visuals::players::local_player::material_id = new_id;
                    old_selection = current_selection;
                }
            }

            if (features::visuals::players::local_player::weapon_chams) {
                static int old_selection = -1;
                int current_selection = features::visuals::players::local_player::weapon_material_selection;

                if (old_selection != current_selection) {
                    std::uint64_t new_id = sdk::cache::mmat.Update(current_selection);
                    if (new_id)
                        features::visuals::players::local_player::weapon_material_id = new_id;
                    old_selection = current_selection;
                }
            }

            if (features::visuals::zombies::chams) {
                static int old_selection = -1;
                int current_selection = features::visuals::zombies::material_selection;

                if (old_selection != current_selection) {
                    std::uint64_t new_id = sdk::cache::mmat.Update(current_selection);
                    if (new_id)
                        features::visuals::zombies::material_id = new_id;
                    old_selection = current_selection;
                }
            }

            if (features::visuals::animals::chams) {
                static int old_selection = -1;
                int current_selection = features::visuals::animals::material_selection;

                if (old_selection != current_selection) {
                    std::uint64_t new_id = sdk::cache::mmat.Update(current_selection);
                    if (new_id)
                        features::visuals::animals::material_id = new_id;
                    old_selection = current_selection;
                }
            }

            if (GetAsyncKeyState(VK_F2)) {
                sdk::cache::mmat.DumpOutput();
            }

            p_Device->Clear(0, nullptr,
                            D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                            D3DCOLOR_ARGB(0, 0, 0, 0), 1.0f, 0);

            if (SUCCEEDED(p_Device->BeginScene())) {
                p_Device->SetRenderState(D3DRS_ZENABLE, FALSE);
                p_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
                p_Device->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
                ImGui::Render();
                ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
                p_Device->EndScene();
            }

            HRESULT hr = p_Device->Present(nullptr, nullptr, nullptr, nullptr);
            if (hr == D3DERR_DEVICELOST &&
                p_Device->TestCooperativeLevel() == D3DERR_DEVICENOTRESET) {
                ImGui_ImplDX9_InvalidateDeviceObjects();
                p_Device->Reset(&p_Params);
                ImGui_ImplDX9_CreateDeviceObjects();
            }
        }

    cleanup:
        ImGui_ImplDX9_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        if (p_Device) {
            p_Device->Release();
            p_Device = nullptr;
        }
        DestroyWindow(MyWnd);
        return Message.wParam;
    }
}
#endif //UNTURNED_OVERLAY_H
