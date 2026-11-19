#include "DatabaseManager.hpp"
#include "sqlite3.h"

#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

namespace {

    // RAII guard: automatically calls sqlite3_finalize() when it goes out of scope,
    // so prepared statements never leak even on early error returns.
    struct StmtGuard {
        sqlite3_stmt* stmt = nullptr;
        ~StmtGuard() {
            if (stmt) {
                sqlite3_finalize(stmt);
            }
        }
    };

    // Safely reads a UTF-8 text column (returns empty string if SQLite returns NULL).
    string columnText(sqlite3_stmt* stmt, int col) {
        const unsigned char* text = sqlite3_column_text(stmt, col);
        return text ? reinterpret_cast<const char*>(text) : string();
    }

    // Safely reads an optional text column (SQL NULL or empty string becomes nullopt).
    optional<string> columnOptionalText(sqlite3_stmt* stmt, int col) {
        if (sqlite3_column_type(stmt, col) == SQLITE_NULL) {
            return nullopt;
        }
        string val = columnText(stmt, col);
        if (val.empty()) {
            return nullopt;
        }
        return val;
    }

    // Reads the standard 8-column event query row into an EventData struct.
    EventData readEventRow(sqlite3_stmt* stmt) {
        EventData ev;
        ev.eventId       = sqlite3_column_int(stmt, 0);
        ev.month         = sqlite3_column_int(stmt, 1);
        ev.sequenceOrder = sqlite3_column_int(stmt, 2);
        ev.speakerName   = columnText(stmt, 3);
        ev.portraitKey   = columnText(stmt, 4);
        ev.dialogueText  = columnText(stmt, 5);
        ev.requiredFlag  = columnOptionalText(stmt, 6);
        ev.forbiddenFlag = columnOptionalText(stmt, 7);
        return ev;
    }

    // Embedded backup copy of schema.sql in case assets/sql/schema.sql is missing on disk.
    const char* kFallbackSchemaSql = R"SQL(
        PRAGMA foreign_keys = ON;

        CREATE TABLE IF NOT EXISTS events (
            event_id        INTEGER PRIMARY KEY,
            month           INTEGER NOT NULL CHECK (month BETWEEN 1 AND 12),
            sequence_order  INTEGER NOT NULL DEFAULT 1,
            speaker_name    TEXT NOT NULL,
            portrait_key    TEXT NOT NULL,
            dialogue_text   TEXT NOT NULL,
            required_flag   TEXT DEFAULT NULL,
            forbidden_flag  TEXT DEFAULT NULL
        );

        CREATE TABLE IF NOT EXISTS choices (
            choice_id        INTEGER PRIMARY KEY,
            event_id         INTEGER NOT NULL,
            choice_text      TEXT NOT NULL,
            min_popularity   INTEGER NOT NULL DEFAULT 0,
            min_reserves     INTEGER NOT NULL DEFAULT 0,
            delta_popularity INTEGER NOT NULL DEFAULT 0,
            delta_reserves   INTEGER NOT NULL DEFAULT 0,
            delta_personal   INTEGER NOT NULL DEFAULT 0,
            delta_heat       INTEGER NOT NULL DEFAULT 0,
            sets_flag        TEXT DEFAULT NULL,
            news_headline    TEXT NOT NULL,
            news_body        TEXT NOT NULL,
            FOREIGN KEY (event_id) REFERENCES events(event_id) ON DELETE CASCADE
        );

        CREATE TABLE IF NOT EXISTS save_slots (
            slot_id          INTEGER PRIMARY KEY,
            mayor_name       TEXT NOT NULL,
            current_month    INTEGER NOT NULL,
            events_completed INTEGER NOT NULL DEFAULT 0,
            queue_ids        TEXT NOT NULL DEFAULT '',
            popularity       INTEGER NOT NULL,
            city_reserves    INTEGER NOT NULL,
            personal_balance INTEGER NOT NULL,
            corruption_heat  INTEGER NOT NULL,
            active_flags     TEXT NOT NULL DEFAULT '',
            tax_rate         INTEGER NOT NULL DEFAULT 2,
            bond_issued      INTEGER NOT NULL DEFAULT 0,
            updated_at       TEXT DEFAULT CURRENT_TIMESTAMP
        );

