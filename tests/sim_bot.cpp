// Window-free 10,000-playthrough balance simulator using CityState + SQLite:
// runs 9,300 random games plus 700 targeted strategy runs (honest, corrupt, flight, reckless, etc.)
// to prove all 8 endings are reachable, no single ending dominates, and $120k flight is achievable.
// Pass --no-pause in automated scripts so it exits immediately without waiting for Enter.
#include "CityState.hpp"
#include "Constants.hpp"
#include "DatabaseManager.hpp"
#include "Endings.hpp"
#include "EventModels.hpp"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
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

enum class BotPolicy {
    RANDOM_PLAY,
    HONEST_REFORMER,
    CORRUPT_MACHINE,
    OFFSHORE_FLEE_LOW_HEAT,
    OFFSHORE_FLEE_HIGH_HEAT,
    RECKLESS_SPENDER,
    UNPOPULAR_AUTOCRAT,
    BRAZEN_KLEPTOCRAT
};

struct CachedCampaign {
    map<int, vector<EventData>> eventsByMonth;
    unordered_map<int, EventData> eventById;
};

// Loads all events and choices once into memory so 10,000 simulated terms run in under a second.
CachedCampaign loadCampaignIntoMemory(DatabaseManager& db) {
    CachedCampaign camp;
    for (const EventData& ev : db.getAllEvents()) {
        camp.eventsByMonth[ev.month].push_back(ev);
        camp.eventById[ev.eventId] = ev;
    }
    return camp;
}

vector<EventData> filterEventsForMonth(const CachedCampaign& camp, int month,
                                       const unordered_set<string>& flags) {
    vector<EventData> out;
    auto it = camp.eventsByMonth.find(month);
    if (it == camp.eventsByMonth.end()) {
        return out;
    }
    for (const EventData& ev : it->second) {
        if (ev.requiredFlag && !flags.contains(*ev.requiredFlag)) {
            continue;
        }
        if (ev.forbiddenFlag && flags.contains(*ev.forbiddenFlag)) {
            continue;
        }
        out.push_back(ev);
    }
    return out;
}

