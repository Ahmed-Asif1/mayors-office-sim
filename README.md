# Mayor's Office: Choice-Based City Simulator

[![Build, Test & Release (Windows)](https://github.com/Ahmed-Asif1/mayors-office-sim/actions/workflows/build.yml/badge.svg)](https://github.com/Ahmed-Asif1/mayors-office-sim/actions/workflows/build.yml)

A 12-month city-management and political choice game written in **C++20** using **SFML 3.1.0** and embedded **SQLite 3.54.1**.

| Field | Details |
| :--- | :--- |
| **Author** | Muhammad Ahmed |
| **CMS ID** | `588722` |
| **Class** | `BSCS16-B` |
| **Course** | Fundamentals of Computer Programming (CS-110), NUST |
| **Tech Stack** | C++20, SFML 3.1.0 (Graphics, Window, Audio), Embedded SQLite 3.54.1, CMake + Ninja |

---

## Overview

You play as the newly elected Mayor for a **12-month term**. Each month, two callers ring your desk phone (the City Treasurer, Police Chief, Council Speaker, Federal Prosecutor, real-estate developer Victor Vance, Don Moretti, union leaders, journalists, judges, and civic activists). Every choice you sign changes the city's books, sets flags that unlock or block later events across **48 events and 152 choices** (including **10 timed 15-second Urgent crisis calls**), and prints a front-page story in *The Metropolitan Chronicle*.

### The Four Stats

- **Public Approval (0-100%):** Tracks voter trust and multiplies monthly tax income. Hitting `0%` triggers an early recall; finishing Month 12 at `55%+` wins re-election.
- **City Treasury (\$):** Pays monthly upkeep (`$8,000` base, plus `$3,000/mo` if you use the one-time Emergency Bond) and funds city projects. Dropping to `$0` ends the run in bankruptcy.
- **Personal Cash (\$):** Your private account. Reaching `$120,000` unlocks the **Flee Country** escape button.
- **Corruption Heat (0-100%, hidden):** Tracks federal scrutiny behind the scenes (cooling naturally by `2` each month if you stay quiet). The number stays hidden until the end of the term. Instead, red **Breaking!** rumor stories appear in the Newspaper at Heat `20`, `40`, `60`, and `75`, and the office art and music shift into crisis mode at Heat `60`, Approval `<= 20%`, Treasury `<= $25,000`, or Month `10`.

### Main Features

- **3 Saves (`Save 1`–`Save 3`):** Compact Main Menu card showing the pixel-art office around the edges, with clear **`Resume`** + **`New Game`** (with inline click-again overwrite confirmation) or **`Play`** on empty saves, plus automatic saving after every choice, desk action, and month.
- **3-Icon Visual How to Play:** Opens automatically on a brand-new save and can be reopened anytime from the Main Menu or `?` in the HUD.
- **5-Level Tax Slider:** Pick from `Very Low` to `Austerity` to trade monthly tax revenue against monthly Approval changes.
- **Rare Strategic Desk Actions (3-Month Cooldown):** Choose between **Public Rally** (`-$15,000` Treasury → `+6%` Approval) or **Backroom Deal** (`+$12,000` Personal Cash → `+10` hidden Heat, `-3%` Approval) once every 3 months.
- **Timed Urgent Crisis Calls & Tactile Feedback:** High-stakes calls ring with a live **15-second countdown bar** (stalling costs `-5%` Approval), typewriter caller quotes, sliding caller portraits with overlapping nameplates, icon-pill choice cards, red **`SIGNED`** stamp feedback, smooth rolling HUD numbers, floating stat delta popups, and subtle screen shake.
- **Uncluttered Desk & Graceful Blind Mode (`H`):** **Emergency Bond** and **Flee Country** stay hidden until unlocked. Turning on Blind Mode omits choice stat pills completely and centers choice text cleanly.
- **Broadsheet Newspaper & Special-Edition Endings:** Framed articles with color-coded stat impacts, a live City Hall summary strip, outcome-colored ending banners, a visual Corruption Heat meter (with an 85% raid threshold mark), a 12-month Approval/Treasury chart, and a persistent **Past Terms Archive**.

---

## The 8 Endings

| Ending | Condition |
| :--- | :--- |
| **Bankruptcy** | City Treasury drops to `$0` or below |
| **Recalled Early** | Public Approval drops to `0%` before Election Night |
| **Federal Raid** | Hidden Corruption Heat reaches `85%+` |
| **Airport Escape** | Click **Flee Country** (`Personal >= $120,000`) with Heat `< 75%` |
| **Caught Fleeing** | Click **Flee Country** (`Personal >= $120,000`) with Heat `>= 75%` |
| **Honest Re-Election** | Finish Month 12 with Approval `>= 55%` and Heat `< 40%` |
| **Corrupt Re-Election** | Finish Month 12 with Approval `>= 55%` and Heat `>= 40%` |
| **Voted Out** | Finish Month 12 with Approval `< 55%` |

---

## Controls

| Screen | Mouse / Key | Action |
| :--- | :--- | :--- |
| **Any Screen** | `F11` or `Alt+Enter` | Toggle fullscreen / windowed mode (16:9 letterboxed) |
| **Gameplay Screens** | `M` | Mute / unmute music and sound effects (disabled while typing on Main Menu) |
| **Main Menu** | Type / `Backspace`, Click | Edit Mayor's name, pick Save 1-3, click Resume / New Game / Play, open **How to Play**, toggle Blind Mode, or view Archives |
| **Office Desk** | Click `?` or press `?` / `F1` | Open the 1-page **How to Play** briefing (`Space`, `Enter`, or `Esc` to close) |
| **Office Desk** | Click Telephone or `P` / `C` | Answer the next waiting call |
| **Office Desk** | Click Newspaper or `N` | Open *The Metropolitan Chronicle* |
| **Office Desk** | Click Tax Notch or `Left` / `Right` (`[` / `]`) | Change Tax Rate (`Very Low` to `Austerity`) |
| **Office Desk** | Click End Month or `Space` / `Enter` | Settle monthly taxes and upkeep, then move to the next month |
| **Office Desk** | Click **Public Rally** / **Backroom Deal** | Use a rare strategic desk action (shares a 3-month cooldown) |
| **Office Desk** | Click **Emergency Bond** / **Flee Country** | Appears once unlocked (`Treasury < $20,000` or `Personal >= $120,000`) |
| **Month Summary** | Click button or `Space` / `Enter` / `Esc` | Close the summary popup and start the next month |
| **Phone Call** | Click memo or `Space` / `Enter` | Skip typewriter text reveal |
| **Phone Call** | Click card or `1`-`4` (top row or Numpad) | Stamp and confirm that decision |
| **Phone Call** | Click button or `H` | Toggle Blind Mode (cleanly hide/show stat pills) |
| **Newspaper / Archives** | `Left` / `Right`, `Esc` | Flip pages / close back to Office or Main Menu |
| **Ending Screen** | Click buttons or `Esc` | Return to Main Menu or open Past Terms Archive |

---

## Architecture

The codebase splits into three layers:

1. **Game Rules (`CityState`, `Constants.hpp`, `Endings`):** Pure C++20 logic with zero SFML headers. Handles choice checks, stat clamping, monthly tax/upkeep math, and ending checks so the console test tools can simulate 10,000 runs in under a second without a window.
2. **Database (`DatabaseManager` + `assets/sql/`):** Embedded SQLite 3.54.1 with automatic cleanup (`SqlQuery` calls `sqlite3_finalize` on scope exit) and prepared statements across 7 tables (`events`, `choices`, `save_slots`, `decision_log`, `rumors`, `past_runs`, `run_history`).
3. **UI & Audio (`Game*.cpp`, `Layout.hpp`, `UIWidgets`, `AssetManager`, `AudioManager`):** 60 FPS SFML 3.1.0 loop (`handleEvents -> update -> render`), 16:9 letterbox scaling, Windows High-DPI support, bundled serif fonts, smooth OGG music fades, and fallback textures if an image is missing.

---

## Folder Layout

```text
Mayor Game/
├── CMakeLists.txt             # Builds MayorsOffice, SeedCheck, and SimBot
├── build.bat                  # Configure, compile, copy DLLs, and run tests
├── run.bat                    # Launches build\MayorsOffice.exe
├── run_tests.bat              # Runs SeedCheck.exe and SimBot.exe
├── include/                   # C++20 headers (.hpp)
│   ├── Constants.hpp          # Game balance numbers, thresholds, and file paths
│   ├── Endings.hpp            # Ending codes, headlines, and epilogue lookup
│   ├── EventModels.hpp        # Data structs, enums (ScreenState, EndingType), trimText
│   ├── CityState.hpp          # Pure game rules (zero SFML headers)
│   ├── DatabaseManager.hpp    # SQLite3 wrapper and prepared-statement queries
│   ├── AssetManager.hpp       # Texture and serif font cache with fallbacks
│   ├── AudioManager.hpp       # Looping OGG music fades, 8-channel SFX pool, mute
│   ├── Layout.hpp             # Named 1280x720 screen rectangles and button positions
│   ├── UIWidgets.hpp          # Palette, text helpers, Button, ChoiceCard, StatBar, Hotspot
│   └── Game.hpp               # Main game controller declaration
├── src/                       # C++20 source files (.cpp)
│   ├── main.cpp               # Windows High-DPI + working dir setup -> Game::run()
│   ├── CityState.cpp          # Choice gating, clamping, tax/upkeep math, 8 ending checks
│   ├── DatabaseManager.cpp    # Schema/seed init, SqlQuery RAII, save/load, news, archives
│   ├── Endings.cpp            # All 8 ending titles and epilogue stories
│   ├── AssetManager.cpp       # Pixel-art texture loader, font loader, fallback generator
│   ├── AudioManager.cpp       # Fade-out -> swap -> fade-in music controller and SFX
│   ├── UIWidgets.cpp          # Text helpers, buttons, choice cards, stat bars, hotspots
│   ├── Game.cpp               # Window setup, 60 FPS loop, update(), gameplay actions
│   ├── GameInput.cpp          # Mouse and keyboard routing for every screen and modal
│   ├── GameRender.cpp         # Main menu, HUD, office desk, monthly popup, tutorial, phone call
│   └── GameRenderOverlays.cpp # Broadsheet newspaper, special-edition ending + chart, archives
├── tests/
│   ├── seed_check.cpp         # Validates all 48 events, 152 choices, urgent calls, story chains, desk actions, and soft-lock safety
│   └── sim_bot.cpp            # Simulates 10,000 terms to verify all 8 endings and balance
├── third_party/
│   ├── sqlite3.c / .h         # Embedded SQLite 3.54.1 (compiled straight into the .exe)
│   └── sfml-3.1.0/            # Local static SFML 3.1.0 SDK (git-ignored)
└── assets/
    ├── sql/                   # schema.sql (7 tables) and seed.sql (48 events, 152 choices, 10 urgent calls, 4 rumors)
    ├── fonts/                 # 3 editorial serif TrueType fonts (paired with Segoe UI sans-serif)
    ├── textures/              # Normal & crisis office, idle/ringing phone, idle/breaking paper, 12 portraits, 6 UI icons/stamp, 8 ending photos
    └── audio/                 # 8 OGG music tracks + 9 WAV sound effects
```

---

## Build, Run & Test

### Prerequisites
- **C++20 compiler:** MSYS2 UCRT64 GCC (`C:\msys64\ucrt64\bin`) on Windows (or GCC/Clang/MSVC elsewhere)
- **CMake 3.16+** and **Ninja**
- **SFML 3.1.0** static libraries in `third_party/sfml-3.1.0/`
- **SQLite 3.54.1:** Bundled in `third_party/sqlite3.c` and `sqlite3.h` (no external server needed)

### 1. Build and Verify
Run `build.bat` inside `Mayor Game/`:

```powershell
cmd /c build.bat
```

This configures CMake + Ninja in Release mode with `-Wall -Wextra`, builds `MayorsOffice.exe`, `SeedCheck.exe`, and `SimBot.exe` in `build/`, copies runtime DLLs and `assets/`, and runs both test tools.

### 2. Play
Run `run.bat` (or `build\MayorsOffice.exe`).

- **Reset saves:** Delete `build\mayors_office.db`. On next launch, the game recreates a fresh database from `assets/sql/schema.sql` and `assets/sql/seed.sql`.
- **Share a playable copy:** Zip `build/` (`MayorsOffice.exe`, the `.dll` files, and `build/assets/`, without `mayors_office.db`). Recipients can unzip and run `MayorsOffice.exe` directly.

### 3. Run Tests Alone
Run `run_tests.bat`, or from PowerShell:

```powershell
& ".\build\SeedCheck.exe" --no-pause
& ".\build\SimBot.exe" --no-pause
```
