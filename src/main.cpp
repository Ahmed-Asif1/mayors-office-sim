// Entry point for the Mayor's Office game.
// Sets Windows DPI awareness, makes sure "assets/" can be found from any launch folder,
// and starts the Game class (see include/Game.hpp).
#include "Game.hpp"

#include <exception>
#include <filesystem>
#include <iostream>

// Only compile this Windows-only block when building on Windows (_WIN32 is defined by the compiler).
#ifdef _WIN32
// WIN32_LEAN_AND_MEAN skips rarely used Windows headers so compilation stays fast.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
// NOMINMAX stops <windows.h> from defining min/max macros that break std::min and std::max.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

// Tells Windows not to blurry-upscale the window on 125%/150% laptop screens so text stays sharp.
// Loaded from user32.dll at runtime so the binary still runs on older Windows versions.
static void enableHighDpiAwareness() {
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
#endif

using namespace std;

int main(int argc, char* argv[]) {
    try {
#ifdef _WIN32
        enableHighDpiAwareness();
#endif

        // Switch working directory to the .exe folder if launched from elsewhere so "assets/" resolves.
        error_code ec;
        if (!filesystem::exists("assets", ec) && argc > 0 && argv[0] != nullptr) {
            const filesystem::path exeDir = filesystem::absolute(filesystem::path(argv[0]), ec).parent_path();
            if (!ec && filesystem::exists(exeDir / "assets", ec)) {
                filesystem::current_path(exeDir, ec);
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
