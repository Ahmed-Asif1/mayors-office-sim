# Mayor's Office: Choice-Based City Simulator

[![Build, Test & Release (Windows)](https://github.com/Ahmed-Asif1/mayors-office-sim/actions/workflows/build.yml/badge.svg)](https://github.com/Ahmed-Asif1/mayors-office-sim/actions/workflows/build.yml)

A 12-month political and editorial city-management game built in **C++20** with **SFML 3.1.0** and an embedded **SQLite 3.54.1** database.

| Field | Details |
| :--- | :--- |
| **Author** | Muhammad Ahmed |
| **CMS ID** | `588722` |
| **Class** | `BSCS16-B` |
| **Course** | Fundamentals of Computer Programming (CS-110) ΓÇö NUST |
| **Tech Stack** | C++20 ┬╖ SFML 3.1.0 (Graphics, Window, Audio) ┬╖ Embedded SQLite 3.54.1 ┬╖ CMake + Ninja |

---

## Overview

You step into City Hall for a **12-month term** as Mayor. Each month, two callersΓÇöranging from the City Treasurer and Police Chief to union leaders, journalists, judges, and underworld fixersΓÇöring your desk telephone. Every directive you sign updates the city's books, unlocks or blocks future multi-month story arcs across **43 events and 137 choices**, and prints directly onto the front page of *The Metropolitan Chronicle*.

### The Four Core Stats

- **Public Approval (0ΓÇô100%):** Reflects voter trust and multiplies monthly tax income. Falling to `0%` triggers an early recall; finishing Month 12 at `55%+` wins re-election.
- **City Treasury (\$):** Pays monthly city upkeep (`$8,000` base, plus `$3,000/mo` if you issue the one-time Emergency Bond) and funds policy choices. Hitting `$0` ends the term in bankruptcy.
- **Personal Retainer (\$):** Your private offshore account. Reaching `$120,000` unlocks the midnight **Flee Country** escape button.
- **Corruption Heat (0ΓÇô100%, hidden):** Tracks federal scrutiny behind the scenes. The number stays hidden during playΓÇöinstead, red **BREAKING!** investigative rumors appear in *The Chronicle* at Heat `20`, `40`, `60`, and `75`, and the soundtrack shifts to crisis music at Heat `60` or Month `10`.

### Key Features

- **3 Independent Save Slots** with live slot previews on the Main Menu and automatic saving after every choice and month.
- **5-Notch Municipal Tax Policy Slider** (`Very Low` ΓåÆ `Austerity`) trading monthly tax revenue against monthly Public Approval shifts.
- **One-Time Emergency Municipal Bond** unlocked when Treasury drops below `$20,000` (`+$45,000` cash injection, `-8%` Approval, `+$3,000/mo` debt service).
- **Blind Mode (`H`)** to hide choice stat previews for a harder, narrative-first playthrough.
- **End-of-Term Performance Line Chart** plotting Approval and Treasury from Month 0 to Month 12, plus a persistent **Municipal Archives** ledger of past runs.

---

## The 8 Endings

| Ending | How It Happens |
| :--- | :--- |
| **Municipal Default (Bankruptcy)** | City Treasury drops to `$0` or below |
| **Recalled Early** | Public Approval drops to `0%` before Election Night |
| **Dawn Raid (Federal Indictment)** | Hidden Corruption Heat reaches `85%+` |
| **Midnight Flight (Airport Escape)** | Click **Flee Country** (`Personal >= $120,000`) with Heat `< 75%` |
| **Intercepted on the Tarmac** | Click **Flee Country** (`Personal >= $120,000`) with Heat `>= 75%` |
| **Landslide Mandate (Honest Re-Election)** | Finish Month 12 with Approval `>= 55%` and Heat `< 40%` |
| **The Velvet Machine (Corrupt Re-Election)** | Finish Month 12 with Approval `>= 55%` and Heat `>= 40%` |
| **Concession Speech (Voted Out)** | Finish Month 12 with Approval `< 55%` |

---

## Controls & Shortcuts

| Screen | Mouse / Key | Action |
| :--- | :--- | :--- |
| **Any Screen** | `F11` or `Alt+Enter` | Toggle fullscreen / windowed mode (16:9 letterboxed) |
| **Gameplay Screens** | `M` | Mute / unmute music and sound effects *(disabled on Main Menu while typing)* |
| **Main Menu** | Type / `Backspace`, Click | Enter Mayor's name, pick Save Slot 1ΓÇô3, start/resume term, toggle Blind Mode, or open Archives |
| **Office Hub** | Click Telephone or `P` / `C` | Answer the next scheduled call |
| **Office Hub** | Click Newspaper or `N` | Open *The Metropolitan Chronicle* |
| **Office Hub** | Click Tax Notch or `Left` / `Right` (`[` / `]`) | Adjust Municipal Tax Policy (`Very Low` to `Austerity`) |
| **Office Hub** | Click End Month or `Space` / `Enter` | Settle monthly taxes/upkeep and advance to the next month |
| **Office Hub** | Click **Emergency Bond** / **Flee Country** | Issue bailout bond (`Treasury < $20,000`) or flee (`Personal >= $120,000`) |
| **Monthly Settlement** | Click button or `Space` / `Enter` / `Esc` | Dismiss settlement modal and start the next month |
| **Event Dialogue** | Click card or `1`ΓÇô`4` (top row or Numpad) | Sign that policy directive |
| **Event Dialogue** | Click button or `H` | Toggle Blind Mode (show/hide stat previews) |
| **Newspaper / Archives** | `Left` / `Right`, `Esc` | Flip pages / close back to Office Hub or Main Menu |
| **Ending Screen** | Click buttons or `Esc` | Return to Main Menu or open Municipal Archives |

---

## Architecture at a Glance

The project separates **game rules**, **data storage**, and **graphics** into three clean layers:

1. **Game Rules (`CityState.hpp` / `.cpp` + `Constants.hpp`):** Pure C++20 logic with zero SFML includes. Handles choice gating, stat clamping, monthly tax/upkeep math, and ending checksΓÇöallowing automated test tools to simulate 10,000 terms in under a second without opening a window.
2. **Database (`DatabaseManager.hpp` / `.cpp` + `assets/sql/`):** Embedded SQLite 3.54.1 using RAII connection/statement cleanup and prepared statements across 7 tables (`events`, `choices`, `save_slots`, `decision_log`, `rumors`, `past_runs`, `run_history`).
3. **Presentation & Audio (`Game.cpp`, `UIWidgets.cpp`, `AssetManager.cpp`, `AudioManager.cpp`):** 60 FPS SFML 3.1.0 loop with 16:9 letterbox scaling, Windows High-DPI awareness, Georgia editorial typography (Regular, Bold, Italic), smooth OGG music cross-fading, and procedural fallback graphics if an asset is ever missing.

---

## Project Folder Layout

```text
Mayor Game/
Γö£ΓöÇΓöÇ CMakeLists.txt           # Builds MayorsOffice, SeedCheck, and SimBot
Γö£ΓöÇΓöÇ build.bat                # One-click configure, compile, DLL copy, and test run
Γö£ΓöÇΓöÇ run.bat                  # Launches build\MayorsOffice.exe
Γö£ΓöÇΓöÇ run_tests.bat            # Runs SeedCheck.exe and SimBot.exe
Γö£ΓöÇΓöÇ include/                 # C++20 headers (.hpp)
Γöé   Γö£ΓöÇΓöÇ Constants.hpp        # All tunable numbers, thresholds, paths, and ending text
Γöé   Γö£ΓöÇΓöÇ EventModels.hpp      # Structs & enums (ScreenState, EndingType, EventData, etc.)
Γöé   Γö£ΓöÇΓöÇ CityState.hpp        # Pure game rules (zero SFML headers)
Γöé   Γö£ΓöÇΓöÇ DatabaseManager.hpp  # RAII SQLite3 wrapper and prepared-statement queries
Γöé   Γö£ΓöÇΓöÇ AssetManager.hpp     # Texture & 3 Georgia font cache with procedural fallbacks
Γöé   Γö£ΓöÇΓöÇ AudioManager.hpp     # Streaming OGG music cross-fader, WAV SFX pool, mute toggle
Γöé   Γö£ΓöÇΓöÇ UIWidgets.hpp        # Text wrapping/fitting, panels, buttons, choice cards, hotspots
Γöé   ΓööΓöÇΓöÇ Game.hpp             # 60 FPS loop, input routing, and 6 screen renderers
Γö£ΓöÇΓöÇ src/                     # C++20 implementation files (.cpp)
Γö£ΓöÇΓöÇ tests/                   # Window-free automated verification tools
Γöé   Γö£ΓöÇΓöÇ seed_check.cpp       # Validates all 43 events, 137 choices, flags, and soft-lock safety
Γöé   ΓööΓöÇΓöÇ sim_bot.cpp          # Simulates 10,000 terms to verify all 8 endings & balance
Γö£ΓöÇΓöÇ third_party/
Γöé   Γö£ΓöÇΓöÇ sqlite3.c / .h       # Embedded SQLite 3.54.1 amalgamation (compiled in directly)
Γöé   ΓööΓöÇΓöÇ sfml-3.1.0/          # Local static SFML 3.1.0 SDK (git-ignored)
ΓööΓöÇΓöÇ assets/
    Γö£ΓöÇΓöÇ sql/                 # schema.sql (7 tables) and seed.sql (43 events, 137 choices, 4 rumors)
    Γö£ΓöÇΓöÇ fonts/               # 3 Georgia editorial TrueType fonts (regular, bold, italic)
    Γö£ΓöÇΓöÇ textures/            # Office desk art, City Hall seal, 9 portraits, 8 ending photos
    ΓööΓöÇΓöÇ audio/               # 5 OGG music tracks + 7 WAV sound effects / ending stingers
```

---

## Prerequisites

- **C++20 compiler:** MSYS2 UCRT64 GCC (`C:\msys64\ucrt64\bin`) on Windows (or GCC/Clang/MSVC elsewhere)
- **CMake 3.16+** and **Ninja**
- **SFML 3.1.0** static libraries placed in `third_party/sfml-3.1.0/` (built with the matching compiler)
- **SQLite 3.54.1:** Already bundled in `third_party/sqlite3.c` and `third_party/sqlite3.h` ΓÇö no external database server needed

---

## How to Build, Run & Test

### 1. Build Everything (and Run Automated Checks)

Double-click **`build.bat`** or run from a terminal inside `Mayor Game/`:

```powershell
cmd /c build.bat
```

This configures CMake + Ninja in Release mode with `-Wall -Wextra`, compiles `MayorsOffice.exe`, `SeedCheck.exe`, and `SimBot.exe` into `build/`, copies the required runtime DLLs and `assets/`, and runs both test suites automatically.

### 2. Play the Game

Double-click **`run.bat`** (or launch `build\MayorsOffice.exe`).

- **Resetting saves cleanly:** Delete `build\mayors_office.db`. On next launch, the game automatically recreates a fresh database from `assets/sql/schema.sql` and `assets/sql/seed.sql`.
- **Sharing a playable copy:** Zip the contents of `build/` (`MayorsOffice.exe`, the copied `.dll` files, and `build/assets/`, minus `mayors_office.db`) ΓÇö recipients can unzip and run `MayorsOffice.exe` directly without installing MSYS2 or SFML.

### 3. Run the Automated Tests Standalone

Double-click **`run_tests.bat`**, or run from PowerShell:

```powershell
& ".\build\SeedCheck.exe" --no-pause
& ".\build\SimBot.exe" --no-pause
```

- **`SeedCheck.exe`** verifies all 43 events, 137 choices, earlier-month flag callbacks, soft-lock-proof fallback choices, pure-narrative choice text, and all 4 hidden-heat rumor tiers.
- **`SimBot.exe`** simulates 10,000 full 12-month terms using `CityState` + SQLite with no graphics window and confirms all 8 endings are reachable and balanced.
