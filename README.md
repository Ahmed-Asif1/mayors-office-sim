# Mayor's Office: Choice-Based City Simulator

[![Build, Test & Release (Windows)](https://github.com/Ahmed-Asif1/mayors-office-sim/actions/workflows/build.yml/badge.svg)](https://github.com/Ahmed-Asif1/mayors-office-sim/actions/workflows/build.yml)
[![Release v1.0.0](https://img.shields.io/github/v/release/Ahmed-Asif1/mayors-office-sim?label=Download)](https://github.com/Ahmed-Asif1/mayors-office-sim/releases/tag/1.0.0)

A 12-month political city-management game written in **C++20** with **SFML 3.1.0** and embedded **SQLite 3.54.1**. Sit behind the Mayor's desk, answer two calls a month, set taxes, read the fallout in *The Metropolitan Chronicle*, and try to survive until Election Night.

![Mayor's Office Desk](docs/screenshots/office-desk.png)

> **Quick Play (Windows x64):** Grab `MayorsOffice-Windows-x64.zip` from the [v1.0.0 Release](https://github.com/Ahmed-Asif1/mayors-office-sim/releases/tag/1.0.0), unzip it, and run `MayorsOffice.exe`. No installer or database setup needed.

---

## Screenshots

| Main Menu (3 Slots) | Executive Orders Dossier |
| :---: | :---: |
| ![Main Menu](docs/screenshots/main-menu.png) | ![Executive Orders](docs/screenshots/executive-orders.png) |
| **Phone Call Decisions** | **The Metropolitan Chronicle** |
| ![Phone Call](docs/screenshots/phone-call.png) | ![Newspaper](docs/screenshots/newspaper.png) |

![Ending Report](docs/screenshots/ending-raid.png)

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

- **Brass Tax Regulator:** A 5-notch desktop lever right on the mahogany desk (`Very Low` to `Austerity`) whose nameplate shows both the preset and monthly approval shift (`Tax: Standard (0% Pop)`). Hovering previews the exact monthly budget impact before you click, and its nameplate highlights once calls finish.
- **Executive Orders Folder (`O`):** A physical manila dossier on the desk holding **Public Rally** (`-$15k` Treasury, `+6%` Approval), **Backroom Deal** (`+$12k` Personal, `-3%` Approval, `+10` hidden Heat) on a shared 3-month cooldown (buttons explicitly display `Cooldown (X mo)` or `Needs > $15k Treasury` when unavailable), plus **Emergency Bond** (`Treasury < $20,000`) and **Midnight Charter** (`Personal >= $120,000`) once unlocked. Once you stash `$120k`, clicking **Personal (Flee!)** in the HUD also jumps straight to your escape options.
- **Urgent Calls, Follow-Up Tags & Hot Off the Press Toasts:** Timed 15-second Urgent calls trigger an immediate watch-tick alert cue (and ring the phone when waiting as Call 2), story-chain callbacks display a crimson **FOLLOW-UP** badge in the call header, brief newsprint toasts flash every headline or unlock alert across the upper desk, and ending epilogues adapt to major term events (such as mob ties, shredded files, water cover-ups, or bailout bonds).
- **Borderless Fullscreen & 2x Crisp Text:** Press `F11` or click `Full` in the top HUD to switch cleanly into native borderless fullscreen with 2x supersampled fonts that stay sharp on 1080p and 1440p monitors.
- **Blind Mode (`H`):** Hides inline stat previews during phone calls if you want to decide purely from the dialogue.
- **3 Save Slots, Past Terms Career Ledger & 8-Ending Trophy Gallery:** Auto-saves after every decision, order, and month across `Slot 1-3`. Inside **Archives**, view your career summary strip and verdict-stamped **Past Terms**, or switch to **Trophies (X/8)** to open unlocked front pages and click locked trophies for classified hint dossiers.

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
| **Anywhere** | `F11`, `Alt+Enter`, or HUD `Full` | Toggle borderless fullscreen (16:9 letterboxed, 2x crisp text) |
| **Gameplay** | `M` or click `Mute` in HUD | Mute / unmute music and sound effects |
| **Office Desk** | `P` / `C` or click Phone | Answer the next call |
| **Office Desk** | `Left` / `Right` (`[` / `]`) or click Tax Regulator | Slide the 5-notch brass tax lever |
| **Office Desk** | `O` or click Orders Folder | Open the **Executive Orders** dossier |
| **Office Desk** | `N` or click Newspaper | Read *The Metropolitan Chronicle* |
| **Office Desk** | `Space` / `Enter` | End Month and settle taxes/upkeep |
| **Office Desk** | `?` or `F1` | Open the **Mayor's Briefing** guide |
| **Phone Call** | `Space` or click memo | Finish typewriter reveal immediately |
| **Phone Call** | `1`-`4` or click card | Stamp and sign that choice |
| **Phone Call** | `H` | Toggle Blind Mode |
| **Overlays** | `Left` / `Right`, `Esc` | Flip pages / close |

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
