// All game rules and stat formulas (taxes, upkeep, emergency bond, choice checks, and endings).
// Used by both the SFML game (Game.cpp) and the console tests (SeedCheck, SimBot).
#include "CityState.hpp"
#include "Constants.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

CityState::CityState() {
    resetNewTerm("Mayor", Constants::DEFAULT_SLOT_ID);
}

// Resets all stats, story flags, and queued calls for a brand-new 12-month term.
void CityState::resetNewTerm(const string& name, int slot) {
    slotId = (slot >= 1 && slot <= 3) ? slot : Constants::DEFAULT_SLOT_ID;
    mayorName = name.empty() ? "Mayor" : name;
    currentMonth = 1;
    eventsCompletedInMonth = 0;
    monthQueue.clear();
    popularity = Constants::START_POPULARITY;
    cityReserves = Constants::START_RESERVES;
    personalBalance = Constants::START_PERSONAL;
    corruptionHeat = Constants::START_HEAT;
    taxRateIndex = Constants::DEFAULT_TAX_RATE_INDEX;
    bondIssued = false;
    flags.clear();
}

// Returns true if the player has enough approval and treasury to pick this choice.
bool CityState::meetsRequirements(const ChoiceData& c) const {
    if (popularity < c.minPopularity) {
        return false;
    }
    if (cityReserves < c.minReserves) {
        return false;
    }
    // Block choices that would empty the treasury at once; bankruptcy only happens during monthly upkeep.
    if (cityReserves + c.deltaReserves <= 0) {
        return false;
    }
    return true;
}

// Applies a choice's stat changes, saves any story flag it sets, and marks 1 call done.
void CityState::applyChoice(const ChoiceData& c) {
    popularity = clamp(
        popularity + c.deltaPopularity,
        Constants::MIN_POPULARITY,
        Constants::MAX_POPULARITY
    );
    cityReserves += c.deltaReserves;
    personalBalance = max(0, personalBalance + c.deltaPersonal);
    corruptionHeat = clamp(
        corruptionHeat + c.deltaHeat,
        Constants::MIN_HEAT,
        Constants::MAX_HEAT
    );

    // Flags let later months unlock or block follow-up calls based on earlier choices.
    if (c.setsFlag && !c.setsFlag->empty()) {
        addFlag(*c.setsFlag);
    }

    ++eventsCompletedInMonth;
}

// Sets the tax slider level (from Very Low to Austerity), clamped to valid indices.
void CityState::setTaxRate(int index) {
    taxRateIndex = clamp(index, 0, Constants::NUM_TAX_RATES - 1);
}

// Monthly tax income = tax multiplier for the chosen rate * current approval %.
int CityState::getMonthlyTaxIncome() const {
    return Constants::TAX_MULTIPLIERS[taxRateIndex] * popularity;
}

// Monthly upkeep = base city cost + extra bond payment if the emergency bond was used.
int CityState::getMonthlyUpkeep() const {
    return Constants::MONTHLY_UPKEEP + (bondIssued ? Constants::BOND_EXTRA_UPKEEP : 0);
}

int CityState::getMonthlyNetBudget() const {
    return getMonthlyTaxIncome() - getMonthlyUpkeep();
}

int CityState::getMonthlyTaxPopularityDelta() const {
    return Constants::TAX_POPULARITY_DELTAS[taxRateIndex];
}

// True if the emergency bond hasn't been used yet and treasury is below the trigger level.
bool CityState::canIssueEmergencyBond() const {
    return !bondIssued && cityReserves < Constants::BOND_TRIGGER_THRESHOLD;
}

// One-time emergency loan when city funds run low. Adds cash now in exchange
// for an approval drop and higher monthly upkeep.
bool CityState::issueEmergencyBond() {
    if (!canIssueEmergencyBond()) {
        return false;
    }
    cityReserves += Constants::BOND_CASH_INJECTION;
    popularity = clamp(
        popularity + Constants::BOND_POPULARITY_PENALTY,
        Constants::MIN_POPULARITY,
        Constants::MAX_POPULARITY
    );
    bondIssued = true;
    addFlag("bond_issued");
    return true;
}

