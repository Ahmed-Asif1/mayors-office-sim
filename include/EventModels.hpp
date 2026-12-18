// Header guard: stops this file from being copied twice if two files both #include it.
#ifndef EVENT_MODELS_HPP
#define EVENT_MODELS_HPP

// Plain data structs shared by the whole project (CityState, DatabaseManager, Game, and tests).
// Kept free of SFML headers so the console test tools (SeedCheck, SimBot) can include it.

#include <optional>
#include <string>
#include <vector>

// Removes leading/trailing spaces, tabs, and line breaks. Used for CSV saves and player names.
inline std::string trimText(const std::string& s) {
    const size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    const size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Which screen is currently open.
enum class ScreenState {
    MAIN_MENU,
    OFFICE_HUB,
    EVENT_DIALOGUE,
    NEWSPAPER_VIEW,
    ENDING_SCREEN,
    ARCHIVES_VIEW
};

// All eight endings, plus NONE while a term is still going.
// Immediate endings are checked first (bankruptcy, then recall, then raid).
// Fleeing and the end-of-term election have their own checks in CityState.
enum class EndingType {
    NONE = 0,
    BANKRUPTCY,
    VOTED_OUT_EARLY,
    HOUSE_RAID,
    AIRPORT_ESCAPE,
    CAUGHT_FLEEING,
    HONEST_REELECTION,
    CORRUPT_REELECTION,
    VOTED_OUT_ELECTION
};

// One choice inside a phone call event.
struct ChoiceData {
    int choiceId = 0;
    int eventId = 0;
    std::string choiceText;       // Plain story text; the UI adds stat numbers and lock tags
    int minPopularity = 0;
    int minReserves = 0;
    int deltaPopularity = 0;
    int deltaReserves = 0;
    int deltaPersonal = 0;
    int deltaHeat = 0;            // Hidden from the player until the ending screen
    std::optional<std::string> setsFlag;
    std::string newsHeadline;
    std::string newsBody;
};

// One phone call event during a month.
struct EventData {
    int eventId = 0;
    int month = 1;
    int sequenceOrder = 1;
    std::string speakerName;
    std::string portraitKey;
    std::string dialogueText;
    std::optional<std::string> requiredFlag;
    std::optional<std::string> forbiddenFlag;
    bool isUrgent = false;        // True for 15-second timed crisis calls
    std::vector<ChoiceData> choices;
};

// One newspaper article saved in decision_log (including rumor warnings).
struct NewsEntry {
    int logId = 0;
    int slotId = 1;
    int month = 1;
    int eventId = 0;
    std::string headline;
    std::string articleBody;
    int deltaPopularity = 0;
    int deltaReserves = 0;
    int deltaPersonal = 0;
};

// Warning article printed when hidden heat crosses a threshold.
struct RumorData {
    int minHeat = 0;
    std::string headline;
    std::string body;
};

// Finished term record shown on the Archives screen.
struct RunRecord {
    int runId = 0;
    std::string mayorName;
    std::string endingCode;
    std::string endingTitle;
    int monthsSurvived = 0;
    int finalPopularity = 0;
    int finalReserves = 0;
    int finalPersonal = 0;
    int finalHeat = 0;
    std::string completedAt;
};

// Preview data for one Main Menu save slot card.
struct SaveSlotSummary {
    int slotId = 1;
    bool occupied = false;
    std::string mayorName;
    int currentMonth = 1;
    int popularity = 50;
    int cityReserves = 150000;
};

// Monthly snapshot used to plot the ending screen chart (month 0 is the start of the term).
struct HistoryPoint {
    int monthIndex = 0;
    int popularity = 50;
    int cityReserves = 150000;
    int personalBalance = 5000;
};

// Numbers shown in the end-of-month summary popup.
struct MonthlyStatement {
    int settledMonth = 1;
    int taxRateIndex = 2;
    int taxCollected = 0;
    int baseUpkeep = 8000;
    int bondDebtService = 0;
    int netBudget = 0;
    int popularityDelta = 0;
    int newReserves = 0;
    int newPopularity = 50;
};

#endif // EVENT_MODELS_HPP
