PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS events (
    event_id        INTEGER PRIMARY KEY,
    month           INTEGER NOT NULL CHECK (month BETWEEN 1 AND 12),
    sequence_order  INTEGER NOT NULL DEFAULT 1,
    speaker_name    TEXT NOT NULL,
    portrait_key    TEXT NOT NULL,
    dialogue_text   TEXT NOT NULL,
    required_flag   TEXT DEFAULT NULL,
    forbidden_flag  TEXT DEFAULT NULL,
    is_urgent       INTEGER NOT NULL DEFAULT 0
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
    tax_rate             INTEGER NOT NULL DEFAULT 2,
    bond_issued          INTEGER NOT NULL DEFAULT 0,
    desk_action_cooldown INTEGER NOT NULL DEFAULT 0,
    updated_at           TEXT DEFAULT CURRENT_TIMESTAMP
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
