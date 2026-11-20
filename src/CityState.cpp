#include "CityState.hpp"
#include "Constants.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

namespace {
    // Removes leading and trailing spaces/tabs/newlines from a CSV token.
    string trimToken(const string& s) {
        const string whitespace = " \t\r\n";
        const size_t start = s.find_first_not_of(whitespace);
        if (start == string::npos) {
            return "";
        }
        const size_t end = s.find_last_not_of(whitespace);
        return s.substr(start, end - start + 1);
    }
}

CityState::CityState() {
    resetNewTerm("Mayor", Constants::DEFAULT_SLOT_ID);
}

// Resets all city stats, flags, and the monthly event queue for a fresh 12-month term.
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

// Checks whether the player can legally pick a choice (enough approval, enough money,
// and never spending the city down to $0 or below on a single decision).
bool CityState::meetsRequirements(const ChoiceData& c) const {
    if (popularity < c.minPopularity) {
        return false;
    }
    if (cityReserves < c.minReserves) {
        return false;
    }
    // Block choices that would empty the treasury in one go; bankruptcy only happens if upkeep pushes it under.
    if (cityReserves + c.deltaReserves <= 0) {
        return false;
    }
    return true;
}

// Applies a chosen policy's stat changes, keeps bounded stats in range, saves any story flag,
// and marks one phone call completed for this month.
void CityState::applyChoice(const ChoiceData& c) {
    // Keep Public Approval and hidden Corruption Heat strictly between 0 and 100.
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

    // Story flags let later months look up what the Mayor did earlier in the year.
    if (c.setsFlag && !c.setsFlag->empty()) {
        addFlag(*c.setsFlag);
    }

    ++eventsCompletedInMonth;
}

// Sets the active municipal tax slider notch (0 = Very Low .. 4 = Austerity).
void CityState::setTaxRate(int index) {
    taxRateIndex = clamp(index, 0, Constants::NUM_TAX_RATES - 1);
}

// Calculates monthly tax income: tax multiplier ($60..$180) multiplied by current Approval %.
int CityState::getMonthlyTaxIncome() const {
    const int idx = clamp(taxRateIndex, 0, Constants::NUM_TAX_RATES - 1);
    return Constants::TAX_MULTIPLIERS[idx] * popularity;
}

// Calculates monthly city upkeep: $8,000 base plus $3,000 debt service if the Emergency Bond was issued.
int CityState::getMonthlyUpkeep() const {
    return Constants::MONTHLY_UPKEEP + (bondIssued ? Constants::BOND_EXTRA_UPKEEP : 0);
}

int CityState::getMonthlyNetBudget() const {
    return getMonthlyTaxIncome() - getMonthlyUpkeep();
}

int CityState::getMonthlyTaxPopularityDelta() const {
    const int idx = clamp(taxRateIndex, 0, Constants::NUM_TAX_RATES - 1);
    return Constants::TAX_POPULARITY_DELTAS[idx];
}

bool CityState::canIssueEmergencyBond() const {
    return !bondIssued && cityReserves < Constants::BOND_TRIGGER_THRESHOLD;
}

// Floats a one-time $45,000 bailout bond when Treasury drops below $20,000,
// at the cost of -8% Approval and +$3,000/month in ongoing debt service.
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

// Settles tax income, monthly upkeep, bond debt, and tax approval shift,
// then moves the calendar forward and clears the finished month's call queue.
MonthlyStatement CityState::advanceMonth() {
    MonthlyStatement stmt;
    stmt.settledMonth    = currentMonth;
    stmt.taxRateIndex    = clamp(taxRateIndex, 0, Constants::NUM_TAX_RATES - 1);
    stmt.taxCollected    = getMonthlyTaxIncome();
    stmt.baseUpkeep      = Constants::MONTHLY_UPKEEP;
    stmt.bondDebtService = bondIssued ? Constants::BOND_EXTRA_UPKEEP : 0;
    stmt.netBudget       = stmt.taxCollected - stmt.baseUpkeep - stmt.bondDebtService;
    stmt.popularityDelta = getMonthlyTaxPopularityDelta();

    cityReserves += stmt.netBudget;
    popularity = clamp(
        popularity + stmt.popularityDelta,
        Constants::MIN_POPULARITY,
        Constants::MAX_POPULARITY
    );

    stmt.newReserves   = cityReserves;
    stmt.newPopularity = popularity;

    ++currentMonth;
    eventsCompletedInMonth = 0;
    monthQueue.clear();
    return stmt;
}

// Evaluates mid-term game-over endings in strict priority order:
// 1. Bankruptcy (Treasury <= $0) -> 2. Early Recall (Approval <= 0%) -> 3. Dawn Raid (Heat >= 85%).
// Checking in this order guarantees deterministic results if two thresholds fail on the same turn.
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

// Evaluates voluntary flight when Personal Retainer >= $120,000.
// Heat 75..84 is the federal watchlist zone: no house raid yet, but trying to board a plane triggers arrest.
EndingType CityState::evaluateFlightEnding() const {
    if (corruptionHeat < Constants::HEAT_FLIGHT_CAUGHT_THRESHOLD) {
        return EndingType::AIRPORT_ESCAPE;
    }
    return EndingType::CAUGHT_FLEEING;
}

// Evaluates the Month 12 Election Night vote:
// Approval >= 55% wins re-election (Honest if Heat < 40%, Corrupt if Heat >= 40%); otherwise voted out.
EndingType CityState::evaluateElectionEnding() const {
    if (popularity >= Constants::POPULARITY_REELECTION_MIN) {
        if (corruptionHeat < Constants::HEAT_CORRUPT_ELECTION_MIN) {
            return EndingType::HONEST_REELECTION;
        }
        return EndingType::CORRUPT_REELECTION;
    }
    return EndingType::VOTED_OUT_ELECTION;
}

bool CityState::canFlee() const {
    return personalBalance >= Constants::FLEE_MIN_BALANCE;
}

bool CityState::hasFlag(const string& flag) const {
    return !flag.empty() && flags.contains(flag);
}

void CityState::addFlag(const string& flag) {
    const string cleaned = trimToken(flag);
    if (!cleaned.empty()) {
        flags.insert(cleaned);
    }
}

// Saves storyline flags as a sorted comma-separated string so save files stay tidy and deterministic.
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

void CityState::deserializeFlags(const string& csv) {
    flags.clear();
    istringstream iss(csv);
    string token;
    while (getline(iss, token, ',')) {
        const string cleaned = trimToken(token);
        if (!cleaned.empty()) {
            flags.insert(cleaned);
        }
    }
}

// Saves the locked list of event IDs for the current month (e.g., "101,102")
// so reloading a save mid-month cannot re-roll which callers ring.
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

void CityState::deserializeQueue(const string& csv) {
    monthQueue.clear();
    istringstream iss(csv);
    string token;
    while (getline(iss, token, ',')) {
        const string cleaned = trimToken(token);
        if (!cleaned.empty()) {
            try {
                monthQueue.push_back(stoi(cleaned));
            } catch (...) {
                // Ignore malformed tokens gracefully so a damaged save string doesn't crash loadGame().
            }
        }
    }
}