// Simulates one complete 12-month term using CityState rules (no SFML window).
EndingType simulateSingleRun(const CachedCampaign& camp, BotPolicy policy,
                             mt19937& rng, int& maxPersonalReached) {
    CityState city;
    city.resetNewTerm("SimBot");

    for (int month = 1; month <= Constants::MAX_MONTHS; ++month) {
        const vector<EventData> monthEvents = filterEventsForMonth(camp, city.currentMonth, city.flags);
        for (const EventData& ev : monthEvents) {
            if (static_cast<int>(city.monthQueue.size()) >= Constants::EVENTS_PER_MONTH) {
                break;
            }
            city.monthQueue.push_back(ev.eventId);
        }

        const int totalCalls = min(Constants::EVENTS_PER_MONTH, static_cast<int>(city.monthQueue.size()));
        for (int callIdx = 0; callIdx < totalCalls; ++callIdx) {
            const int evId = city.monthQueue[static_cast<size_t>(callIdx)];
            const EventData& ev = camp.eventById.at(evId);

            vector<const ChoiceData*> selectable;
            for (const ChoiceData& c : ev.choices) {
                if (city.meetsRequirements(c)) {
                    selectable.push_back(&c);
                }
            }

            if (selectable.empty()) {
                return EndingType::BANKRUPTCY;
            }

            const ChoiceData* picked = selectable[0];

            if (policy == BotPolicy::RANDOM_PLAY) {
                uniform_int_distribution<size_t> dist(0, selectable.size() - 1);
                picked = selectable[dist(rng)];
            } else if (policy == BotPolicy::HONEST_REFORMER) {
                // Maximize popularity while keeping heat low and reserves healthy
                int bestScore = -999999;
                for (const ChoiceData* c : selectable) {
                    int score = c->deltaPopularity * 1200 - c->deltaHeat * 1500 + c->deltaReserves / 50;
                    if (city.cityReserves < 50000 && c->deltaReserves < 0) {
                        score -= 40000;
                    }
                    if (score > bestScore) {
                        bestScore = score;
                        picked = c;
                    }
                }
            } else if (policy == BotPolicy::CORRUPT_MACHINE) {
                // Aim for popularity >= 55 and heat in [40, 74] at Month 12
                int bestScore = -999999;
                for (const ChoiceData* c : selectable) {
                    int projectedHeat = city.corruptionHeat + c->deltaHeat;
                    int score = c->deltaPopularity * 1000 + c->deltaReserves / 40;
                    if (projectedHeat >= 42 && projectedHeat <= 70) {
                        score += 25000;
                    } else if (projectedHeat >= 80) {
                        score -= 80000;
                    } else if (city.corruptionHeat < 45 && c->deltaHeat > 0) {
                        score += 15000;
                    }
                    if (score > bestScore) {
                        bestScore = score;
                        picked = c;
                    }
                }
            } else if (policy == BotPolicy::OFFSHORE_FLEE_LOW_HEAT) {
                // Accumulate >= $120,000 personal while keeping heat < 75
                int bestScore = -999999;
                for (const ChoiceData* c : selectable) {
                    int projectedHeat = city.corruptionHeat + c->deltaHeat;
                    int score = c->deltaPersonal * 2 - c->deltaHeat * 300;
                    if (projectedHeat >= 72) {
                        score -= 100000;
                    }
                    if (score > bestScore) {
                        bestScore = score;
                        picked = c;
                    }
                }
            } else if (policy == BotPolicy::OFFSHORE_FLEE_HIGH_HEAT) {
                // Accumulate >= $120,000 personal and reach heat in [75, 84] to get caught fleeing
                int bestScore = -999999;
                for (const ChoiceData* c : selectable) {
                    int projectedHeat = city.corruptionHeat + c->deltaHeat;
                    int score = c->deltaPersonal * 2 + c->deltaHeat * 200;
                    if (projectedHeat >= 85) {
                        score -= 200000;
                    }
                    if (score > bestScore) {
                        bestScore = score;
                        picked = c;
                    }
                }
            } else if (policy == BotPolicy::RECKLESS_SPENDER) {
                // Drain city reserves as fast as possible to trigger bankruptcy on upkeep
                int bestScore = -999999;
                for (const ChoiceData* c : selectable) {
                    int score = -c->deltaReserves - c->deltaPopularity * 500;
                    if (score > bestScore) {
                        bestScore = score;
                        picked = c;
                    }
                }
            } else if (policy == BotPolicy::UNPOPULAR_AUTOCRAT) {
                // Tank popularity to 0 while keeping heat < 85 and reserves > 0
                int bestScore = -999999;
                for (const ChoiceData* c : selectable) {
                    int projectedHeat = city.corruptionHeat + c->deltaHeat;
                    int score = -c->deltaPopularity * 2000 + c->deltaReserves / 20;
                    if (projectedHeat >= 82) {
                        score -= 150000;
                    }
                    if (score > bestScore) {
                        bestScore = score;
                        picked = c;
                    }
                }
            } else if (policy == BotPolicy::BRAZEN_KLEPTOCRAT) {
                // Maximize heat >= 85 for house raid
                int bestScore = -999999;
                for (const ChoiceData* c : selectable) {
                    int score = c->deltaHeat * 2000 + c->deltaReserves / 20;
                    if (score > bestScore) {
                        bestScore = score;
                        picked = c;
                    }
                }
            }

            city.applyChoice(*picked);
            maxPersonalReached = max(maxPersonalReached, city.personalBalance);

            const EndingType immediate = city.evaluateImmediateEnding();
            if (immediate != EndingType::NONE) {
                return immediate;
            }

            // Check voluntary flight condition
            if (city.canFlee()) {
                if (policy == BotPolicy::OFFSHORE_FLEE_LOW_HEAT && city.corruptionHeat < 75) {
                    return city.evaluateFlightEnding();
                }
                if (policy == BotPolicy::OFFSHORE_FLEE_HIGH_HEAT &&
                    city.corruptionHeat >= 75 && city.corruptionHeat < 85) {
                    return city.evaluateFlightEnding();
                }
                if (policy == BotPolicy::RANDOM_PLAY) {
                    uniform_int_distribution<int> fleeRoll(1, 100);
                    if (fleeRoll(rng) <= 35) {
                        return city.evaluateFlightEnding();
                    }
                }
            }
        }

        // Exercise rare strategic desk actions (3-month cooldown) across policies
        if (city.canUseDeskAction()) {
            bool usedAction = false;
            if (policy == BotPolicy::HONEST_REFORMER && city.popularity < 65 && city.cityReserves > 60000) {
                usedAction = city.performPublicRally();
            } else if (policy == BotPolicy::OFFSHORE_FLEE_LOW_HEAT && city.corruptionHeat <= 60) {
                usedAction = city.performBackroomDeal();
            } else if (policy == BotPolicy::BRAZEN_KLEPTOCRAT) {
                usedAction = city.performBackroomDeal();
            } else if (policy == BotPolicy::RANDOM_PLAY) {
                uniform_int_distribution<int> actionRoll(1, 100);
                const int roll = actionRoll(rng);
                if (roll <= 12 && city.canPerformPublicRally()) {
                    usedAction = city.performPublicRally();
                } else if (roll > 12 && roll <= 22) {
                    usedAction = city.performBackroomDeal();
                }
            }

            if (usedAction) {
                maxPersonalReached = max(maxPersonalReached, city.personalBalance);
                const EndingType deskImmediate = city.evaluateImmediateEnding();
                if (deskImmediate != EndingType::NONE) {
                    return deskImmediate;
                }
            }
        }

        city.advanceMonth();
        const EndingType upkeepImmediate = city.evaluateImmediateEnding();
        if (upkeepImmediate != EndingType::NONE) {
            return upkeepImmediate;
        }
    }

    return city.evaluateElectionEnding();
}

} // namespace

