#include "Game.hpp"

#include <exception>
#include <filesystem>
#include <iostream>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {
    // Opts into Per-Monitor DPI Awareness v2 so Windows does not blur or mis-scale
    // the window on 125%-200% displays when maximized or in fullscreen.
    void enableHighDpiAwareness() {
        HMODULE user32 = GetModuleHandleA("user32.dll");
        if (user32 != nullptr) {
            using SetDpiCtxFn = BOOL(WINAPI*)(DPI_AWARENESS_CONTEXT);
            auto setDpiCtx = reinterpret_cast<SetDpiCtxFn>(
                reinterpret_cast<void*>(GetProcAddress(user32, "SetProcessDpiAwarenessContext"))
            );
            if (setDpiCtx != nullptr && setDpiCtx(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) {
                return;
            }
        }
        SetProcessDPIAware();
    }
} // namespace
#endif

using namespace std;

int main(int argc, char* argv[]) {
    try {
#ifdef _WIN32
        enableHighDpiAwareness();
#endif

        // If launched from another folder (e.g., shortcut or IDE), switch the working
        // directory to the executable's folder so relative paths like "assets/" resolve.
        namespace fs = filesystem;
        error_code ec;
        if (!fs::exists("assets", ec) && argc > 0 && argv[0] != nullptr) {
            const fs::path exeDir = fs::absolute(fs::path(argv[0]), ec).parent_path();
            if (!ec && fs::exists(exeDir / "assets", ec)) {
                fs::current_path(exeDir, ec);
            }
        }

        Game game;
        game.run();
        return 0;
    } catch (const exception& ex) {
        cerr << "[FATAL ERROR] Unhandled exception in main: " << ex.what() << "\n";
        return 1;
    } catch (...) {
        cerr << "[FATAL ERROR] Unknown unhandled exception in main.\n";
        return 1;
    }
}