        CREATE TABLE IF NOT EXISTS decision_log (
            log_id           INTEGER PRIMARY KEY AUTOINCREMENT,
            slot_id          INTEGER NOT NULL,
            month            INTEGER NOT NULL,
            event_id         INTEGER NOT NULL,
            headline         TEXT NOT NULL,
            article_body     TEXT NOT NULL,
            delta_popularity INTEGER NOT NULL,
            delta_reserves   INTEGER NOT NULL,
            delta_personal   INTEGER NOT NULL,
            FOREIGN KEY (slot_id) REFERENCES save_slots(slot_id) ON DELETE CASCADE
        );

        CREATE TABLE IF NOT EXISTS rumors (
            min_heat  INTEGER PRIMARY KEY,
            headline  TEXT NOT NULL,
            body      TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS past_runs (
            run_id           INTEGER PRIMARY KEY AUTOINCREMENT,
            mayor_name       TEXT NOT NULL,
            ending_code      TEXT NOT NULL,
            ending_title     TEXT NOT NULL,
            months_survived  INTEGER NOT NULL,
            final_popularity INTEGER NOT NULL,
            final_reserves   INTEGER NOT NULL,
            final_personal   INTEGER NOT NULL,
            final_heat       INTEGER NOT NULL,
            completed_at     TEXT DEFAULT CURRENT_TIMESTAMP
        );

        CREATE TABLE IF NOT EXISTS run_history (
            point_id         INTEGER PRIMARY KEY AUTOINCREMENT,
            slot_id          INTEGER NOT NULL,
            month_index      INTEGER NOT NULL,
            popularity       INTEGER NOT NULL,
            city_reserves    INTEGER NOT NULL,
            personal_balance INTEGER NOT NULL,
            UNIQUE(slot_id, month_index),
            FOREIGN KEY (slot_id) REFERENCES save_slots(slot_id) ON DELETE CASCADE
        );
    )SQL";

} // namespace

// Opens the SQLite database file and turns on foreign-key enforcement for this connection.
DatabaseManager::DatabaseManager(const string& dbPath)
    : dbPath_(dbPath) {
    const int rc = sqlite3_open(dbPath_.c_str(), &db_);
    if (rc != SQLITE_OK) {
        lastError_ = db_ ? sqlite3_errmsg(db_) : "Unable to allocate SQLite handle";
        cerr << "[DatabaseManager] Failed to open DB '" << dbPath_ << "': " << lastError_ << "\n";
        if (db_) {
            sqlite3_close(db_);
            db_ = nullptr;
        }
        return;
    }

    // Foreign keys default to OFF on every new SQLite connection, so enable them right away.
    executeSql("PRAGMA foreign_keys = ON;");
}

// Closes the database connection automatically when DatabaseManager is destroyed (RAII).
DatabaseManager::~DatabaseManager() {
    if (db_) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

bool DatabaseManager::executeSql(const string& sql) {
    if (!db_) {
        lastError_ = "Database is not open";
        return false;
    }
    char* errMsg = nullptr;
    const int rc = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        lastError_ = errMsg ? errMsg : "Unknown SQLite error";
        cerr << "[DatabaseManager] SQL error: " << lastError_ << "\n";
        if (errMsg) {
            sqlite3_free(errMsg);
        }
        return false;
    }
    return true;
}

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

int DatabaseManager::getTableRowCount(const string& tableName) {
    if (!db_) {
        return -1;
    }
    const string sql = "SELECT COUNT(*) FROM " + tableName + ";";
    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        return -1;
    }

    int count = 0;
    if (sqlite3_step(guard.stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(guard.stmt, 0);
    }
    return count;
}