// Runs 10,000 simulated playthroughs (9,300 random + 700 across 7 strategies)
// to verify all 8 endings are reachable and balanced.
int main(int argc, char* argv[]) {
    namespace fs = filesystem;
    error_code ec;
    if (!fs::exists("assets", ec) && argc > 0 && argv[0] != nullptr) {
        const fs::path exeDir = fs::absolute(fs::path(argv[0]), ec).parent_path();
        if (!ec && fs::exists(exeDir / "assets", ec)) {
            fs::current_path(exeDir, ec);
        }
    }

    const string simDbPath = "sim_bot_temp.db";
    remove(simDbPath.c_str());

    cout << "=========================================================\n";
    cout << " MAYOR'S OFFICE - SIMBOT 10,000-RUN BALANCE SIMULATOR\n";
    cout << "=========================================================\n";

    CachedCampaign campaign;
    {
        DatabaseManager db(simDbPath);
        if (!db.initialize(Constants::SCHEMA_PATH, Constants::SEED_PATH)) {
            cerr << "[FAIL] Could not initialize database for SimBot: " << db.lastError() << "\n";
            pauseIfInteractive(argc, argv);
            return 1;
        }
        campaign = loadCampaignIntoMemory(db);
    }
    remove(simDbPath.c_str());

    constexpr int NUM_RUNS = 10000;
    mt19937 rng(42);
    map<EndingType, int> counts;
    int maxPersonal = 0;

    // 9,300 purely random runs + 100 runs per strategic archetype (700 total)
    for (int i = 0; i < 9300; ++i) {
        EndingType e = simulateSingleRun(campaign, BotPolicy::RANDOM_PLAY, rng, maxPersonal);
        counts[e]++;
    }
    const BotPolicy archetypes[] = {
        BotPolicy::HONEST_REFORMER,
        BotPolicy::CORRUPT_MACHINE,
        BotPolicy::OFFSHORE_FLEE_LOW_HEAT,
        BotPolicy::OFFSHORE_FLEE_HIGH_HEAT,
        BotPolicy::RECKLESS_SPENDER,
        BotPolicy::UNPOPULAR_AUTOCRAT,
        BotPolicy::BRAZEN_KLEPTOCRAT
    };
    for (BotPolicy p : archetypes) {
        for (int i = 0; i < 100; ++i) {
            EndingType e = simulateSingleRun(campaign, p, rng, maxPersonal);
            counts[e]++;
        }
    }

    const EndingType allEndings[] = {
        EndingType::BANKRUPTCY,
        EndingType::VOTED_OUT_EARLY,
        EndingType::HOUSE_RAID,
        EndingType::AIRPORT_ESCAPE,
        EndingType::CAUGHT_FLEEING,
        EndingType::HONEST_REELECTION,
        EndingType::CORRUPT_REELECTION,
        EndingType::VOTED_OUT_ELECTION
    };

    bool allReachable = true;
    bool noneAbove60 = true;

    cout << left << setw(24) << "ENDING CODE"
         << right << setw(10) << "RUNS"
         << setw(12) << "PERCENT" << "\n";
    cout << "---------------------------------------------------------\n";

    for (EndingType e : allEndings) {
        const int c = counts[e];
        const double pct = (100.0 * static_cast<double>(c)) / static_cast<double>(NUM_RUNS);
        cout << left << setw(24) << endingInfo(e).code
             << right << setw(10) << c
             << setw(10) << fixed << setprecision(2) << pct << "%\n";
        if (c == 0) {
            allReachable = false;
        }
        if (pct > 60.0) {
            noneAbove60 = false;
        }
    }

    cout << "---------------------------------------------------------\n";
    cout << "Max Personal Balance Reached: $" << maxPersonal
         << " (Flight Threshold: $" << Constants::FLEE_MIN_BALANCE << ")\n";

    if (allReachable && noneAbove60 && maxPersonal >= Constants::FLEE_MIN_BALANCE) {
        cout << "[PASS] All 8 endings reachable, no ending > 60%, flight >= $"
             << (Constants::FLEE_MIN_BALANCE / 1000) << "k reachable!\n";
        pauseIfInteractive(argc, argv);
        return 0;
    }

    cerr << "[WARN] One or more SimBot balance targets missed.\n";
    pauseIfInteractive(argc, argv);
    return 1;
}
