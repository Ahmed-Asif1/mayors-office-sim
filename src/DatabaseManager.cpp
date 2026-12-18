// SQLite database layer for Mayor's Office.
// Handles reading events/choices/rumors from seed.sql and saving/loading slots,
// newspaper articles, monthly history charts, and completed runs in mayors_office.db.
#include "DatabaseManager.hpp"
#include "Endings.hpp"
#include "sqlite3.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

// Holds one compiled SQLite query ("prepared statement") and frees it automatically
// when this object goes out of scope (at the end of a function or early return).
// Without this destructor calling sqlite3_finalize(), an early return would leak memory.
struct SqlQuery {
    sqlite3_stmt* handle = nullptr;
    ~SqlQuery() {
        if (handle) {
            sqlite3_finalize(handle);
        }
    }
};

// Gets a text column. SQLite gives a null pointer for SQL NULL, so return "" in that case.
static string columnText(sqlite3_stmt* handle, int col) {
    const unsigned char* text = sqlite3_column_text(handle, col);
    return text ? reinterpret_cast<const char*>(text) : string();
}

// Gets a text column where SQL NULL or "" means "no value" (std::nullopt).
static optional<string> columnOptionalText(sqlite3_stmt* handle, int col) {
    if (sqlite3_column_type(handle, col) == SQLITE_NULL) {
        return nullopt;
    }
    string val = columnText(handle, col);
    if (val.empty()) {
        return nullopt;
    }
    return val;
}

// Reads one row from an events SELECT query (columns 0..8) into an EventData struct.
static EventData readEventRow(sqlite3_stmt* handle) {
    EventData ev;
    ev.eventId       = sqlite3_column_int(handle, 0);
    ev.month         = sqlite3_column_int(handle, 1);
    ev.sequenceOrder = sqlite3_column_int(handle, 2);
    ev.speakerName   = columnText(handle, 3);
    ev.portraitKey   = columnText(handle, 4);
    ev.dialogueText  = columnText(handle, 5);
    ev.requiredFlag  = columnOptionalText(handle, 6);
    ev.forbiddenFlag = columnOptionalText(handle, 7);
    ev.isUrgent      = (sqlite3_column_int(handle, 8) != 0);
    return ev;
}

// Opens the SQLite database file and turns on foreign keys for this connection.
DatabaseManager::DatabaseManager(const string& dbPath)
    : dbPath_(dbPath) {
    if (sqlite3_open(dbPath_.c_str(), &db_) != SQLITE_OK) {
        lastError_ = db_ ? sqlite3_errmsg(db_) : "Unable to allocate SQLite handle";
        cerr << "[DatabaseManager] Failed to open DB '" << dbPath_ << "': " << lastError_ << "\n";
        if (db_) {
            sqlite3_close(db_);
            db_ = nullptr;
        }
        return;
    }

    // SQLite turns foreign keys off by default on each connection, so turn them on here.
    executeSql("PRAGMA foreign_keys = ON;");
}