// Creates tables from schema.sql (migrating older DBs if needed) and seeds events once
// when the events table is empty.
bool DatabaseManager::initialize(const string& schemaSqlPath, const string& seedSqlPath) {
    if (!db_) {
        return false;
    }

    if (!executeSqlFile(schemaSqlPath)) {
        cerr << "[DatabaseManager] Falling back to embedded schema definition.\n";
        if (!executeSql(kFallbackSchemaSql)) {
            return false;
        }
    }

    // Re-enable foreign keys in case schema.sql changed any connection pragmas.
    executeSql("PRAGMA foreign_keys = ON;");

    // Safely migrate older save databases created before tax_rate and bond_issued existed.
    bool hasTaxRate = false;
    bool hasBondIssued = false;
    {
        StmtGuard guard;
        if (sqlite3_prepare_v2(db_, "PRAGMA table_info(save_slots);", -1, &guard.stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(guard.stmt) == SQLITE_ROW) {
                const string colName = columnText(guard.stmt, 1);
                if (colName == "tax_rate") hasTaxRate = true;
                if (colName == "bond_issued") hasBondIssued = true;
            }
        }
    }
    if (!hasTaxRate) {
        executeSql("ALTER TABLE save_slots ADD COLUMN tax_rate INTEGER NOT NULL DEFAULT 2;");
    }
    if (!hasBondIssued) {
        executeSql("ALTER TABLE save_slots ADD COLUMN bond_issued INTEGER NOT NULL DEFAULT 0;");
    }

    const int eventCount = getTableRowCount("events");
    if (eventCount == 0) {
        if (!executeSqlFile(seedSqlPath)) {
            cerr << "[DatabaseManager] Error executing seed file '" << seedSqlPath << "'. Rolling back if transaction active.\n";
            executeSql("ROLLBACK;");
            return false;
        }
    }
    return true;
}

vector<ChoiceData> DatabaseManager::getChoicesForEvent(int eventId) {
    vector<ChoiceData> choices;
    if (!db_) {
        return choices;
    }

    const char* sql = R"SQL(
        SELECT choice_id, event_id, choice_text,
               min_popularity, min_reserves,
               delta_popularity, delta_reserves, delta_personal, delta_heat,
               sets_flag, news_headline, news_body
        FROM choices
        WHERE event_id = ?
        ORDER BY choice_id ASC;
    )SQL";

    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        cerr << "[DatabaseManager] Failed to prepare getChoicesForEvent: " << lastError_ << "\n";
        return choices;
    }

    sqlite3_bind_int(guard.stmt, 1, eventId);

    while (sqlite3_step(guard.stmt) == SQLITE_ROW) {
        ChoiceData c;
        c.choiceId        = sqlite3_column_int(guard.stmt, 0);
        c.eventId         = sqlite3_column_int(guard.stmt, 1);
        c.choiceText      = columnText(guard.stmt, 2);
        c.minPopularity   = sqlite3_column_int(guard.stmt, 3);
        c.minReserves     = sqlite3_column_int(guard.stmt, 4);
        c.deltaPopularity = sqlite3_column_int(guard.stmt, 5);
        c.deltaReserves   = sqlite3_column_int(guard.stmt, 6);
        c.deltaPersonal   = sqlite3_column_int(guard.stmt, 7);
        c.deltaHeat       = sqlite3_column_int(guard.stmt, 8);
        c.setsFlag        = columnOptionalText(guard.stmt, 9);
        c.newsHeadline    = columnText(guard.stmt, 10);
        c.newsBody        = columnText(guard.stmt, 11);
        choices.push_back(move(c));
    }

    return choices;
}

// Loads all events scheduled for `month` whose storyline flags match the Mayor's current flags,
// then fetches each event's choices.
vector<EventData> DatabaseManager::getEventsForMonth(int month, const unordered_set<string>& flags) {
    vector<EventData> result;
    if (!db_) {
        return result;
    }

    const char* sql = R"SQL(
        SELECT event_id, month, sequence_order, speaker_name, portrait_key,
               dialogue_text, required_flag, forbidden_flag
        FROM events
        WHERE month = ?
        ORDER BY sequence_order ASC, event_id ASC;
    )SQL";

    {
        StmtGuard guard;
        if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
            lastError_ = sqlite3_errmsg(db_);
            cerr << "[DatabaseManager] Failed to prepare getEventsForMonth: " << lastError_ << "\n";
            return result;
        }

        sqlite3_bind_int(guard.stmt, 1, month);

        while (sqlite3_step(guard.stmt) == SQLITE_ROW) {
            EventData ev = readEventRow(guard.stmt);

            // Skip if a required earlier-month flag is missing, or if a blocking flag is present.
            if (ev.requiredFlag && !flags.contains(*ev.requiredFlag)) {
                continue;
            }
            if (ev.forbiddenFlag && flags.contains(*ev.forbiddenFlag)) {
                continue;
            }

            result.push_back(move(ev));
        }
    }

    for (EventData& ev : result) {
        ev.choices = getChoicesForEvent(ev.eventId);
    }
    return result;
}

