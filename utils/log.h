#ifndef UNTURNED_LOG_H
#define UNTURNED_LOG_H

//100% claude generated <3

#define CLR_RESET       "\033[0m"
#define CLR_DIM         "\033[2m"
#define CLR_BOLD        "\033[1m"
#define CLR_BRACKET     "\033[38;2;50;50;70m"
#define CLR_TIME        "\033[38;2;80;80;120m"
#define CLR_SEPARATOR   "\033[38;2;30;30;50m"
#define CLR_NORMAL      "\033[38;2;120;140;180m"
#define CLR_WARNING     "\033[38;2;255;180;50m"
#define CLR_ERROR       "\033[38;2;255;70;70m"
#define CLR_SUCCESS     "\033[38;2;80;220;120m"
#define CLR_INFO        "\033[38;2;140;180;255m"
#define CLR_NORMAL_DIM  "\033[38;2;60;70;90m"
#define CLR_WARNING_DIM "\033[38;2;120;85;25m"
#define CLR_ERROR_DIM   "\033[38;2;120;35;35m"
#define CLR_SUCCESS_DIM "\033[38;2;40;110;60m"
#define CLR_INFO_DIM    "\033[38;2;70;90;130m"
#define CLR_SDK       "\033[38;2;255;140;0m"
#define CLR_SDK_DIM   "\033[38;2;120;65;0m"
#define CLR_CACHE     "\033[38;2;180;80;255m"
#define CLR_CACHE_DIM "\033[38;2;85;35;120m"
#define CLR_THREAD     "\033[38;2;0;220;200m"
#define CLR_THREAD_DIM "\033[38;2;0;100;90m"

namespace unturned {
    namespace Log {
        bool verbose = true;

        enum LogType : int {
            Normal = 0,
            Warning = 1,
            Error = 2,
            Success = 3,
            Information = 4,
            SDK = 5,
            Cache = 6,
            Thread = 7,
        };


        struct LogMeta {
            const char *icon;
            const char *label;
            const char *color;
            const char *dim_color;
        };


        static const LogMeta META[] = {
            {"○", "NORM", CLR_NORMAL, CLR_NORMAL_DIM},
            {"◆", "WARN", CLR_WARNING, CLR_WARNING_DIM},
            {"✕", "FAIL", CLR_ERROR, CLR_ERROR_DIM},
            {"✓", "GOOD", CLR_SUCCESS, CLR_SUCCESS_DIM},
            {"»", "INFO", CLR_INFO, CLR_INFO_DIM},
            {"⬡", "SDK ", CLR_SDK, CLR_SDK_DIM},
            {"▣", "CACHE", CLR_CACHE, CLR_CACHE_DIM},
            {"⟳", "THRD", CLR_THREAD, CLR_THREAD_DIM},
        };

        auto Message(LogType type, const char *str,
                     bool timestamp = true, bool log_type = true,
                     ...) -> void {
            if (!verbose) return;

            va_list args;
            va_start(args, log_type);

            const LogMeta &m = META[type];

            printf("%s│%s ", m.dim_color, CLR_RESET);

            if (timestamp) {
                auto now = std::chrono::system_clock::now();
                auto time_t = std::chrono::system_clock::to_time_t(now);
                auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
                std::tm localTime;
                localtime_s(&localTime, &time_t);
                printf("%s%02d:%02d:%02d%s.%s%03d%s  ",
                       CLR_TIME,
                       localTime.tm_hour, localTime.tm_min, localTime.tm_sec,
                       CLR_SEPARATOR,
                       "\033[38;2;60;60;90m",
                       (int) ms.count(),
                       CLR_RESET);
            }

            if (log_type) {
                printf("%s%s %s%-4s%s  ", m.color, m.icon, m.dim_color, m.label, CLR_RESET);
            }

            printf("%s", m.color);
            vprintf(str, args);
            printf("%s\n", CLR_RESET);

            va_end(args);
        }

        template<typename T>
        auto Input(LogType type, const char *prompt,
                   bool timestamp = true, bool log_type = true,
                   ...) -> T {
            va_list args;
            va_start(args, log_type);

            const LogMeta &m = META[type];

            printf("%s┤%s ", m.color, CLR_RESET);

            if (timestamp) {
                auto now = std::chrono::system_clock::now();
                auto time_t = std::chrono::system_clock::to_time_t(now);
                auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
                std::tm localTime;
                localtime_s(&localTime, &time_t);
                printf("%s%02d:%02d:%02d.%03d%s  ", CLR_TIME,
                       localTime.tm_hour, localTime.tm_min, localTime.tm_sec,
                       (int) ms.count(), CLR_RESET);
            }

            printf("%s? INPUT  %s", m.color, CLR_RESET);
            vprintf(prompt, args);
            printf(" %s›%s ", m.color, CLR_RESET);
            fflush(stdout);
            va_end(args);

            T input;
            std::cin >> input;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return input;
        }