// Closes the SQLite connection automatically when DatabaseManager is destroyed.
DatabaseManager::~DatabaseManager() {
    if (db_) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

// Compiles a SQL query with '?' placeholders into a handle we can safely bind values to.
bool DatabaseManager::prepare(const char* sql, sqlite3_stmt*& queryHandle) {
    if (!db_) {
        lastError_ = "Database is not open";
        return false;
    }
    if (sqlite3_prepare_v2(db_, sql, -1, &queryHandle, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        cerr << "[DatabaseManager] SQL prepare failed: " << lastError_ << "\n";
        return false;
    }
    return true;
}

// Runs a DELETE query that takes a single integer ID (used by deleteSaveSlot and deletePastRun).
bool DatabaseManager::runDeleteById(const char* sql, int id) {
    SqlQuery query;
    if (!prepare(sql, query.handle)) {
        return false;
    }
    sqlite3_bind_int(query.handle, 1, id);
    return sqlite3_step(query.handle) == SQLITE_DONE;
}

// Runs a raw SQL command that does not return rows (like PRAGMA, ALTER TABLE, or schema.sql).
bool DatabaseManager::executeSql(const string& sql) {
    if (!db_) {
        lastError_ = "Database is not open";
        return false;
    }
    char* errMsg = nullptr;
    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
        lastError_ = errMsg ? errMsg : "Unknown SQLite error";
        cerr << "[DatabaseManager] SQL error: " << lastError_ << "\n";
        if (errMsg) {
            sqlite3_free(errMsg);
        }
        return false;
    }
    return true;
}

// Reads an entire .sql file from disk and runs it against the database.
bool DatabaseManager::executeSqlFile(const string& filePath) {
    ifstream file(filePath, ios::in | ios::binary);
    if (!file.is_open()) {
        lastError_ = "Could not open SQL file: " + filePath;
        cerr << "[DatabaseManager] " << lastError_ << "\n";
        return false;
    }
    ostringstream contents;
    contents << file.rdbuf();
    return executeSql(contents.str());
}

// Counts how many rows are in a table (used to check if events needs seeding).
int DatabaseManager::getTableRowCount(const string& tableName) {
    const string sql = "SELECT COUNT(*) FROM " + tableName + ";";
    SqlQuery query;
    if (!prepare(sql.c_str(), query.handle)) {
        return -1;
    }
    return (sqlite3_step(query.handle) == SQLITE_ROW) ? sqlite3_column_int(query.handle, 0) : 0;
}

// Creates tables from schema.sql, upgrades older saves if needed, and loads seed.sql on first run.
bool DatabaseManager::initialize(const string& schemaSqlPath, const string& seedSqlPath) {
    if (!db_) {
        return false;
    }
    if (!executeSqlFile(schemaSqlPath)) {
        cerr << "[DatabaseManager] Missing or unreadable schema file: " << schemaSqlPath << "\n";
        return false;
    }

    executeSql("PRAGMA foreign_keys = ON;");

    // Add newer columns if opening a database file from an older build.
    bool hasTaxRate = false;
    bool hasBondIssued = false;
    bool hasDeskCooldown = false;
    {
        SqlQuery query;
        if (prepare("PRAGMA table_info(save_slots);", query.handle)) {
            while (sqlite3_step(query.handle) == SQLITE_ROW) {
                const string colName = columnText(query.handle, 1);
                if (colName == "tax_rate") hasTaxRate = true;
                if (colName == "bond_issued") hasBondIssued = true;
                if (colName == "desk_action_cooldown") hasDeskCooldown = true;
            }
        }
    }
    if (!hasTaxRate) {
        executeSql("ALTER TABLE save_slots ADD COLUMN tax_rate INTEGER NOT NULL DEFAULT 2;");
    }
    if (!hasBondIssued) {
        executeSql("ALTER TABLE save_slots ADD COLUMN bond_issued INTEGER NOT NULL DEFAULT 0;");
    }
    if (!hasDeskCooldown) {
        executeSql("ALTER TABLE save_slots ADD COLUMN desk_action_cooldown INTEGER NOT NULL DEFAULT 0;");
    }

    bool hasIsUrgent = false;
    {
        SqlQuery query;
        if (prepare("PRAGMA table_info(events);", query.handle)) {
            while (sqlite3_step(query.handle) == SQLITE_ROW) {
                if (columnText(query.handle, 1) == "is_urgent") {
                    hasIsUrgent = true;
                }
            }
        }
    }
    if (!hasIsUrgent) {
        executeSql("ALTER TABLE events ADD COLUMN is_urgent INTEGER NOT NULL DEFAULT 0;");
    }

    if (getTableRowCount("events") == 0) {
        if (!executeSqlFile(seedSqlPath)) {
            cerr << "[DatabaseManager] Error executing seed file '" << seedSqlPath << "'.\n";
            executeSql("ROLLBACK;");
            return false;
        }
    }
    return true;
}

// Fetches all clickable choices belonging to one phone call event.
vector<ChoiceData> DatabaseManager::getChoicesForEvent(int eventId) {
    vector<ChoiceData> choices;
    const char* sql =
        "SELECT choice_id, event_id, choice_text, min_popularity, min_reserves,"
        " delta_popularity, delta_reserves, delta_personal, delta_heat,"
        " sets_flag, news_headline, news_body "
        "FROM choices WHERE event_id = ? ORDER BY choice_id ASC;";

    SqlQuery query;
    if (!prepare(sql, query.handle)) {
        return choices;
    }
    sqlite3_bind_int(query.handle, 1, eventId);

    while (sqlite3_step(query.handle) == SQLITE_ROW) {
        ChoiceData c;
        c.choiceId        = sqlite3_column_int(query.handle, 0);
        c.eventId         = sqlite3_column_int(query.handle, 1);
        c.choiceText      = columnText(query.handle, 2);
        c.minPopularity   = sqlite3_column_int(query.handle, 3);
        c.minReserves     = sqlite3_column_int(query.handle, 4);
        c.deltaPopularity = sqlite3_column_int(query.handle, 5);
        c.deltaReserves   = sqlite3_column_int(query.handle, 6);
        c.deltaPersonal   = sqlite3_column_int(query.handle, 7);
        c.deltaHeat       = sqlite3_column_int(query.handle, 8);
        c.setsFlag        = columnOptionalText(query.handle, 9);
        c.newsHeadline    = columnText(query.handle, 10);
        c.newsBody        = columnText(query.handle, 11);
        choices.push_back(move(c));
    }
    return choices;
}

// Returns all events for a month whose story flags match the player's current flags.
vector<EventData> DatabaseManager::getEventsForMonth(int month, const unordered_set<string>& flags) {
    vector<EventData> result;
    const char* sql =
        "SELECT event_id, month, sequence_order, speaker_name, portrait_key,"
        " dialogue_text, required_flag, forbidden_flag, is_urgent "
        "FROM events WHERE month = ? ORDER BY sequence_order ASC, event_id ASC;";

    {
        SqlQuery query;
        if (!prepare(sql, query.handle)) {
            return result;
        }
        sqlite3_bind_int(query.handle, 1, month);

        while (sqlite3_step(query.handle) == SQLITE_ROW) {
            EventData ev = readEventRow(query.handle);
            // Skip events whose required earlier-month flag is missing, or whose blocking flag is set.
            if (ev.requiredFlag && !flags.contains(*ev.requiredFlag)) continue;
            if (ev.forbiddenFlag && flags.contains(*ev.forbiddenFlag)) continue;
            result.push_back(move(ev));
        }
    }

    for (EventData& ev : result) {
        ev.choices = getChoicesForEvent(ev.eventId);
    }
    return result;
}

// Looks up one phone call event and its choices by event_id.
optional<EventData> DatabaseManager::getEventById(int eventId) {
    const char* sql =
        "SELECT event_id, month, sequence_order, speaker_name, portrait_key,"
        " dialogue_text, required_flag, forbidden_flag, is_urgent "
        "FROM events WHERE event_id = ?;";

    optional<EventData> result;
    {
        SqlQuery query;
        if (!prepare(sql, query.handle)) {
            return nullopt;
        }
        sqlite3_bind_int(query.handle, 1, eventId);
        if (sqlite3_step(query.handle) == SQLITE_ROW) {
            result = readEventRow(query.handle);
        }
    }

    if (result) {
        result->choices = getChoicesForEvent(result->eventId);
    }
    return result;
}

// Loads every event in the database in month order (used by SeedCheck and SimBot).
vector<EventData> DatabaseManager::getAllEvents() {
    vector<EventData> events;
    const char* sql =
        "SELECT event_id, month, sequence_order, speaker_name, portrait_key,"
        " dialogue_text, required_flag, forbidden_flag, is_urgent "
        "FROM events ORDER BY month ASC, sequence_order ASC, event_id ASC;";

    {
        SqlQuery query;
        if (!prepare(sql, query.handle)) {
            return events;
        }
        while (sqlite3_step(query.handle) == SQLITE_ROW) {
            events.push_back(readEventRow(query.handle));
        }
    }

    for (EventData& ev : events) {
        ev.choices = getChoicesForEvent(ev.eventId);
    }
    return events;
}

// Updates the save row in place if it already exists. Using INSERT OR REPLACE would
// delete the old row first, triggering ON DELETE CASCADE and wiping the newspaper log and chart.
bool DatabaseManager::saveGame(const CityState& state) {
    // R"SQL(...)SQL" is a multi-line C++ raw string so we can format SQL cleanly without quotes on every line.
    const char* sql = R"SQL(
        INSERT INTO save_slots (
            slot_id, mayor_name, current_month, events_completed, queue_ids,
            popularity, city_reserves, personal_balance, corruption_heat,
            active_flags, tax_rate, bond_issued, desk_action_cooldown, updated_at
        ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, CURRENT_TIMESTAMP)
        ON CONFLICT(slot_id) DO UPDATE SET
            mayor_name           = excluded.mayor_name,
            current_month        = excluded.current_month,
            events_completed     = excluded.events_completed,
            queue_ids            = excluded.queue_ids,
            popularity           = excluded.popularity,
            city_reserves        = excluded.city_reserves,
            personal_balance     = excluded.personal_balance,
            corruption_heat      = excluded.corruption_heat,
            active_flags         = excluded.active_flags,
            tax_rate             = excluded.tax_rate,
            bond_issued          = excluded.bond_issued,
            desk_action_cooldown = excluded.desk_action_cooldown,
            updated_at           = CURRENT_TIMESTAMP;
    )SQL";

    SqlQuery query;
    if (!prepare(sql, query.handle)) {
        return false;
    }

    const string queueCsv = state.serializeQueue();
    const string flagsCsv = state.serializeFlags();

    sqlite3_bind_int(query.handle, 1, state.slotId);
    sqlite3_bind_text(query.handle, 2, state.mayorName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(query.handle, 3, state.currentMonth);
    sqlite3_bind_int(query.handle, 4, state.eventsCompletedInMonth);
    sqlite3_bind_text(query.handle, 5, queueCsv.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(query.handle, 6, state.popularity);
    sqlite3_bind_int(query.handle, 7, state.cityReserves);
    sqlite3_bind_int(query.handle, 8, state.personalBalance);
    sqlite3_bind_int(query.handle, 9, state.corruptionHeat);
    sqlite3_bind_text(query.handle, 10, flagsCsv.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(query.handle, 11, state.taxRateIndex);
    sqlite3_bind_int(query.handle, 12, state.bondIssued ? 1 : 0);
    sqlite3_bind_int(query.handle, 13, state.deskActionCooldown);

    if (sqlite3_step(query.handle) != SQLITE_DONE) {
        lastError_ = sqlite3_errmsg(db_);
        cerr << "[DatabaseManager] saveGame failed: " << lastError_ << "\n";
        return false;
    }
    return true;
}

// Loads a saved term from save_slots (1..3) back into CityState.
bool DatabaseManager::loadGame(CityState& state, int slotId) {
    const char* sql =
        "SELECT slot_id, mayor_name, current_month, events_completed, queue_ids,"
        " popularity, city_reserves, personal_balance, corruption_heat,"
        " active_flags, tax_rate, bond_issued, desk_action_cooldown "
        "FROM save_slots WHERE slot_id = ?;";

    SqlQuery query;
    if (!prepare(sql, query.handle)) {
        return false;
    }
    sqlite3_bind_int(query.handle, 1, slotId);

    if (sqlite3_step(query.handle) != SQLITE_ROW) {
        return false;
    }

    state.slotId                 = sqlite3_column_int(query.handle, 0);
    state.mayorName              = columnText(query.handle, 1);
    state.currentMonth           = clamp(sqlite3_column_int(query.handle, 2), 1, Constants::MAX_MONTHS);
    state.eventsCompletedInMonth = max(0, sqlite3_column_int(query.handle, 3));
    state.deserializeQueue(columnText(query.handle, 4));
    state.popularity             = clamp(sqlite3_column_int(query.handle, 5), Constants::MIN_POPULARITY, Constants::MAX_POPULARITY);
    state.cityReserves           = sqlite3_column_int(query.handle, 6);
    state.personalBalance        = max(0, sqlite3_column_int(query.handle, 7));
    state.corruptionHeat         = clamp(sqlite3_column_int(query.handle, 8), Constants::MIN_HEAT, Constants::MAX_HEAT);
    state.deserializeFlags(columnText(query.handle, 9));
    state.setTaxRate(sqlite3_column_int(query.handle, 10));
    state.bondIssued             = (sqlite3_column_int(query.handle, 11) != 0);
    state.deskActionCooldown     = max(0, sqlite3_column_int(query.handle, 12));
    return true;
}

// Deletes a save slot (foreign keys automatically remove its decision_log and run_history rows).
bool DatabaseManager::deleteSaveSlot(int slotId) {
    return runDeleteById("DELETE FROM save_slots WHERE slot_id = ?;", slotId);
}

// Saves a player's choice into decision_log so it shows up in the Newspaper.
bool DatabaseManager::logDecision(int slotId, int month, int eventId, const ChoiceData& choice) {
    const char* sql =
        "INSERT INTO decision_log ("
        " slot_id, month, event_id, headline, article_body,"
        " delta_popularity, delta_reserves, delta_personal"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    SqlQuery query;
    if (!prepare(sql, query.handle)) {
        return false;
    }

    sqlite3_bind_int(query.handle, 1, slotId);
    sqlite3_bind_int(query.handle, 2, month);
    sqlite3_bind_int(query.handle, 3, eventId);
    sqlite3_bind_text(query.handle, 4, choice.newsHeadline.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(query.handle, 5, choice.newsBody.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(query.handle, 6, choice.deltaPopularity);
    sqlite3_bind_int(query.handle, 7, choice.deltaReserves);
    sqlite3_bind_int(query.handle, 8, choice.deltaPersonal);

    if (sqlite3_step(query.handle) != SQLITE_DONE) {
        lastError_ = sqlite3_errmsg(db_);
        cerr << "[DatabaseManager] logDecision failed: " << lastError_ << "\n";
        return false;
    }
    return true;
}

// Uses a negative event_id (-minHeat) so the newspaper renderer knows to style this as a rumor box.
bool DatabaseManager::logRumorToNews(int slotId, int month, const RumorData& rumor) {
    ChoiceData entry;
    entry.eventId      = -rumor.minHeat;
    entry.newsHeadline = "[INVESTIGATIVE DESK] " + rumor.headline;
    entry.newsBody     = rumor.body;
    return logDecision(slotId, month, entry.eventId, entry);
}

// Loads all newspaper articles for a save slot, newest first.
vector<NewsEntry> DatabaseManager::getAllNews(int slotId) {
    vector<NewsEntry> entries;
    const char* sql =
        "SELECT log_id, slot_id, month, event_id, headline, article_body,"
        " delta_popularity, delta_reserves, delta_personal "
        "FROM decision_log WHERE slot_id = ? ORDER BY log_id DESC;";

    SqlQuery query;
    if (!prepare(sql, query.handle)) {
        return entries;
    }
    sqlite3_bind_int(query.handle, 1, slotId);

    while (sqlite3_step(query.handle) == SQLITE_ROW) {
        NewsEntry n;
        n.logId           = sqlite3_column_int(query.handle, 0);
        n.slotId          = sqlite3_column_int(query.handle, 1);
        n.month           = sqlite3_column_int(query.handle, 2);
        n.eventId         = sqlite3_column_int(query.handle, 3);
        n.headline        = columnText(query.handle, 4);
        n.articleBody     = columnText(query.handle, 5);
        n.deltaPopularity = sqlite3_column_int(query.handle, 6);
        n.deltaReserves   = sqlite3_column_int(query.handle, 7);
        n.deltaPersonal   = sqlite3_column_int(query.handle, 8);
        entries.push_back(move(n));
    }
    return entries;
}

// Fetches the warning story for a hidden heat threshold (20, 40, 60, or 75).
optional<RumorData> DatabaseManager::getRumorForTier(int minHeat) {
    SqlQuery query;
    if (!prepare("SELECT min_heat, headline, body FROM rumors WHERE min_heat = ?;", query.handle)) {
        return nullopt;
    }
    sqlite3_bind_int(query.handle, 1, minHeat);

    if (sqlite3_step(query.handle) == SQLITE_ROW) {
        RumorData r;
        r.minHeat  = sqlite3_column_int(query.handle, 0);
        r.headline = columnText(query.handle, 1);
        r.body     = columnText(query.handle, 2);
        return r;
    }
    return nullopt;
}

// Saves a finished term into past_runs so it stays in the Past Terms Archive.
bool DatabaseManager::recordPastRun(const CityState& state, EndingType ending, int monthsSurvived) {
    const EndingInfo& info = endingInfo(ending);
    const char* sql =
        "INSERT INTO past_runs ("
        " mayor_name, ending_code, ending_title, months_survived,"
        " final_popularity, final_reserves, final_personal, final_heat"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    SqlQuery query;
    if (!prepare(sql, query.handle)) {
        return false;
    }

    // SQLITE_TRANSIENT copies mayorName; SQLITE_STATIC borrows the string literals from endingInfo().
    sqlite3_bind_text(query.handle, 1, state.mayorName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(query.handle, 2, info.code, -1, SQLITE_STATIC);
    sqlite3_bind_text(query.handle, 3, info.title, -1, SQLITE_STATIC);
    sqlite3_bind_int(query.handle, 4, monthsSurvived);
    sqlite3_bind_int(query.handle, 5, state.popularity);
    sqlite3_bind_int(query.handle, 6, state.cityReserves);
    sqlite3_bind_int(query.handle, 7, state.personalBalance);
    sqlite3_bind_int(query.handle, 8, state.corruptionHeat);

    return sqlite3_step(query.handle) == SQLITE_DONE;
}

// Loads all finished terms from past_runs, newest first.
vector<RunRecord> DatabaseManager::getPastRuns() {
    vector<RunRecord> runs;
    const char* sql =
        "SELECT run_id, mayor_name, ending_code, ending_title, months_survived,"
        " final_popularity, final_reserves, final_personal, final_heat, completed_at "
        "FROM past_runs ORDER BY run_id DESC;";

    SqlQuery query;
    if (!prepare(sql, query.handle)) {
        return runs;
    }

    while (sqlite3_step(query.handle) == SQLITE_ROW) {
        RunRecord r;
        r.runId           = sqlite3_column_int(query.handle, 0);
        r.mayorName       = columnText(query.handle, 1);
        r.endingCode      = columnText(query.handle, 2);
        r.endingTitle     = columnText(query.handle, 3);
        r.monthsSurvived  = sqlite3_column_int(query.handle, 4);
        r.finalPopularity = sqlite3_column_int(query.handle, 5);
        r.finalReserves   = sqlite3_column_int(query.handle, 6);
        r.finalPersonal   = sqlite3_column_int(query.handle, 7);
        r.finalHeat       = sqlite3_column_int(query.handle, 8);
        r.completedAt     = columnText(query.handle, 9);
        runs.push_back(move(r));
    }
    return runs;
}

// Deletes one finished run from the archives.
bool DatabaseManager::deletePastRun(int runId) {
    return runDeleteById("DELETE FROM past_runs WHERE run_id = ?;", runId);
}

// Deletes all finished runs from the archives.
bool DatabaseManager::clearAllPastRuns() {
    return executeSql("DELETE FROM past_runs;");
}

// Loads a short preview of one save slot (1..3) for the Main Menu cards.
SaveSlotSummary DatabaseManager::getSaveSlotSummary(int slotId) {
    SaveSlotSummary summary;
    summary.slotId = slotId;

    SqlQuery query;
    const char* sql =
        "SELECT mayor_name, current_month, popularity, city_reserves "
        "FROM save_slots WHERE slot_id = ? LIMIT 1;";
    if (!prepare(sql, query.handle)) {
        return summary;
    }
    sqlite3_bind_int(query.handle, 1, slotId);

    if (sqlite3_step(query.handle) == SQLITE_ROW) {
        summary.occupied     = true;
        summary.mayorName    = columnText(query.handle, 0);
        summary.currentMonth = sqlite3_column_int(query.handle, 1);
        summary.popularity   = sqlite3_column_int(query.handle, 2);
        summary.cityReserves = sqlite3_column_int(query.handle, 3);
    }
    return summary;
}

// Saves one monthly chart point, updating it if that month already exists.
bool DatabaseManager::recordHistoryPoint(int slotId, int monthIndex,
                                         int popularity, int cityReserves, int personalBalance) {
    const char* sql =
        "INSERT INTO run_history (slot_id, month_index, popularity, city_reserves, personal_balance) "
        "VALUES (?, ?, ?, ?, ?) "
        "ON CONFLICT(slot_id, month_index) DO UPDATE SET "
        " popularity = excluded.popularity,"
        " city_reserves = excluded.city_reserves,"
        " personal_balance = excluded.personal_balance;";

    SqlQuery query;
    if (!prepare(sql, query.handle)) {
        return false;
    }
    sqlite3_bind_int(query.handle, 1, slotId);
    sqlite3_bind_int(query.handle, 2, monthIndex);
    sqlite3_bind_int(query.handle, 3, popularity);
    sqlite3_bind_int(query.handle, 4, cityReserves);
    sqlite3_bind_int(query.handle, 5, personalBalance);

    return sqlite3_step(query.handle) == SQLITE_DONE;
}

// Loads all monthly snapshots (M0..M12) in order so the ending chart draws left-to-right.
vector<HistoryPoint> DatabaseManager::getRunHistory(int slotId) {
    vector<HistoryPoint> pts;
    const char* sql =
        "SELECT month_index, popularity, city_reserves, personal_balance "
        "FROM run_history WHERE slot_id = ? ORDER BY month_index ASC;";

    SqlQuery query;
    if (!prepare(sql, query.handle)) {
        return pts;
    }
    sqlite3_bind_int(query.handle, 1, slotId);

    while (sqlite3_step(query.handle) == SQLITE_ROW) {
        HistoryPoint hp;
        hp.monthIndex      = sqlite3_column_int(query.handle, 0);
        hp.popularity      = sqlite3_column_int(query.handle, 1);
        hp.cityReserves    = sqlite3_column_int(query.handle, 2);
        hp.personalBalance = sqlite3_column_int(query.handle, 3);
        pts.push_back(hp);
    }
    return pts;
}
