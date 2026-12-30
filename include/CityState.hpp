#ifndef CITY_STATE_HPP
#define CITY_STATE_HPP

#include "EventModels.hpp"
#include <string>
#include <unordered_set>
#include <vector>

// Stores the current term's stats, flags, and game rules.
// Kept free of SFML headers so the console test tools can compile without a window.
class CityState {
public:
    CityState();

    void resetNewTerm(const std::string& name = std::string(), int slot = 1);
    bool meetsRequirements(const ChoiceData& c) const; // Checks approval/cash gates before allowing a choice
    void applyChoice(const ChoiceData& c);             // Applies stat changes, flags, and increments call count
    MonthlyStatement advanceMonth();                   // Collects taxes, pays upkeep, cools heat, moves to next month

    // Monthly tax rate and budget math
    void setTaxRate(int index);
    int getMonthlyTaxIncome() const;
    int getMonthlyUpkeep() const;
    int getMonthlyNetBudget() const;
    int previewMonthlyNetBudget(int index) const;
    int getMonthlyTaxPopularityDelta() const;

    // One-time emergency loan (unlocks when treasury drops below $20k)
    bool canIssueEmergencyBond() const;
    bool issueEmergencyBond();

    // Rare desk actions (Public Rally / Backroom Deal, 3-month cooldown)
    bool canUseDeskAction() const;
    bool canPerformPublicRally() const;
    bool performPublicRally();
    bool canPerformBackroomDeal() const;
    bool performBackroomDeal();

    // Urgent call penalty and crisis mode check (storm office / crisis music)
    void applyCallTimeout();
    bool isCrisisState() const;

    // Ending checks (immediate loss, flee country, and Month 12 election)
    EndingType evaluateImmediateEnding() const;
    EndingType evaluateFlightEnding() const;
    EndingType evaluateElectionEnding() const;
    bool canFlee() const;

    // Story flags and locked monthly queue helpers (saved as comma-separated text in SQLite)
    bool hasFlag(const std::string& flag) const;
    void addFlag(const std::string& flag);
    std::string serializeFlags() const;
    void deserializeFlags(const std::string& csv);

    std::string serializeQueue() const;
    void deserializeQueue(const std::string& csv);

    // Current term stats and saved state
    int slotId = 1;
    std::string mayorName = "Mayor";
    int currentMonth = 1;
    int eventsCompletedInMonth = 0;
    std::vector<int> monthQueue;     // Locked event IDs for this month so reloading cannot re-roll callers
    int popularity = 50;             // Public Approval (0-100%)
    int cityReserves = 150000;       // City Treasury ($)
    int personalBalance = 5000;      // Mayor's Personal Cash ($)
    int corruptionHeat = 0;          // Hidden from the HUD (0-100%)
    int taxRateIndex = 2;            // 0 = Very Low .. 4 = Austerity
    bool bondIssued = false;         // True once the one-time emergency bond is used
    int deskActionCooldown = 0;      // Months remaining before Public Rally / Backroom Deal unlocks again
    std::unordered_set<std::string> flags;
};

#endif // CITY_STATE_HPP
