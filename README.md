# Mayor's Office: Choice-Based City Simulator

[![Build, Test & Release (Windows)](https://github.com/Ahmed-Asif1/mayors-office-sim/actions/workflows/build.yml/badge.svg)](https://github.com/Ahmed-Asif1/mayors-office-sim/actions/workflows/build.yml)
[![Release v1.0.0](https://img.shields.io/github/v/release/Ahmed-Asif1/mayors-office-sim?label=Download)](https://github.com/Ahmed-Asif1/mayors-office-sim/releases/tag/1.0.0)
![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus&logoColor=white)
![SFML 3.1.0](https://img.shields.io/badge/SFML-3.1.0-8CC445)
![SQLite 3.54.1](https://img.shields.io/badge/SQLite-3.54.1-003B57?logo=sqlite&logoColor=white)

A 12-month political city-management game written in **C++20** with **SFML 3.1.0** and embedded **SQLite 3.54.1**. Sit behind a 1950s Mayor's desk, answer two calls a month, set taxes, read the fallout in *The Metropolitan Chronicle*, and try to survive until Election Night.

![Mayor's Office Desk](docs/screenshots/office-desk.png)

> **Quick Play (Windows x64):** Grab `MayorsOffice-Windows-x64.zip` from the [v1.0.0 Release](https://github.com/Ahmed-Asif1/mayors-office-sim/releases/tag/1.0.0), unzip it, and run `MayorsOffice.exe`. No installer or database setup needed.

---

## Screenshots

| Main Menu (3 Save Slots) | Crisis Mode Desk (Storm & Escape) |
| :---: | :---: |
| ![Main Menu](docs/screenshots/main-menu.png) | ![Crisis Desk](docs/screenshots/crisis-desk.png) |
| **Phone Call Decisions** | **15s Urgent Call & Locked Choices** |
| ![Phone Call](docs/screenshots/phone-call.png) | ![Urgent & Locked Call](docs/screenshots/urgent-locked-call.png) |
| **Executive Orders Dossier** | **The Metropolitan Chronicle** |
| ![Executive Orders](docs/screenshots/executive-orders.png) | ![Newspaper](docs/screenshots/newspaper.png) |
| **City Hall Archives (Past Terms)** | **8-Ending Trophy Gallery** |
| ![Archives](docs/screenshots/archives.png) | ![Trophy Gallery](docs/screenshots/trophies.png) |

| Special-Edition Ending Report & 12-Month Chart |
| :---: |
| ![Ending Report](docs/screenshots/ending-raid.png) |

---

## How the Game Works

You serve one **12-month term** in City Hall. Every month, two callers ring your desk phone: the City Treasurer, Police Chief, Chronicle Editor, City Judge, Council Speaker, Labor Union Boss, Federal Prosecutor, real-estate developer Victor Vance, Don Moretti, and civic activists.

Every choice you sign updates the city's books, prints a front-page story, and sets story flags that unlock or block follow-up calls across **48 events and 152 choices** (including **16 timed 15-second Urgent crisis calls** with core urgent calls in Months 2, 4, 6, 8, 10, and 12, plus **6 multi-month story arcs**).

### The Four Stats

| Stat | What It Does | Watch Out For |
| :--- | :--- | :--- |
| **Public Approval** (`0-100%`) | Drives voter trust and multiplies monthly tax income. | Hitting `0%` triggers an early recall. You need `55%+` in Month 12 to win re-election. |
| **City Treasury** (`$`) | Pays `$8,000/mo` city upkeep (`+$3,000/mo` with Emergency Bond) and funds projects. | Dropping to `$0` ends the term in bankruptcy. |
| **Personal Cash** (`$`) | Your private bank account (starts at `$5,000`). | Reaching `$120,000` unlocks **Flee Country**. |
| **Corruption Heat** (`0-100%`, hidden) | Tracks federal scrutiny behind the scenes (cools by `-2` each month). | Stays hidden until the ending. Red **Breaking!** rumors appear at `20 / 40 / 60 / 75`; reaching `85%` triggers a dawn federal raid. |

### Desk Tools

- **Brass Tax Regulator:** A 5-notch desktop lever (`Very Low` to `Austerity`) whose nameplate shows both the preset and monthly approval shift (`Tax: Standard (0% Pop)`). Hovering previews the exact monthly net budget.
- **Executive Orders Folder (`O`):** Holds **Public Rally** (`-$15k` Treasury, `+6%` Approval) and **Backroom Deal** (`+$12k` Personal, `-3%` Approval, `+10` Heat) on a shared 3-month cooldown, plus **Emergency Bond** (`Treasury < $20k`) and **Midnight Charter** (`Personal >= $120k`) once unlocked. Use keys `1`-`4` inside the folder, or click **Personal (Flee!)** in the HUD once `$120k` is stashed.
- **Urgent Calls & Follow-Up Tags:** Timed 15-second Urgent calls play an immediate watch-tick cue (and ring the phone when waiting as Call 2); story-chain callbacks display a crimson **FOLLOW-UP** badge in the memo header.
- **Desk Toasts & Popups:** Brief **Hot Off the Press** strips flash headlines and unlock alerts below the floating HUD stat popups; click a toast to dismiss it early.
- **Borderless Fullscreen & Blind Mode (`H`):** Press `F11` or click `Full` for native borderless fullscreen with 2x supersampled text; toggle **Blind Mode** (`H`) to hide stat previews during calls.
- **3 Save Slots, Archives & Trophies:** Auto-saves after every decision across `Slot 1-3`. **Archives** stores a verdict-stamped **Past Terms** career ledger (with 2-step `Confirm Clear?` protection) and **Trophies (X/8)** with clickable front pages and locked hint dossiers.

---

## The 8 Endings

| Ending | Headline | How You Get It |
| :--- | :--- | :--- |
| **Municipal Default** | *City Goes Broke; State Steps In* | City Treasury drops to `$0` or below |
| **Recalled Early** | *Voters Recall Mayor Early* | Public Approval hits `0%` before Election Night |
| **Federal Raid** | *Feds Raid City Hall at Dawn* | Hidden Corruption Heat reaches `85%+` |
| **Airport Escape** | *Mayor Flees on Midnight Charter* | Board **Midnight Charter** (`Personal >= $120,000`) with Heat `< 75%` |
| **Caught Fleeing** | *Police Nab Mayor on Runway* | Board **Midnight Charter** (`Personal >= $120,000`) with Heat `>= 75%` |
| **Honest Re-Election** | *Reform Mayor Wins Second Term* | Finish Month 12 with Approval `>= 55%` and Heat `< 40%` |
| **Corrupt Re-Election** | *Crooked Mayor Keeps City Hall* | Finish Month 12 with Approval `>= 55%` and Heat `>= 40%` |
| **Voted Out** | *Voters Oust One-Term Mayor* | Finish Month 12 with Approval `< 55%` |

---

## Controls

| Where | Input | Action |
| :--- | :--- | :--- |
| **Anywhere** | `F11`, `Alt+Enter`, or HUD `Full` / `Window` | Toggle borderless fullscreen (16:9 letterboxed, 2x crisp text) |
| **Gameplay** | `M` or click `Mute` in HUD | Mute / unmute music and sound effects |
| **Main Menu** | `Enter` | Continue selected occupied slot or start new term on empty slot |
| **Office Desk** | `P` / `C`, click Phone, or click bottom call prompt | Answer the next call |
| **Office Desk** | `Left` / `Right` (`[` / `]`) or click Tax Regulator | Slide the 5-notch brass tax lever |
| **Office Desk** | `O` or click Orders Folder (`1`-`4` inside) | Open **Executive Orders** and trigger ready actions |
| **Office Desk** | `N` or click Newspaper | Read *The Metropolitan Chronicle* |
| **Office Desk** | `Space` / `Enter` | End Month and settle taxes/upkeep |
| **Office Desk** | `?`, `F1`, or `/` | Open the **Mayor's Briefing** guide |
| **Phone Call** | `Space` / `Enter` or click memo | Finish typewriter reveal immediately |
| **Phone Call** | `1`-`4`, `Up`/`Down` + `Enter`, or click card | Focus and sign that policy choice |
| **Phone Call** | `H` | Toggle Blind Mode |
| **Overlays** | `Left`/`Right`, `PageUp`/`PageDown`, Mouse Wheel | Scroll pages in Newspaper and Archives |
| **Modals / Ending** | `Esc`, or click outside modal | Close modals (`Enter`/`Space`/`Esc` closes Ending screen) |

---

## Architecture

The codebase is split into three clean layers so game rules never depend on SFML graphics:

```text
Rules (Pure C++20, zero SFML)   -> CityState, Constants.hpp, EventModels.hpp, Endings
Data  (Embedded SQLite 3.54.1)  -> DatabaseManager + assets/sql/{schema,seed}.sql
UI & Audio (SFML 3.1.0, 60 FPS) -> Game*.cpp, Layout.hpp, UIWidgets, AssetManager, AudioManager
```

Because `CityState` and `DatabaseManager` have no SFML dependency, both automated test tools (`SeedCheck.exe` and `SimBot.exe`) link the exact same rules code and run **10,000 full 12-month playthroughs in under a second** without opening a window.

<details>
<summary><strong>Project Folder Layout</strong></summary>

```text
Mayor Game/
├── CMakeLists.txt             # Builds MayorsOffice (GUI), SeedCheck, and SimBot
├── build.bat                  # Configure, compile (-Wall -Wextra), copy DLLs, run tests
├── run.bat                    # Launches build\MayorsOffice.exe
├── run_tests.bat              # Runs SeedCheck.exe and SimBot.exe
├── include/                   # C++20 headers (.hpp)
│   ├── Constants.hpp          # Balance numbers, thresholds, audio defaults, file paths
│   ├── Endings.hpp            # Ending codes, headlines, verdicts, epilogues, and trophy unlock hints
│   ├── EventModels.hpp        # Data structs, enums (ScreenState, EndingType), trimText
│   ├── CityState.hpp          # Pure game rules (zero SFML headers)
│   ├── DatabaseManager.hpp    # SQLite3 wrapper and prepared-statement queries (SqlQuery RAII)
│   ├── AssetManager.hpp       # Texture cache (setSmooth(false)), dual fonts, fallbacks
│   ├── AudioManager.hpp       # Streaming OGG music fades, 8-channel SFX pool, mute
│   ├── Layout.hpp             # Named 1280x720 screen rectangles
│   ├── UIWidgets.hpp          # Palette, text helpers, Button, ChoiceCard, StatBar, Hotspot
│   └── Game.hpp               # Main controller declaration
├── src/                       # C++20 source files (.cpp)
│   ├── main.cpp               # High-DPI + working directory setup -> Game::run()
│   ├── CityState.cpp          # Choice gating, clamping, tax/upkeep math, 8 ending checks
│   ├── DatabaseManager.cpp    # Schema/seed init, in-place save updates, news, chart history, archives, unlocked trophies
│   ├── Endings.cpp            # All 8 ending titles, captions, stories, and trophy hints
│   ├── AssetManager.cpp       # Texture & font loading with plain solid-color fallback boxes
│   ├── AudioManager.cpp       # Fade-out -> swap -> fade-in music and per-SFX scaling
│   ├── UIWidgets.cpp          # Wrapping, fitting, currency helpers, widgets
│   ├── Game.cpp               # Window setup, 60 FPS loop, update(), gameplay actions
│   ├── GameInput.cpp          # Mouse and keyboard routing for every screen and modal
│   ├── GameRender.cpp         # Main menu, HUD, office desk, summary popup, tutorial, call screen
│   └── GameRenderOverlays.cpp # Newspaper, special-edition ending + chart, archives & trophy gallery
├── tests/
│   ├── seed_check.cpp         # Validates all 48 events, 152 choices, 16 urgent calls, story chains, and unlocked trophies
│   └── sim_bot.cpp            # 10,000-run balance simulator across all 8 endings
├── third_party/
│   ├── sqlite3.c / .h         # Embedded SQLite 3.54.1
│   └── sfml-3.1.0/            # Local static SFML 3.1.0 SDK (git-ignored)
├── docs/screenshots/          # Gameplay screenshots for README
└── assets/
    ├── sql/                   # schema.sql (7 tables) and seed.sql (48 events, 152 choices, 4 rumors)
    ├── fonts/                 # 3 editorial serif TrueType fonts (paired with Segoe UI sans-serif)
    ├── textures/              # Normal/crisis office, phone, brass tax regulator, orders folder, newspaper, 12 portraits, 10 UI icons/trophies/stamp, 8 ending photos
    └── audio/                 # 8 OGG music tracks (-18 LUFS) + 9 WAV sound effects
```

</details>

---

## Build, Run & Test

### Prerequisites
- **Windows:** MSYS2 UCRT64 GCC (`C:\msys64\ucrt64\bin`), CMake 3.16+, and Ninja
- **SFML 3.1.0** static libraries in `third_party/sfml-3.1.0/`
- **SQLite 3.54.1** is already bundled in `third_party/sqlite3.c`

### Commands

```powershell
# 1. Configure, build (0 warnings with -Wall -Wextra), copy DLLs/assets, and run both test suites
cmd /c build.bat

# 2. Launch the game
cmd /c run.bat

# 3. Run automated validators on their own
& ".\build\SeedCheck.exe" --no-pause
& ".\build\SimBot.exe" --no-pause
```

- **Reset saves:** Delete `build\mayors_office.db`. On next launch, the game rebuilds a fresh database from `assets/sql/schema.sql` and `assets/sql/seed.sql`.
- **More docs:** See the [GitHub Wiki](https://github.com/Ahmed-Asif1/mayors-office-sim/wiki) for the Player Guide, Architecture breakdown, Modding Guide, and FAQ.

---

## Course Info

| Field | Details |
| :--- | :--- |
| **Author** | Muhammad Ahmed (`CMS 588722`, `BSCS16-B`) |
| **Course** | Fundamentals of Computer Programming (CS-110), NUST |
| **Stack** | C++20 · SFML 3.1.0 · Embedded SQLite 3.54.1 · CMake + Ninja |
