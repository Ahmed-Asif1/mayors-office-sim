#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

// All game balance numbers, thresholds, window size, and file paths in one place.
// Grouped in a namespace so references read clearly (e.g. Constants::MAX_MONTHS)
// and don't clash with local variable names.
namespace Constants {

    // Window settings
    constexpr unsigned int WINDOW_WIDTH  = 1280;
    constexpr unsigned int WINDOW_HEIGHT = 720;
    constexpr unsigned int FRAME_RATE    = 60;
    constexpr const char*  WINDOW_TITLE  = "Mayor's Office: Choice-Based City Simulator";

    // Term length and monthly call limit
    constexpr int MAX_MONTHS            = 12;
    constexpr int EVENTS_PER_MONTH      = 2;
    constexpr int DEFAULT_SLOT_ID       = 1;

    // Starting values
    constexpr int START_POPULARITY      = 50;
    constexpr int START_RESERVES        = 150000;
    constexpr int START_PERSONAL        = 5000;
    constexpr int START_HEAT            = 0;

    // Min/max limits for approval and heat
    constexpr int MIN_POPULARITY        = 0;
    constexpr int MAX_POPULARITY        = 100;
    constexpr int MIN_HEAT              = 0;
    constexpr int MAX_HEAT              = 100;

    // Monthly upkeep, heat decay, and tax rate levels (0 = Very Low .. 4 = Austerity)
    constexpr int MONTHLY_UPKEEP            = 8000;
    constexpr int MONTHLY_HEAT_DECAY        = 2; // Public scrutiny cools slightly each month
    constexpr int NUM_TAX_RATES             = 5;
    constexpr int DEFAULT_TAX_RATE_INDEX    = 2;
    constexpr const char* TAX_RATE_NAMES[]  = { "Very Low", "Low", "Standard", "High", "Austerity" };
    constexpr int TAX_MULTIPLIERS[]         = { 60, 80, 100, 140, 180 }; // dollars per 1% approval
    constexpr int TAX_POPULARITY_DELTAS[]   = { 4, 2, 0, -3, -6 };       // approval change each month

    // One-time emergency bond settings
    constexpr int BOND_TRIGGER_THRESHOLD  = 20000;
    constexpr int BOND_CASH_INJECTION     = 45000;
    constexpr int BOND_POPULARITY_PENALTY = -8;
    constexpr int BOND_EXTRA_UPKEEP       = 3000;
    constexpr int BOND_LOG_EVENT_ID       = 0;

    // Rare strategic desk actions (3-month cooldown)
    constexpr int DESK_ACTION_COOLDOWN_MONTHS = 3;
    constexpr int RALLY_COST                  = 15000;
    constexpr int RALLY_POPULARITY_GAIN       = 6;
    constexpr int DEAL_PERSONAL_GAIN          = 12000;
    constexpr int DEAL_HEAT_GAIN              = 10;
    constexpr int DEAL_POPULARITY_PENALTY     = -3;
    constexpr int DESK_ACTION_LOG_EVENT_ID    = 0;

    // Timed urgent crisis calls
    constexpr float URGENT_CALL_SECONDS               = 15.0f;
    constexpr int   URGENT_TIMEOUT_POPULARITY_PENALTY = -5;
    constexpr int   URGENT_TIMEOUT_HEAT_PENALTY       = 3;

    // Thresholds for endings, fleeing, crisis visuals, and crisis music
    constexpr int HEAT_HOUSE_RAID_THRESHOLD     = 85;
    constexpr int HEAT_FLIGHT_CAUGHT_THRESHOLD  = 75;
    constexpr int HEAT_CRISIS_MUSIC_THRESHOLD   = 60;
    constexpr int HEAT_CORRUPT_ELECTION_MIN     = 40;
    constexpr int POPULARITY_REELECTION_MIN     = 55;
    constexpr int FLEE_MIN_BALANCE              = 120000;
    constexpr int CRISIS_MUSIC_MONTH            = 10;
    constexpr int CRISIS_APPROVAL_THRESHOLD     = 20;
    constexpr int CRISIS_TREASURY_THRESHOLD     = 25000;

    // Dialogue pacing, audio volumes (0..100), and tactile feedback timings
    constexpr float MUSIC_VOLUME             = 38.0f; // Background music level (lower so it stays calm under dialogue)
    constexpr float SFX_VOLUME               = 62.0f; // Master sound effects level (individual loud SFX scale down in AudioManager)
    constexpr float TYPEWRITER_CHARS_PER_SEC = 45.0f; // Dialogue reveal speed: lower = slower, higher = faster
    constexpr float STAMP_ANIM_DURATION      = 0.36f;
    constexpr float POPUP_LIFETIME_SECONDS   = 1.6f;
    constexpr float DESK_TOAST_SECONDS       = 2.0f;
    constexpr float DESK_TOAST_URGENT_SECONDS = 3.0f;

    // Heat levels that trigger newspaper rumor warnings
    constexpr int RUMOR_TIERS[] = { 20, 40, 60, 75 };
    constexpr int NUM_RUMOR_TIERS = 4;

    // Clickable desk prop areas in 1280x720 virtual coordinates
    constexpr float PHONE_HOTSPOT_X     = 94.0f;
    constexpr float PHONE_HOTSPOT_Y     = 436.0f;
    constexpr float PHONE_HOTSPOT_W     = 192.0f;
    constexpr float PHONE_HOTSPOT_H     = 148.0f;

    constexpr float ORDERS_HOTSPOT_X    = 688.0f;
    constexpr float ORDERS_HOTSPOT_Y    = 460.0f;
    constexpr float ORDERS_HOTSPOT_W    = 172.0f;
    constexpr float ORDERS_HOTSPOT_H    = 124.0f;

    constexpr float NEWS_HOTSPOT_X      = 972.0f;
    constexpr float NEWS_HOTSPOT_Y      = 450.0f;
    constexpr float NEWS_HOTSPOT_W      = 206.0f;
    constexpr float NEWS_HOTSPOT_H      = 134.0f;

    // Paths relative to the executable folder (plus Windows sans-serif UI fonts)
    constexpr const char* DB_PATH                = "mayors_office.db";
    constexpr const char* SCHEMA_PATH            = "assets/sql/schema.sql";
    constexpr const char* SEED_PATH              = "assets/sql/seed.sql";
    constexpr const char* UI_FONT_PATH           = "C:/Windows/Fonts/segoeui.ttf";
    constexpr const char* UI_BOLD_FONT_PATH      = "C:/Windows/Fonts/segoeuib.ttf";
    constexpr const char* SERIF_FONT_PATH        = "assets/fonts/newspaper_serif.ttf";
    constexpr const char* SERIF_BOLD_FONT_PATH   = "assets/fonts/newspaper_bold.ttf";
    constexpr const char* SERIF_ITALIC_FONT_PATH = "assets/fonts/newspaper_italic.ttf";

} // namespace Constants

#endif // CONSTANTS_HPP
