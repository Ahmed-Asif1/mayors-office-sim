// Window-free validator for assets/sql/seed.sql and DatabaseManager:
// verifies event count, monthly availability, soft-lock safety, pure-narrative choice text,
// earlier-month flag callbacks, all 4 Corruption Heat rumor tiers, and Sprint 1 logging.
// Pass --no-pause in automated scripts so it exits immediately without waiting for Enter.
#include "CityState.hpp"
#include "Constants.hpp"
#include "DatabaseManager.hpp"
#include "EventModels.hpp"

#include <cctype>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#ifdef _WIN32
#include <io.h>
#endif

using namespace std;

namespace {
// Waits for Enter only when run interactively by double-clicking, unless --no-pause / --batch is passed.
void pauseIfInteractive(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        if (argv[i] != nullptr) {
            const string arg = argv[i];
            if (arg == "--no-pause" || arg == "--batch") {
                return;
            }
        }
    }
#ifdef _WIN32
    if (!_isatty(_fileno(stdin))) {
        return;
    }
#endif
    cout << "\nPress ENTER to close this window..." << flush;
    string dummy;
    getline(cin, dummy);
}
} // namespace

// Validates seed.sql integrity (event count, soft-lock safety, pure narrative choice text,
// earlier-month flag callbacks, and rumor tiers) plus a basic DB logging round-trip.
int main(int argc, char* argv[]) {
    namespace fs = filesystem;
    error_code ec;
    if (!fs::exists("assets", ec) && argc > 0 && argv[0] != nullptr) {
        const fs::path exeDir = fs::absolute(fs::path(argv[0]), ec).parent_path();
        if (!ec && fs::exists(exeDir / "assets", ec)) {
            fs::current_path(exeDir, ec);
        }
    }

    const string testDbPath = "seed_check_temp.db";
    remove(testDbPath.c_str());

    cout << "=========================================================\n";
    cout << " MAYOR'S OFFICE - SEEDCHECK & SPRINT 1 CONSOLE VALIDATOR\n";
    cout << "=========================================================\n";

    int failures = 0;
    {
        DatabaseManager db(testDbPath);
        if (!db.initialize(Constants::SCHEMA_PATH, Constants::SEED_PATH)) {
            cerr << "[FAIL] Database initialization failed: " << db.lastError() << "\n";
            pauseIfInteractive(argc, argv);
            return 1;
        }

        const vector<EventData> allEvents = db.getAllEvents();
        cout << "[INFO] Loaded " << allEvents.size() << " seeded events.\n";

        // Rule 1: At least 24 events (2 calls/month across 12 months)
        if (allEvents.size() < 24) {
            cerr << "[FAIL] Expected at least 24 events, found " << allEvents.size() << "\n";
            ++failures;
        } else {
            cout << "[PASS] Event count >= 24 (" << allEvents.size() << " events).\n";
        }

        // Track the earliest month each storyline flag can be set, and count unconditional events per month.
        unordered_map<string, int> flagEarliestMonth;
        unordered_map<int, int> unconditionalEventsPerMonth;

        for (const EventData& ev : allEvents) {
            if (!ev.requiredFlag && !ev.forbiddenFlag) {
                unconditionalEventsPerMonth[ev.month]++;
            }

            if (ev.choices.empty()) {
                cerr << "[FAIL] Event " << ev.eventId << " has 0 choices.\n";
                ++failures;
            }

            bool hasFallbackChoice = false;
            for (const ChoiceData& c : ev.choices) {
                if (c.minPopularity == 0 && c.minReserves == 0 && c.deltaReserves >= 0) {
                    hasFallbackChoice = true;
                }

                // Rule 4: Choice text must stay pure narrative (UI renders numbers and tags dynamically)
                if (c.choiceText.find('$') != string::npos ||
                    c.choiceText.find('%') != string::npos ||
                    c.choiceText.find("[Requires") != string::npos) {
                    cerr << "[FAIL] Choice " << c.choiceId
                         << " contains prohibited '$', '%', or '[Requires' in choice_text: \""
                         << c.choiceText << "\"\n";
                    ++failures;
                }
                for (unsigned char ch : c.choiceText) {
                    if (isdigit(ch)) {
                        cerr << "[FAIL] Choice " << c.choiceId
                             << " contains hardcoded digit in choice_text: \""
                             << c.choiceText << "\"\n";
                        ++failures;
                        break;
                    }
                }

                if (c.setsFlag && !c.setsFlag->empty()) {
                    auto it = flagEarliestMonth.find(*c.setsFlag);
                    if (it == flagEarliestMonth.end() || ev.month < it->second) {
                        flagEarliestMonth[*c.setsFlag] = ev.month;
                    }
                }
            }

            // Rule 3: Soft-lock safety — at least one choice must always be affordable
            if (!hasFallbackChoice) {
                cerr << "[FAIL] Event " << ev.eventId
                     << " has no ungated non-negative-reserve fallback choice (soft-lock risk).\n";
                ++failures;
            }
        }

        // Rule 2: Every month 1..12 has at least one unconditional event
        for (int m = 1; m <= Constants::MAX_MONTHS; ++m) {
            if (unconditionalEventsPerMonth[m] < 1) {
                cerr << "[FAIL] Month " << m << " has no unconditional event.\n";
                ++failures;
            }
        }
        if (failures == 0) {
            cout << "[PASS] Every month 1..12 has unconditional events and soft-lock-proof choices.\n";
            cout << "[PASS] All choice_text strings are pure narrative (no $, %, numbers, or tags).\n";
        }

        // Rule 5: Every required_flag or forbidden_flag must come from a strictly earlier month
        for (const EventData& ev : allEvents) {
            if (ev.requiredFlag) {
                auto it = flagEarliestMonth.find(*ev.requiredFlag);
                if (it == flagEarliestMonth.end() || it->second >= ev.month) {
                    cerr << "[FAIL] Event " << ev.eventId << " (Month " << ev.month
                         << ") requires flag '" << *ev.requiredFlag
                         << "' which is not set in an earlier month.\n";
                    ++failures;
                }
            }
            if (ev.forbiddenFlag) {
                auto it = flagEarliestMonth.find(*ev.forbiddenFlag);
                if (it == flagEarliestMonth.end() || it->second >= ev.month) {
                    cerr << "[FAIL] Event " << ev.eventId << " (Month " << ev.month
                         << ") forbids flag '" << *ev.forbiddenFlag
                         << "' which is not set in an earlier month.\n";
                    ++failures;
                }
            }
        }
        if (failures == 0) {
            cout << "[PASS] All required_flag and forbidden_flag callbacks reference earlier months.\n";
        }

        // Rule 6: Verify all 4 rumor tiers (20, 40, 60, 75) exist
        for (int i = 0; i < Constants::NUM_RUMOR_TIERS; ++i) {
            const int tier = Constants::RUMOR_TIERS[i];
            if (!db.getRumorForTier(tier)) {
                cerr << "[FAIL] Missing rumor entry for min_heat = " << tier << "\n";
                ++failures;
            }
        }
        if (failures == 0) {
            cout << "[PASS] All 4 hidden Corruption Heat rumor tiers (20, 40, 60, 75) present.\n";
        }

        // Sprint 1 console test: apply one choice, save, log headline, and read it back
        CityState city;
        city.resetNewTerm("ValidatorMayor");
        const auto m1Events = db.getEventsForMonth(1, city.flags);
        const auto m11Events = db.getEventsForMonth(11, city.flags);
        if (m1Events.empty() || m11Events.empty()) {
            cerr << "[FAIL] Sprint 1 query test failed for Month 1 or Month 11.\n";
            ++failures;
        } else {
            city.monthQueue.push_back(m1Events[0].eventId);
            city.applyChoice(m1Events[0].choices[0]);
            db.saveGame(city);
            db.logDecision(city.slotId, 1, m1Events[0].eventId, m1Events[0].choices[0]);

            const auto logs = db.getAllNews(city.slotId);
            if (logs.empty()) {
                cerr << "[FAIL] decision_log empty after logging choice.\n";
                ++failures;
            } else {
                cout << "[PASS] Sprint 1 Console Test: Logged headline -> \""
                     << logs[0].headline << "\"\n";
            }
        }
    }

    remove(testDbPath.c_str());

    if (failures == 0) {
        cout << "=========================================================\n";
        cout << " ALL SEEDCHECK & SPRINT 1 TESTS PASSED (0 failures)\n";
        cout << "=========================================================\n";
        pauseIfInteractive(argc, argv);
        return 0;
    } else {
        cerr << "=========================================================\n";
        cerr << " SEEDCHECK FAILED WITH " << failures << " ERROR(S)\n";
        cerr << "=========================================================\n";
        pauseIfInteractive(argc, argv);
        return 1;
    }
}
