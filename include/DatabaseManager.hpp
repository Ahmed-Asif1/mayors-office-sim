#ifndef DATABASE_MANAGER_HPP
#define DATABASE_MANAGER_HPP

#include "CityState.hpp"
#include "Constants.hpp"
#include "EventModels.hpp"

#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

struct sqlite3;

// RAII wrapper around the embedded SQLite3 database connection.
// Closes automatically in ~DatabaseManager(), enables PRAGMA foreign_keys = ON,
// finalizes every prepared statement, and uses UPSERT on save_slots so ON DELETE CASCADE
// never wipes decision_log or run_history during mid-term saves.
class DatabaseManager {
public:
    explicit DatabaseManager(const std::string& dbPath = Constants::DB_PATH);
    ~DatabaseManager();

    // Non-copyable RAII resource
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    // Initializes schema.sql and seeds seed.sql if events table is empty
    bool initialize(const std::string& schemaSqlPath = Constants::SCHEMA_PATH,
                    const std::string& seedSqlPath   = Constants::SEED_PATH);

    bool isOpen() const { return db_ != nullptr; }
    const std::string& lastError() const { return lastError_; }

    // Event & Choice queries (Spec v2 Section 6)
    std::vector<EventData> getEventsForMonth(int month, const std::unordered_set<std::string>& flags);
    std::optional<EventData> getEventById(int eventId);
    std::vector<EventData> getAllEvents();

    // Save slot persistence (Supports 3 independent save slots 1..3)
    SaveSlotSummary getSaveSlotSummary(int slotId);
    bool saveGame(const CityState& state);
    bool loadGame(CityState& state, int slotId = Constants::DEFAULT_SLOT_ID);
    bool deleteSaveSlot(int slotId = Constants::DEFAULT_SLOT_ID);

    // 12-month Approval & Treasury history for Ending Screen line graph
    bool recordHistoryPoint(int slotId, int monthIndex, int popularity, int cityReserves, int personalBalance);
    std::vector<HistoryPoint> getRunHistory(int slotId);

    // Decision log & Newspaper queries
    bool logDecision(int slotId, int month, int eventId, const ChoiceData& choice);
    bool logRumorToNews(int slotId, int month, const RumorData& rumor);
    std::vector<NewsEntry> getAllNews(int slotId);

    // Hidden heat rumors (tiers 20, 40, 60, 75)
    std::optional<RumorData> getRumorForTier(int minHeat);

    // Historical completed runs (Archives view)
    bool recordPastRun(const CityState& state, EndingType ending, int monthsSurvived);
    std::vector<RunRecord> getPastRuns();
    bool deletePastRun(int runId);
    bool clearAllPastRuns();

private:
    bool executeSql(const std::string& sql);
    bool executeSqlFile(const std::string& filePath);
    int getTableRowCount(const std::string& tableName);
    std::vector<ChoiceData> getChoicesForEvent(int eventId);

    sqlite3* db_ = nullptr;
    std::string dbPath_;
    std::string lastError_;
};

#endif // DATABASE_MANAGER_HPP