// Applies monthly taxes, upkeep, and approval changes, then moves to the next month.
MonthlyStatement CityState::advanceMonth() {
    MonthlyStatement statement;
    statement.settledMonth    = currentMonth;
    statement.taxRateIndex    = taxRateIndex;
    statement.taxCollected    = getMonthlyTaxIncome();
    statement.baseUpkeep      = Constants::MONTHLY_UPKEEP;
    statement.bondDebtService = bondIssued ? Constants::BOND_EXTRA_UPKEEP : 0;
    statement.netBudget       = statement.taxCollected - statement.baseUpkeep - statement.bondDebtService;
    statement.popularityDelta = getMonthlyTaxPopularityDelta();

    cityReserves += statement.netBudget;
    popularity = clamp(
        popularity + statement.popularityDelta,
        Constants::MIN_POPULARITY,
        Constants::MAX_POPULARITY
    );

    statement.newReserves   = cityReserves;
    statement.newPopularity = popularity;

    ++currentMonth;
    eventsCompletedInMonth = 0;
    monthQueue.clear();
    return statement;
}

// Checks for a game over after each choice or month end. If two happen at once,
// bankruptcy wins over recall, and recall wins over a raid.
EndingType CityState::evaluateImmediateEnding() const {
    if (cityReserves <= 0) {
        return EndingType::BANKRUPTCY;
    }
    if (popularity <= 0) {
        return EndingType::VOTED_OUT_EARLY;
    }
    if (corruptionHeat >= Constants::HEAT_HOUSE_RAID_THRESHOLD) {
        return EndingType::HOUSE_RAID;
    }
    return EndingType::NONE;
}

// High heat puts the mayor on a watchlist, so trying to flee gets them arrested at the airport.
EndingType CityState::evaluateFlightEnding() const {
    if (corruptionHeat < Constants::HEAT_FLIGHT_CAUGHT_THRESHOLD) {
        return EndingType::AIRPORT_ESCAPE;
    }
    return EndingType::CAUGHT_FLEEING;
}

// Decides the final election result after Month 12 based on approval and hidden heat.
EndingType CityState::evaluateElectionEnding() const {
    if (popularity >= Constants::POPULARITY_REELECTION_MIN) {
        if (corruptionHeat < Constants::HEAT_CORRUPT_ELECTION_MIN) {
            return EndingType::HONEST_REELECTION;
        }
        return EndingType::CORRUPT_REELECTION;
    }
    return EndingType::VOTED_OUT_ELECTION;
}

// True once the mayor has saved enough personal cash to unlock Flee Country.
bool CityState::canFlee() const {
    return personalBalance >= Constants::FLEE_MIN_BALANCE;
}

bool CityState::hasFlag(const string& flag) const {
    return !flag.empty() && flags.contains(flag);
}

void CityState::addFlag(const string& flag) {
    const string cleaned = trimText(flag);
    if (!cleaned.empty()) {
        flags.insert(cleaned);
    }
}

// Sorts flags before saving so the CSV string stays in a consistent order.
string CityState::serializeFlags() const {
    vector<string> sortedFlags(flags.begin(), flags.end());
    sort(sortedFlags.begin(), sortedFlags.end());

    ostringstream oss;
    for (size_t i = 0; i < sortedFlags.size(); ++i) {
        if (i > 0) {
            oss << ',';
        }
        oss << sortedFlags[i];
    }
    return oss.str();
}

// Reads a comma-separated list of story flags back from SQLite into the flags set.
void CityState::deserializeFlags(const string& csv) {
    flags.clear();
    istringstream iss(csv);
    string token;
    while (getline(iss, token, ',')) {
        const string cleaned = trimText(token);
        if (!cleaned.empty()) {
            flags.insert(cleaned);
        }
    }
}

// Saves this month's locked call order so reloading mid-month cannot re-roll callers.
string CityState::serializeQueue() const {
    ostringstream oss;
    for (size_t i = 0; i < monthQueue.size(); ++i) {
        if (i > 0) {
            oss << ',';
        }
        oss << monthQueue[i];
    }
    return oss.str();
}

// Reads this month's locked call IDs (e.g. "101,102") back from SQLite.
void CityState::deserializeQueue(const string& csv) {
    monthQueue.clear();
    istringstream iss(csv);
    string token;
    while (getline(iss, token, ',')) {
        const string cleaned = trimText(token);
        if (!cleaned.empty()) {
            try {
                monthQueue.push_back(stoi(cleaned));
            } catch (...) {
                // Skip bad tokens so a corrupted save string does not crash loading.
            }
        }
    }
}
