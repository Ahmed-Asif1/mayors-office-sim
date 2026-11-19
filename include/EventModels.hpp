#ifndef EVENT_MODELS_HPP
#define EVENT_MODELS_HPP

#include <optional>
#include <string>
#include <vector>

// Active screen in the game's state machine
enum class ScreenState {
    MAIN_MENU,
    OFFICE_HUB,
    EVENT_DIALOGUE,
    NEWSPAPER_VIEW,
    ENDING_SCREEN,
    ARCHIVES_VIEW
};

// All eight possible endings (plus NONE while a term is in progress).
// Priority order:
//   1. Immediate (after every choice and monthly settlement):
//      BANKRUPTCY (reserves <= 0) -> VOTED_OUT_EARLY (popularity <= 0) -> HOUSE_RAID (heat >= 85)
//   2. Voluntary flight (unlocked at personalBalance >= $120,000):
//      AIRPORT_ESCAPE (heat < 75) -> CAUGHT_FLEEING (heat >= 75)
//   3. End-of-term election (after Month 12):
//      HONEST_REELECTION (pop >= 55 && heat < 40)
//      CORRUPT_REELECTION (pop >= 55 && heat >= 40)
//      VOTED_OUT_ELECTION (pop < 55)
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

// One player decision option inside an EventData dialogue
struct ChoiceData {
    int choiceId = 0;
    int eventId = 0;
    std::string choiceText;       // Pure narrative wording (no numbers, $, %, or [Requires tags)
    int minPopularity = 0;
    int minReserves = 0;
    int deltaPopularity = 0;
    int deltaReserves = 0;
    int deltaPersonal = 0;
    int deltaHeat = 0;            // Hidden from HUD and choice cards
    std::optional<std::string> setsFlag;
    std::string newsHeadline;
    std::string newsBody;
};

// A telephone appointment occurring during a month
struct EventData {
    int eventId = 0;
    int month = 1;
    int sequenceOrder = 1;
    std::string speakerName;
    std::string portraitKey;
    std::string dialogueText;
    std::optional<std::string> requiredFlag;
    std::optional<std::string> forbiddenFlag;
    std::vector<ChoiceData> choices;
};

// A logged newspaper article from decision_log (or a heat rumor entry)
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

// Hidden heat warning story stored in the rumors table (tiers 20, 40, 60, 75)
struct RumorData {
    int minHeat = 0;
    std::string headline;
    std::string body;
};

// Completed term record stored in past_runs for the Archives screen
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

// Lightweight summary of one save slot (1..3) for the Main Menu selector
struct SaveSlotSummary {
    int slotId = 1;
    bool occupied = false;
    std::string mayorName;
    int currentMonth = 1;
    int popularity = 50;
    int cityReserves = 150000;
};

// One monthly snapshot recorded in run_history for the Ending Screen chart
struct HistoryPoint {
    int monthIndex = 0; // 0 = Inauguration baseline, 1..12 = End of Month 1..12
    int popularity = 50;
    int cityReserves = 150000;
    int personalBalance = 5000;
};

// Breakdown returned by CityState::advanceMonth() for the End-of-Month Ledger popup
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
