#ifndef CITY_STATE_HPP
#define CITY_STATE_HPP

#include "EventModels.hpp"
#include <string>
#include <unordered_set>
#include <vector>

// Holds all mutable game state and enforces every game rule.
// Intentionally free of SFML headers so SeedCheck and SimBot run without a window.
class CityState {
public:
    CityState();

    // Resets all stats, flags, and queues for a fresh 12-month term in the given save slot
    void resetNewTerm(const std::string& name = std::string(), int slot = 1);

    // Checks approval, reserve minimums, and prevents spending the city's last dollar
    bool meetsRequirements(const ChoiceData& c) const;

    // Applies choice deltas, clamps approval & heat to [0, 100], sets optional flag, and counts the call
    void applyChoice(const ChoiceData& c);

    // Settles monthly tax, upkeep, bond debt, and approval shift, then advances to the next month
    MonthlyStatement advanceMonth();

    // Municipal Tax Policy Slider (0 = Very Low .. 4 = Austerity)
    void setTaxRate(int index);
    int getMonthlyTaxIncome() const;
    int getMonthlyUpkeep() const;
    int getMonthlyNetBudget() const;
    int getMonthlyTaxPopularityDelta() const;

    // One-time Emergency Municipal Bond when Treasury < $20,000
    bool canIssueEmergencyBond() const;
    bool issueEmergencyBond();

    // Ending evaluators (split for clarity and automated testing)
    EndingType evaluateImmediateEnding() const;   // BANKRUPTCY -> VOTED_OUT_EARLY -> HOUSE_RAID
    EndingType evaluateFlightEnding() const;      // AIRPORT_ESCAPE (<75 heat) or CAUGHT_FLEEING (>=75)
    EndingType evaluateElectionEnding() const;    // HONEST_REELECTION, CORRUPT_REELECTION, VOTED_OUT_ELECTION
    bool canFlee() const;                         // personalBalance >= $120,000

    // Storyline flags & sorted CSV serialization
    bool hasFlag(const std::string& flag) const;
    void addFlag(const std::string& flag);
    std::string serializeFlags() const;
    void deserializeFlags(const std::string& csv);

    // Locked month event queue CSV serialization (e.g., "101,102")
    std::string serializeQueue() const;
    void deserializeQueue(const std::string& csv);

    // Public state fields (also act as the save_slots payload)
    int slotId = 1;
    std::string mayorName = "Mayor";
    int currentMonth = 1;
    int eventsCompletedInMonth = 0;
    std::vector<int> monthQueue;                  // event_ids for this month, built once & saved
    int popularity = 50;
    int cityReserves = 150000;
    int personalBalance = 5000;
    int corruptionHeat = 0;                       // Hidden from HUD!
    int taxRateIndex = 2;                         // 0..4 (default Standard = 2)
    bool bondIssued = false;                      // True if Emergency Municipal Bond was issued
    std::unordered_set<std::string> flags;
};

#endif // CITY_STATE_HPP