optional<EventData> DatabaseManager::getEventById(int eventId) {
    if (!db_) {
        return nullopt;
    }

    const char* sql = R"SQL(
        SELECT event_id, month, sequence_order, speaker_name, portrait_key,
               dialogue_text, required_flag, forbidden_flag
        FROM events
        WHERE event_id = ?;
    )SQL";

    optional<EventData> result;
    {
        StmtGuard guard;
        if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
            lastError_ = sqlite3_errmsg(db_);
            cerr << "[DatabaseManager] Failed to prepare getEventById: " << lastError_ << "\n";
            return nullopt;
        }

        sqlite3_bind_int(guard.stmt, 1, eventId);
        if (sqlite3_step(guard.stmt) == SQLITE_ROW) {
            result = readEventRow(guard.stmt);
        }
    }

    if (result) {
        result->choices = getChoicesForEvent(result->eventId);
    }
    return result;
}

vector<EventData> DatabaseManager::getAllEvents() {
    vector<EventData> events;
    if (!db_) {
        return events;
    }

    const char* sql = R"SQL(
        SELECT event_id, month, sequence_order, speaker_name, portrait_key,
               dialogue_text, required_flag, forbidden_flag
        FROM events
        ORDER BY month ASC, sequence_order ASC, event_id ASC;
    )SQL";

    {
        StmtGuard guard;
        if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
            lastError_ = sqlite3_errmsg(db_);
            return events;
        }

        while (sqlite3_step(guard.stmt) == SQLITE_ROW) {
            events.push_back(readEventRow(guard.stmt));
        }
    }

    for (EventData& ev : events) {
        ev.choices = getChoicesForEvent(ev.eventId);
    }
    return events;
}

// Saves the active game state into save_slots (1..3).
// IMPORTANT: Uses ON CONFLICT(slot_id) DO UPDATE instead of INSERT OR REPLACE.
// INSERT OR REPLACE deletes the old row before inserting, which triggers ON DELETE CASCADE
// and would accidentally wipe the player's decision_log (newspaper) and run_history (chart)!
bool DatabaseManager::saveGame(const CityState& state) {
    if (!db_) {
        return false;
    }

    const char* sql = R"SQL(
        INSERT INTO save_slots (
            slot_id, mayor_name, current_month, events_completed, queue_ids,
            popularity, city_reserves, personal_balance, corruption_heat,
            active_flags, tax_rate, bond_issued, updated_at
        ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, CURRENT_TIMESTAMP)
        ON CONFLICT(slot_id) DO UPDATE SET
            mayor_name       = excluded.mayor_name,
            current_month    = excluded.current_month,
            events_completed = excluded.events_completed,
            queue_ids        = excluded.queue_ids,
            popularity       = excluded.popularity,
            city_reserves    = excluded.city_reserves,
            personal_balance = excluded.personal_balance,
            corruption_heat  = excluded.corruption_heat,
            active_flags     = excluded.active_flags,
            tax_rate         = excluded.tax_rate,
            bond_issued      = excluded.bond_issued,
            updated_at       = CURRENT_TIMESTAMP;
    )SQL";

    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        cerr << "[DatabaseManager] Failed to prepare saveGame: " << lastError_ << "\n";
        return false;
    }

    const string queueCsv = state.serializeQueue();
    const string flagsCsv = state.serializeFlags();

    sqlite3_bind_int(guard.stmt, 1, state.slotId);
    sqlite3_bind_text(guard.stmt, 2, state.mayorName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(guard.stmt, 3, state.currentMonth);
    sqlite3_bind_int(guard.stmt, 4, state.eventsCompletedInMonth);
    sqlite3_bind_text(guard.stmt, 5, queueCsv.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(guard.stmt, 6, state.popularity);
    sqlite3_bind_int(guard.stmt, 7, state.cityReserves);
    sqlite3_bind_int(guard.stmt, 8, state.personalBalance);
    sqlite3_bind_int(guard.stmt, 9, state.corruptionHeat);
    sqlite3_bind_text(guard.stmt, 10, flagsCsv.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(guard.stmt, 11, state.taxRateIndex);
    sqlite3_bind_int(guard.stmt, 12, state.bondIssued ? 1 : 0);

    const int rc = sqlite3_step(guard.stmt);
    if (rc != SQLITE_DONE) {
        lastError_ = sqlite3_errmsg(db_);
        cerr << "[DatabaseManager] saveGame failed: " << lastError_ << "\n";
    }
    return rc == SQLITE_DONE;
}

bool DatabaseManager::loadGame(CityState& state, int slotId) {
    if (!db_) {
        return false;
    }

    const char* sql = R"SQL(
        SELECT slot_id, mayor_name, current_month, events_completed, queue_ids,
               popularity, city_reserves, personal_balance, corruption_heat,
               active_flags, tax_rate, bond_issued
        FROM save_slots
        WHERE slot_id = ?;
    )SQL";

    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        cerr << "[DatabaseManager] Failed to prepare loadGame: " << lastError_ << "\n";
        return false;
    }

    sqlite3_bind_int(guard.stmt, 1, slotId);

    if (sqlite3_step(guard.stmt) != SQLITE_ROW) {
        return false;
    }

    state.slotId                 = sqlite3_column_int(guard.stmt, 0);
    state.mayorName              = columnText(guard.stmt, 1);
    state.currentMonth           = sqlite3_column_int(guard.stmt, 2);
    state.eventsCompletedInMonth = sqlite3_column_int(guard.stmt, 3);
    state.deserializeQueue(columnText(guard.stmt, 4));
    state.popularity             = sqlite3_column_int(guard.stmt, 5);
    state.cityReserves           = sqlite3_column_int(guard.stmt, 6);
    state.personalBalance        = sqlite3_column_int(guard.stmt, 7);
    state.corruptionHeat         = sqlite3_column_int(guard.stmt, 8);
    state.deserializeFlags(columnText(guard.stmt, 9));
    state.setTaxRate(sqlite3_column_int(guard.stmt, 10));
    state.bondIssued             = (sqlite3_column_int(guard.stmt, 11) != 0);
    return true;
}

