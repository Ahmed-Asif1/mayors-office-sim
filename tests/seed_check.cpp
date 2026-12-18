// Window-free validator for assets/sql/seed.sql and DatabaseManager:
// verifies event count, monthly availability, soft-lock safety, pure-narrative choice text,
// earlier-month flag callbacks, all 4 Corruption Heat rumor tiers, and Sprint 1 logging.
// Pass --no-pause in automated scripts so it exits immediately without waiting for Enter.
#include "CityState.hpp"
#include "Constants.hpp"
#include "DatabaseManager.hpp"
#include "EventModels.hpp"
#include "sqlite3.h"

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
    error_code ec;
    if (!filesystem::exists("assets", ec) && argc > 0 && argv[0] != nullptr) {
        const filesystem::path exeDir = filesystem::absolute(filesystem::path(argv[0]), ec).parent_path();
        if (!ec && filesystem::exists(exeDir / "assets", ec)) {
            filesystem::current_path(exeDir, ec);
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
        int urgentEventCount = 0;
        bool hasCouncilSpeaker = false;
        bool hasProsecutor = false;

        for (const EventData& ev : allEvents) {
            if (ev.isUrgent) {
                ++urgentEventCount;
            }
            if (ev.portraitKey == "council_speaker") hasCouncilSpeaker = true;
            if (ev.portraitKey == "prosecutor")      hasProsecutor = true;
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

        // Rule 7: Verify Urgent crisis calls, new portraits, texture files, and Month 3 branch reachability
        if (urgentEventCount < 5) {
            cerr << "[FAIL] Expected at least 5 timed urgent events, found " << urgentEventCount << "\n";
            ++failures;
        } else {
            cout << "[PASS] Timed Urgent calls present (" << urgentEventCount << " events).\n";
        }
        if (!hasCouncilSpeaker || !hasProsecutor) {
            cerr << "[FAIL] Expected seeded events using both 'council_speaker' and 'prosecutor' portraits.\n";
            ++failures;
        } else {
            cout << "[PASS] Both 'council_speaker' and 'prosecutor' portraits are wired in seed.sql.\n";
        }

        bool allPortraitsFound = true;
        for (const EventData& ev : allEvents) {
            const string texPath = "assets/textures/" + ev.portraitKey + ".png";
            if (!filesystem::exists(texPath, ec)) {
                cerr << "[FAIL] Missing portrait PNG for event " << ev.eventId << ": " << texPath << "\n";
                allPortraitsFound = false;
                ++failures;
            }
        }
        if (allPortraitsFound) {
            cout << "[PASS] Every seeded portrait_key resolves to a PNG in assets/textures/.\n";
        }

        // Verify Month 3 top-2 queue reaches 302 (slumlord_bribe), 304 (eastside_heated), and 303 (neutral)
        auto top2Contains = [&](int month, const unordered_set<string>& fl, int targetId) {
            const auto evs = db.getEventsForMonth(month, fl);
            const size_t limit = min<size_t>(Constants::EVENTS_PER_MONTH, evs.size());
            for (size_t i = 0; i < limit; ++i) {
                if (evs[i].eventId == targetId) return true;
            }
            return false;
        };
        // Verify Month 2 reaches Don Moretti (205), Month 3 reaches 302/303/304, Month 5 reaches 504, Month 11 reaches 1103
        if (!top2Contains(2, {"bought_press"}, 205) ||
            !top2Contains(3, {"eastside_heated"}, 304) ||
            !top2Contains(3, {"slumlord_bribe"}, 302) ||
            !top2Contains(3, {}, 303) ||
            !top2Contains(5, {"union_ally"}, 504) ||
            !top2Contains(11, {"mob_warehouses"}, 1103)) {
            cerr << "[FAIL] Branching shadow detected (205, 302, 303, 304, 504, and 1103 must each be reachable in top 2).\n";
            ++failures;
        } else {
            cout << "[PASS] Key story branches (205 Mob Boss, 302-304, 504 Council, 1103 Pier Seven) all reachable.\n";
        }

        // Rule 8: Unit tests for Desk Actions (3-month cooldown), Urgent Timeout, and Crisis State
        {
            CityState testCity;
            testCity.resetNewTerm("UnitTestMayor", 2);
            if (!testCity.canPerformPublicRally() || !testCity.canPerformBackroomDeal()) {
                cerr << "[FAIL] Desk actions should start ready (cooldown 0).\n";
                ++failures;
            }
            const int startPop = testCity.popularity;
            const int startRes = testCity.cityReserves;
            if (!testCity.performPublicRally() ||
                testCity.popularity != startPop + Constants::RALLY_POPULARITY_GAIN ||
                testCity.cityReserves != startRes - Constants::RALLY_COST ||
                testCity.deskActionCooldown != Constants::DESK_ACTION_COOLDOWN_MONTHS) {
                cerr << "[FAIL] performPublicRally() stat changes or cooldown mismatch.\n";
                ++failures;
            }
            if (testCity.performPublicRally() || testCity.performBackroomDeal()) {
                cerr << "[FAIL] Desk actions must stay locked while cooldown > 0.\n";
                ++failures;
            }

            // Advance 3 months and verify cooldown ticks down to 0 and heat decays cleanly
            testCity.corruptionHeat = 10;
            testCity.advanceMonth();
            if (testCity.deskActionCooldown != 2 || testCity.corruptionHeat != 10 - Constants::MONTHLY_HEAT_DECAY) {
                cerr << "[FAIL] Cooldown should be 2 and heat should decay by MONTHLY_HEAT_DECAY after 1 month.\n";
                ++failures;
            }
            testCity.advanceMonth();
            if (testCity.deskActionCooldown != 1) { cerr << "[FAIL] Cooldown should be 1 after 2 months.\n"; ++failures; }
            testCity.advanceMonth();
            if (testCity.deskActionCooldown != 0 || !testCity.canPerformBackroomDeal()) {
                cerr << "[FAIL] Cooldown should reach 0 after 3 months.\n";
                ++failures;
            }

            // Backroom Deal stats & cooldown
            const int preDealPers = testCity.personalBalance;
            const int preDealHeat = testCity.corruptionHeat;
            const int preDealPop  = testCity.popularity;
            if (!testCity.performBackroomDeal() ||
                testCity.personalBalance != preDealPers + Constants::DEAL_PERSONAL_GAIN ||
                testCity.corruptionHeat != preDealHeat + Constants::DEAL_HEAT_GAIN ||
                testCity.popularity != preDealPop + Constants::DEAL_POPULARITY_PENALTY ||
                testCity.deskActionCooldown != Constants::DESK_ACTION_COOLDOWN_MONTHS) {
                cerr << "[FAIL] performBackroomDeal() stat changes or cooldown mismatch.\n";
                ++failures;
            }

            // Rally cannot bankrupt the city
            testCity.deskActionCooldown = 0;
            testCity.cityReserves = Constants::RALLY_COST;
            if (testCity.canPerformPublicRally() || testCity.performPublicRally()) {
                cerr << "[FAIL] performPublicRally() must be blocked when reserves <= RALLY_COST.\n";
                ++failures;
            }

            // Urgent timeout penalty and floor clamping
            testCity.popularity = 3;
            testCity.eventsCompletedInMonth = 0;
            testCity.applyCallTimeout();
            if (testCity.popularity != 0 || testCity.eventsCompletedInMonth != 1) {
                cerr << "[FAIL] applyCallTimeout() clamping or event increment failed.\n";
                ++failures;
            }

            // Crisis state boundary checks
            CityState calm;
            calm.resetNewTerm("CalmMayor", 3);
            if (calm.isCrisisState()) { cerr << "[FAIL] Fresh term should not be in crisis state.\n"; ++failures; }
            calm.corruptionHeat = Constants::HEAT_CRISIS_MUSIC_THRESHOLD - 1;
            if (calm.isCrisisState()) { cerr << "[FAIL] Heat 59 should not trigger crisis state.\n"; ++failures; }
            calm.corruptionHeat = Constants::HEAT_CRISIS_MUSIC_THRESHOLD;
            if (!calm.isCrisisState()) { cerr << "[FAIL] Heat 60 must trigger crisis state.\n"; ++failures; }
            calm.corruptionHeat = 0;
            calm.popularity = Constants::CRISIS_APPROVAL_THRESHOLD;
            if (!calm.isCrisisState()) { cerr << "[FAIL] Approval 20 must trigger crisis state.\n"; ++failures; }
            calm.popularity = 50;
            calm.cityReserves = Constants::CRISIS_TREASURY_THRESHOLD;
            if (!calm.isCrisisState()) { cerr << "[FAIL] Treasury 25000 must trigger crisis state.\n"; ++failures; }
            calm.cityReserves = 100000;
            calm.currentMonth = Constants::CRISIS_MUSIC_MONTH;
            if (!calm.isCrisisState()) { cerr << "[FAIL] Month 10 must trigger crisis state.\n"; ++failures; }

            if (failures == 0) {
                cout << "[PASS] CityState Desk Actions (3-mo cooldown), Urgent Timeout, and Crisis State verified.\n";
            }
        }

        // Sprint 1 console test: apply one choice, save (with cooldown), log headline, and read it back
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
            city.deskActionCooldown = 2;
            db.saveGame(city);
            db.logDecision(city.slotId, 1, m1Events[0].eventId, m1Events[0].choices[0]);

            // Save a second time to verify ON CONFLICT DO UPDATE keeps decision_log intact
            db.saveGame(city);
            CityState reloaded;
            if (!db.loadGame(reloaded, city.slotId) || reloaded.deskActionCooldown != 2) {
                cerr << "[FAIL] Save/load round-trip failed for desk_action_cooldown.\n";
                ++failures;
            }

            const auto logs = db.getAllNews(city.slotId);
            if (logs.empty()) {
                cerr << "[FAIL] decision_log empty after logging choice and re-saving.\n";
                ++failures;
            } else {
                cout << "[PASS] Sprint 1 & Save/Load Cooldown Test: Logged headline -> \""
                     << logs[0].headline << "\"\n";
            }
        }
    }

    remove(testDbPath.c_str());

    // Rule 9: Legacy database migration test (pre-overhaul schema without tax_rate, bond_issued,
    // desk_action_cooldown, or events.is_urgent)
    const string legacyDbPath = "seed_check_legacy_temp.db";
    remove(legacyDbPath.c_str());
    {
        sqlite3* rawDb = nullptr;
        if (sqlite3_open(legacyDbPath.c_str(), &rawDb) != SQLITE_OK || !rawDb) {
            cerr << "[FAIL] Could not create legacy DB fixture.\n";
            ++failures;
        } else {
            const char* legacySql =
                "CREATE TABLE events ("
                "  event_id INTEGER PRIMARY KEY, month INTEGER NOT NULL, sequence_order INTEGER NOT NULL DEFAULT 1,"
                "  speaker_name TEXT NOT NULL, portrait_key TEXT NOT NULL, dialogue_text TEXT NOT NULL,"
                "  required_flag TEXT DEFAULT NULL, forbidden_flag TEXT DEFAULT NULL);"
                "CREATE TABLE save_slots ("
                "  slot_id INTEGER PRIMARY KEY, mayor_name TEXT NOT NULL, current_month INTEGER NOT NULL,"
                "  events_completed INTEGER NOT NULL DEFAULT 0, queue_ids TEXT NOT NULL DEFAULT '',"
                "  popularity INTEGER NOT NULL, city_reserves INTEGER NOT NULL,"
                "  personal_balance INTEGER NOT NULL, corruption_heat INTEGER NOT NULL,"
                "  active_flags TEXT NOT NULL DEFAULT '', updated_at TEXT DEFAULT CURRENT_TIMESTAMP);"
                "INSERT INTO events VALUES (101, 1, 1, 'City Treasurer', 'treasurer', 'Legacy call.', NULL, NULL);"
                "INSERT INTO save_slots VALUES (1, 'LegacyMayor', 4, 1, '403,404', 62, 95000, 12000, 15, 'honest_roads', CURRENT_TIMESTAMP);";
            char* err = nullptr;
            if (sqlite3_exec(rawDb, legacySql, nullptr, nullptr, &err) != SQLITE_OK) {
                cerr << "[FAIL] Legacy DB fixture SQL error: " << (err ? err : "") << "\n";
                if (err) sqlite3_free(err);
                ++failures;
            }
            sqlite3_close(rawDb);
        }

        DatabaseManager migratedDb(legacyDbPath);
        CityState legacyCity;
        if (!migratedDb.initialize(Constants::SCHEMA_PATH, Constants::SEED_PATH)) {
            cerr << "[FAIL] Legacy DB migration failed: " << migratedDb.lastError() << "\n";
            ++failures;
        } else if (!migratedDb.loadGame(legacyCity, 1) ||
                   legacyCity.mayorName != "LegacyMayor" ||
                   legacyCity.currentMonth != 4 ||
                   legacyCity.deskActionCooldown != 0 ||
                   legacyCity.taxRateIndex != Constants::DEFAULT_TAX_RATE_INDEX ||
                   legacyCity.bondIssued) {
            cerr << "[FAIL] Legacy save load after ALTER TABLE migration did not match expected defaults.\n";
            ++failures;
        } else {
            legacyCity.deskActionCooldown = 3;
            const auto migratedEvents = migratedDb.getAllEvents();
            if (!migratedDb.saveGame(legacyCity) || migratedEvents.empty() || migratedEvents[0].isUrgent) {
                cerr << "[FAIL] Post-migration save or events.is_urgent read failed.\n";
                ++failures;
            } else {
                cout << "[PASS] Legacy DB ALTER TABLE migration (desk_action_cooldown & is_urgent) verified.\n";
            }
        }
    }
    remove(legacyDbPath.c_str());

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
