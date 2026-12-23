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
    bool meetsRequirements(const ChoiceData& c) const;
    void applyChoice(const ChoiceData& c);
    MonthlyStatement advanceMonth();

    void setTaxRate(int index);
    int getMonthlyTaxIncome() const;
    int getMonthlyUpkeep() const;
    int getMonthlyNetBudget() const;
    int previewMonthlyNetBudget(int index) const;
    int getMonthlyTaxPopularityDelta() const;

    bool canIssueEmergencyBond() const;
    bool issueEmergencyBond();

    bool canUseDeskAction() const;
    bool canPerformPublicRally() const;
    bool performPublicRally();
    bool canPerformBackroomDeal() const;
    bool performBackroomDeal();

    void applyCallTimeout();
    bool isCrisisState() const;

    EndingType evaluateImmediateEnding() const;
    EndingType evaluateFlightEnding() const;
    EndingType evaluateElectionEnding() const;
    bool canFlee() const;

    bool hasFlag(const std::string& flag) const;
    void addFlag(const std::string& flag);
    std::string serializeFlags() const;
    void deserializeFlags(const std::string& csv);

    std::string serializeQueue() const;
    void deserializeQueue(const std::string& csv);

    int slotId = 1;
    std::string mayorName = "Mayor";
    int currentMonth = 1;
    int eventsCompletedInMonth = 0;
    std::vector<int> monthQueue;     // Locked event IDs for this month so reloading cannot re-roll callers
    int popularity = 50;
    int cityReserves = 150000;
    int personalBalance = 5000;
    int corruptionHeat = 0;          // Hidden from the HUD
    int taxRateIndex = 2;
    bool bondIssued = false;
    int deskActionCooldown = 0;      // Months remaining before Public Rally / Backroom Deal unlocks again
    std::unordered_set<std::string> flags;
};

#endif // CITY_STATE_HPP