bool DatabaseManager::deleteSaveSlot(int slotId) {
    if (!db_) {
        return false;
    }

    const char* sql = "DELETE FROM save_slots WHERE slot_id = ?;";
    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        return false;
    }

    sqlite3_bind_int(guard.stmt, 1, slotId);
    return sqlite3_step(guard.stmt) == SQLITE_DONE;
}

bool DatabaseManager::logDecision(int slotId, int month, int eventId, const ChoiceData& choice) {
    if (!db_) {
        return false;
    }

    const char* sql = R"SQL(
        INSERT INTO decision_log (
            slot_id, month, event_id, headline, article_body,
            delta_popularity, delta_reserves, delta_personal
        ) VALUES (?, ?, ?, ?, ?, ?, ?, ?);
    )SQL";

    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        cerr << "[DatabaseManager] Failed to prepare logDecision: " << lastError_ << "\n";
        return false;
    }

    sqlite3_bind_int(guard.stmt, 1, slotId);
    sqlite3_bind_int(guard.stmt, 2, month);
    sqlite3_bind_int(guard.stmt, 3, eventId);
    sqlite3_bind_text(guard.stmt, 4, choice.newsHeadline.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(guard.stmt, 5, choice.newsBody.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(guard.stmt, 6, choice.deltaPopularity);
    sqlite3_bind_int(guard.stmt, 7, choice.deltaReserves);
    sqlite3_bind_int(guard.stmt, 8, choice.deltaPersonal);

    const int rc = sqlite3_step(guard.stmt);
    if (rc != SQLITE_DONE) {
        lastError_ = sqlite3_errmsg(db_);
        cerr << "[DatabaseManager] logDecision failed: " << lastError_ << "\n";
    }
    return rc == SQLITE_DONE;
}

// Logs a hidden-heat warning into decision_log using a negative event_id (-20, -40, -60, -75)
// so the newspaper renderer knows to style it as a crimson Investigative Desk box.
bool DatabaseManager::logRumorToNews(int slotId, int month, const RumorData& rumor) {
    ChoiceData synthetic;
    synthetic.eventId = -rumor.minHeat;
    synthetic.newsHeadline = "[INVESTIGATIVE DESK] " + rumor.headline;
    synthetic.newsBody = rumor.body;
    synthetic.deltaPopularity = 0;
    synthetic.deltaReserves = 0;
    synthetic.deltaPersonal = 0;
    return logDecision(slotId, month, synthetic.eventId, synthetic);
}

vector<NewsEntry> DatabaseManager::getAllNews(int slotId) {
    vector<NewsEntry> entries;
    if (!db_) {
        return entries;
    }

    const char* sql = R"SQL(
        SELECT log_id, slot_id, month, event_id, headline, article_body,
               delta_popularity, delta_reserves, delta_personal
        FROM decision_log
        WHERE slot_id = ?
        ORDER BY log_id DESC;
    )SQL";

    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        return entries;
    }

    sqlite3_bind_int(guard.stmt, 1, slotId);

    while (sqlite3_step(guard.stmt) == SQLITE_ROW) {
        NewsEntry n;
        n.logId           = sqlite3_column_int(guard.stmt, 0);
        n.slotId          = sqlite3_column_int(guard.stmt, 1);
        n.month           = sqlite3_column_int(guard.stmt, 2);
        n.eventId         = sqlite3_column_int(guard.stmt, 3);
        n.headline        = columnText(guard.stmt, 4);
        n.articleBody     = columnText(guard.stmt, 5);
        n.deltaPopularity = sqlite3_column_int(guard.stmt, 6);
        n.deltaReserves   = sqlite3_column_int(guard.stmt, 7);
        n.deltaPersonal   = sqlite3_column_int(guard.stmt, 8);
        entries.push_back(move(n));
    }

    return entries;
}