        auto CreateConsole(const char *title) {
            SetConsoleOutputCP(CP_UTF8);
            SetConsoleCP(CP_UTF8);

            HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
            DWORD mode = 0;
            GetConsoleMode(hConsole, &mode);
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hConsole, mode);

            CONSOLE_FONT_INFOEX cfi = {};
            cfi.cbSize = sizeof(cfi);
            cfi.nFont = 0;
            cfi.dwFontSize.X = 0;
            cfi.dwFontSize.Y = 16;
            cfi.FontFamily = FF_DONTCARE;
            cfi.FontWeight = FW_NORMAL;
            wcscpy_s(cfi.FaceName, L"Cascadia Mono");
            SetCurrentConsoleFontEx(hConsole, FALSE, &cfi);

            CONSOLE_SCREEN_BUFFER_INFO csbi;
            GetConsoleScreenBufferInfo(hConsole, &csbi);
            COORD bufferSize = {500, csbi.dwSize.Y};
            SetConsoleScreenBufferSize(hConsole, bufferSize);
            SMALL_RECT windowSize = {0, 0, 499, csbi.srWindow.Bottom};
            SetConsoleWindowInfo(hConsole, TRUE, &windowSize);

            CONSOLE_SCREEN_BUFFER_INFOEX csbiex = {};
            csbiex.cbSize = sizeof(csbiex);
            GetConsoleScreenBufferInfoEx(hConsole, &csbiex);
            csbiex.ColorTable[0] = RGB(8, 8, 14);
            SetConsoleScreenBufferInfoEx(hConsole, &csbiex);

            SetConsoleTitleA(title);

            HWND hwnd = GetConsoleWindow();
            if (hwnd) {
                SetWindowPos(hwnd, HWND_TOP, 100, 100, 910, 790, SWP_SHOWWINDOW);
            }
        }

        auto PrintBanner() -> void {
            if (!verbose) return;

            HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
            CONSOLE_SCREEN_BUFFER_INFO csbi;
            GetConsoleScreenBufferInfo(hConsole, &csbi);
            int console_width = csbi.srWindow.Right - csbi.srWindow.Left + 1;

            const int banner_width = 54;
            int pad = (console_width - banner_width) / 2;
            if (pad < 0) pad = 0;
            std::string p(pad, ' ');
            const char *P = p.c_str();

            const char *lines[] = {
                "   ██╗     ███████╗ ██████╗ ███████╗███╗  ██╗██████╗ ",
                "   ██║     ██╔════╝██╔════╝ ██╔════╝████╗ ██║██╔══██╗",
                "   ██║     █████╗  ██║  ███╗█████╗  ██╔██╗██║██║  ██║",
                "   ██║     ██╔══╝  ██║   ██║██╔══╝  ██║╚████║██║  ██║",
                "   ███████╗███████╗╚██████╔╝███████╗██║ ╚███║██████╔╝",
                "   ╚══════╝╚══════╝ ╚═════╝ ╚══════╝╚═╝  ╚══╝╚═════╝ ",
            };

            const char *colors[] = {
                "\033[38;2;60;100;255m",
                "\033[38;2;80;130;255m",
                "\033[38;2;100;160;255m",
                "\033[38;2;120;185;255m",
                "\033[38;2;140;210;255m",
                "\033[38;2;160;230;255m",
            };

            printf("\n");
            for (int i = 0; i < 6; i++)
                printf("%s%s%s\n", P, colors[i], lines[i]);

            printf("\n%s\033[38;2;25;25;40m╔══════════════════════════════════════════════════════╗\n", P);
            printf("%s║  \033[38;2;80;80;120mExternal  \033[38;2;50;50;80m│\033[38;2;160;160;200m  By Legend"
                   "  \033[38;2;50;50;80m│\033[38;2;80;80;120m  %-12s\033[38;2;25;25;40m             ║\n", P, __DATE__);
            printf("%s╚══════════════════════════════════════════════════════╝\n\n", P);

            printf(CLR_RESET);
        }
    }
}

#endif //UNTURNED_LOG_H
