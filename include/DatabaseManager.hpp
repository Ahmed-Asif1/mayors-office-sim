#ifndef DATABASE_MANAGER_HPP
#define DATABASE_MANAGER_HPP

#include "CityState.hpp"
#include "Constants.hpp"
#include "EventModels.hpp"

#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

// Forward declarations: tell C++ these SQLite types exist without pulling all of sqlite3.h into this header.
struct sqlite3;
struct sqlite3_stmt;

// Manages the SQLite database for events, save slots, news logs, history charts, and past runs.
// Opens the database in the constructor and closes it in the destructor.
class DatabaseManager {
public:
    explicit DatabaseManager(const std::string& dbPath = Constants::DB_PATH);
    ~DatabaseManager();

    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    // Runs schema.sql and loads seed.sql if the events table is empty.
    bool initialize(const std::string& schemaSqlPath = Constants::SCHEMA_PATH,
                    const std::string& seedSqlPath   = Constants::SEED_PATH);

    bool isOpen() const { return db_ != nullptr; }
    const std::string& lastError() const { return lastError_; }

    std::vector<EventData> getEventsForMonth(int month, const std::unordered_set<std::string>& flags);
    std::optional<EventData> getEventById(int eventId);
    std::vector<EventData> getAllEvents();

    SaveSlotSummary getSaveSlotSummary(int slotId);
    bool saveGame(const CityState& state);
    bool loadGame(CityState& state, int slotId = Constants::DEFAULT_SLOT_ID);
    bool deleteSaveSlot(int slotId = Constants::DEFAULT_SLOT_ID);

    bool recordHistoryPoint(int slotId, int monthIndex, int popularity, int cityReserves, int personalBalance);
    std::vector<HistoryPoint> getRunHistory(int slotId);

    bool logDecision(int slotId, int month, int eventId, const ChoiceData& choice);
    bool logRumorToNews(int slotId, int month, const RumorData& rumor);
    std::vector<NewsEntry> getAllNews(int slotId);

    std::optional<RumorData> getRumorForTier(int minHeat);

    bool recordPastRun(const CityState& state, EndingType ending, int monthsSurvived);
    std::vector<RunRecord> getPastRuns();
    bool deletePastRun(int runId);
    bool clearAllPastRuns();

private:
    bool executeSql(const std::string& sql);
    bool executeSqlFile(const std::string& filePath);
    bool prepare(const char* sql, sqlite3_stmt*& queryHandle);
    bool runDeleteById(const char* sql, int id);
    int getTableRowCount(const std::string& tableName);
    std::vector<ChoiceData> getChoicesForEvent(int eventId);

    sqlite3* db_ = nullptr;
    std::string dbPath_;
    std::string lastError_;
};

#endif // DATABASE_MANAGER_HPP