optional<RumorData> DatabaseManager::getRumorForTier(int minHeat) {
    if (!db_) {
        return nullopt;
    }

    const char* sql = "SELECT min_heat, headline, body FROM rumors WHERE min_heat = ?;";
    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        return nullopt;
    }

    sqlite3_bind_int(guard.stmt, 1, minHeat);

    if (sqlite3_step(guard.stmt) == SQLITE_ROW) {
        RumorData r;
        r.minHeat  = sqlite3_column_int(guard.stmt, 0);
        r.headline = columnText(guard.stmt, 1);
        r.body     = columnText(guard.stmt, 2);
        return r;
    }
    return nullopt;
}

bool DatabaseManager::recordPastRun(const CityState& state, EndingType ending, int monthsSurvived) {
    if (!db_) {
        return false;
    }

    const EndingInfo& info = endingInfo(ending);

    const char* sql = R"SQL(
        INSERT INTO past_runs (
            mayor_name, ending_code, ending_title, months_survived,
            final_popularity, final_reserves, final_personal, final_heat
        ) VALUES (?, ?, ?, ?, ?, ?, ?, ?);
    )SQL";

    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        return false;
    }

    sqlite3_bind_text(guard.stmt, 1, state.mayorName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(guard.stmt, 2, info.code, -1, SQLITE_STATIC);
    sqlite3_bind_text(guard.stmt, 3, info.title, -1, SQLITE_STATIC);
    sqlite3_bind_int(guard.stmt, 4, monthsSurvived);
    sqlite3_bind_int(guard.stmt, 5, state.popularity);
    sqlite3_bind_int(guard.stmt, 6, state.cityReserves);
    sqlite3_bind_int(guard.stmt, 7, state.personalBalance);
    sqlite3_bind_int(guard.stmt, 8, state.corruptionHeat);

    return sqlite3_step(guard.stmt) == SQLITE_DONE;
}

vector<RunRecord> DatabaseManager::getPastRuns() {
    vector<RunRecord> runs;
    if (!db_) {
        return runs;
    }

    const char* sql = R"SQL(
        SELECT run_id, mayor_name, ending_code, ending_title, months_survived,
               final_popularity, final_reserves, final_personal, final_heat, completed_at
        FROM past_runs
        ORDER BY run_id DESC;
    )SQL";

    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        return runs;
    }

    while (sqlite3_step(guard.stmt) == SQLITE_ROW) {
        RunRecord r;
        r.runId           = sqlite3_column_int(guard.stmt, 0);
        r.mayorName       = columnText(guard.stmt, 1);
        r.endingCode      = columnText(guard.stmt, 2);
        r.endingTitle     = columnText(guard.stmt, 3);
        r.monthsSurvived  = sqlite3_column_int(guard.stmt, 4);
        r.finalPopularity = sqlite3_column_int(guard.stmt, 5);
        r.finalReserves   = sqlite3_column_int(guard.stmt, 6);
        r.finalPersonal   = sqlite3_column_int(guard.stmt, 7);
        r.finalHeat       = sqlite3_column_int(guard.stmt, 8);
        r.completedAt     = columnText(guard.stmt, 9);
        runs.push_back(move(r));
    }

    return runs;
}

bool DatabaseManager::deletePastRun(int runId) {
    if (!db_) {
        return false;
    }

    const char* sql = "DELETE FROM past_runs WHERE run_id = ?;";
    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        return false;
    }

    sqlite3_bind_int(guard.stmt, 1, runId);
    return sqlite3_step(guard.stmt) == SQLITE_DONE;
}

bool DatabaseManager::clearAllPastRuns() {
    if (!db_) {
        return false;
    }
    return executeSql("DELETE FROM past_runs;");
}

SaveSlotSummary DatabaseManager::getSaveSlotSummary(int slotId) {
    SaveSlotSummary summary;
    summary.slotId = slotId;
    if (!db_) {
        return summary;
    }

    const char* sql = R"SQL(
        SELECT mayor_name, current_month, popularity, city_reserves
        FROM save_slots
        WHERE slot_id = ?
        LIMIT 1;
    )SQL";

    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        return summary;
    }

    sqlite3_bind_int(guard.stmt, 1, slotId);
    if (sqlite3_step(guard.stmt) == SQLITE_ROW) {
        summary.occupied     = true;
        summary.mayorName    = columnText(guard.stmt, 0);
        summary.currentMonth = sqlite3_column_int(guard.stmt, 1);
        summary.popularity   = sqlite3_column_int(guard.stmt, 2);
        summary.cityReserves = sqlite3_column_int(guard.stmt, 3);
    }

    return summary;
}

// Records one monthly chart point (M0..M12), updating in place if that month already exists.
bool DatabaseManager::recordHistoryPoint(int slotId, int monthIndex,
                                         int popularity, int cityReserves, int personalBalance) {
    if (!db_) {
        return false;
    }

    const char* sql = R"SQL(
        INSERT INTO run_history (slot_id, month_index, popularity, city_reserves, personal_balance)
        VALUES (?, ?, ?, ?, ?)
        ON CONFLICT(slot_id, month_index) DO UPDATE SET
            popularity       = excluded.popularity,
            city_reserves    = excluded.city_reserves,
            personal_balance = excluded.personal_balance;
    )SQL";

    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        return false;
    }

    sqlite3_bind_int(guard.stmt, 1, slotId);
    sqlite3_bind_int(guard.stmt, 2, monthIndex);
    sqlite3_bind_int(guard.stmt, 3, popularity);
    sqlite3_bind_int(guard.stmt, 4, cityReserves);
    sqlite3_bind_int(guard.stmt, 5, personalBalance);

    return sqlite3_step(guard.stmt) == SQLITE_DONE;
}

vector<HistoryPoint> DatabaseManager::getRunHistory(int slotId) {
    vector<HistoryPoint> pts;
    if (!db_) {
        return pts;
    }

    const char* sql = R"SQL(
        SELECT month_index, popularity, city_reserves, personal_balance
        FROM run_history
        WHERE slot_id = ?
        ORDER BY month_index ASC;
    )SQL";

    StmtGuard guard;
    if (sqlite3_prepare_v2(db_, sql, -1, &guard.stmt, nullptr) != SQLITE_OK) {
        lastError_ = sqlite3_errmsg(db_);
        return pts;
    }

    sqlite3_bind_int(guard.stmt, 1, slotId);

    while (sqlite3_step(guard.stmt) == SQLITE_ROW) {
        HistoryPoint hp;
        hp.monthIndex      = sqlite3_column_int(guard.stmt, 0);
        hp.popularity      = sqlite3_column_int(guard.stmt, 1);
        hp.cityReserves    = sqlite3_column_int(guard.stmt, 2);
        hp.personalBalance = sqlite3_column_int(guard.stmt, 3);
        pts.push_back(hp);
    }

    return pts;
}
