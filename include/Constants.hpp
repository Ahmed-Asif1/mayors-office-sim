#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include "EventModels.hpp"

namespace Constants {

    // Window dimensions & frame rate
    constexpr unsigned int WINDOW_WIDTH  = 1280;
    constexpr unsigned int WINDOW_HEIGHT = 720;
    constexpr unsigned int FRAME_RATE    = 60;
    constexpr const char*  WINDOW_TITLE  = "Mayor's Office: Choice-Based City Simulator";

    // Term & event progression
    constexpr int MAX_MONTHS            = 12;
    constexpr int EVENTS_PER_MONTH      = 2;
    constexpr int DEFAULT_SLOT_ID       = 1;

    // Starting stats
    constexpr int START_POPULARITY      = 50;
    constexpr int START_RESERVES        = 150000;
    constexpr int START_PERSONAL        = 5000;
    constexpr int START_HEAT            = 0;

    // Stat clamps
    constexpr int MIN_POPULARITY        = 0;
    constexpr int MAX_POPULARITY        = 100;
    constexpr int MIN_HEAT              = 0;
    constexpr int MAX_HEAT              = 100;

    // Monthly upkeep & 5-notch Municipal Tax Policy Slider
    constexpr int MONTHLY_UPKEEP            = 8000;
    constexpr int NUM_TAX_RATES             = 5;
    constexpr int DEFAULT_TAX_RATE_INDEX    = 2;
    constexpr const char* TAX_RATE_NAMES[]       = { "Very Low", "Low", "Standard", "High", "Austerity" };
    constexpr const char* TAX_RATE_SHORT_NAMES[] = { "V.Low", "Low", "Std", "High", "Aust." };
    constexpr int TAX_MULTIPLIERS[]              = { 60, 80, 100, 140, 180 }; // $ per Approval %
    constexpr int TAX_POPULARITY_DELTAS[]        = { 4, 2, 0, -3, -6 };       // Monthly Approval shift

    // One-time Emergency Municipal Bond (bailout when Treasury < $20,000)
    constexpr int BOND_TRIGGER_THRESHOLD  = 20000;
    constexpr int BOND_CASH_INJECTION     = 45000;
    constexpr int BOND_POPULARITY_PENALTY = -8;
    constexpr int BOND_EXTRA_UPKEEP       = 3000;
    constexpr int BOND_LOG_EVENT_ID       = 0;

    // Ending & action thresholds
    constexpr int HEAT_HOUSE_RAID_THRESHOLD     = 85;
    constexpr int HEAT_FLIGHT_CAUGHT_THRESHOLD  = 75;
    constexpr int HEAT_CRISIS_MUSIC_THRESHOLD   = 60;
    constexpr int HEAT_CORRUPT_ELECTION_MIN     = 40;
    constexpr int POPULARITY_REELECTION_MIN     = 55;
    constexpr int FLEE_MIN_BALANCE              = 120000;
    constexpr int CRISIS_MUSIC_MONTH            = 10;

    // Hidden heat rumor tiers
    constexpr int RUMOR_TIERS[] = { 20, 40, 60, 75 };
    constexpr int NUM_RUMOR_TIERS = 4;

    // Desk hotspot rectangles in 1280x720 virtual coordinates
    // Positioned directly on the mahogany desk surface
    constexpr float PHONE_HOTSPOT_X     = 205.0f;
    constexpr float PHONE_HOTSPOT_Y     = 462.0f;
    constexpr float PHONE_HOTSPOT_W     = 175.0f;
    constexpr float PHONE_HOTSPOT_H     = 140.0f;

    constexpr float NEWS_HOTSPOT_X      = 880.0f;
    constexpr float NEWS_HOTSPOT_Y      = 468.0f;
    constexpr float NEWS_HOTSPOT_W     = 205.0f;
    constexpr float NEWS_HOTSPOT_H     = 134.0f;

    // File paths (relative to executable directory)
    constexpr const char* DB_PATH                = "mayors_office.db";
    constexpr const char* SCHEMA_PATH            = "assets/sql/schema.sql";
    constexpr const char* SEED_PATH              = "assets/sql/seed.sql";
    constexpr const char* SERIF_FONT_PATH        = "assets/fonts/newspaper_serif.ttf";
    constexpr const char* SERIF_BOLD_FONT_PATH   = "assets/fonts/newspaper_bold.ttf";
    constexpr const char* SERIF_ITALIC_FONT_PATH = "assets/fonts/newspaper_italic.ttf";

} // namespace Constants

// Display metadata for each of the 8 endings (code, headline, and epilogue story)
struct EndingInfo {
    const char* code;
    const char* title;
    const char* epilogue;
};

// Returns code, title, and epilogue for any EndingType
inline const EndingInfo& endingInfo(EndingType t) {
    static const EndingInfo kNone = {
        "NONE",
        "Term in Progress",
        "Your term at City Hall is still underway."
    };
    static const EndingInfo kBankruptcy = {
        "BANKRUPTCY",
        "MUNICIPAL DEFAULT: STATE RECEIVERSHIP",
        "The city treasury hit rock bottom. Checks to sanitation crews and first responders bounced at dawn. "
        "Before noon, the Governor declared a fiscal emergency, dissolved your administration, and handed the "
        "keys of City Hall to a state-appointed emergency financial control board."
    };
    static const EndingInfo kVotedOutEarly = {
        "VOTED_OUT_EARLY",
        "RECALLED BY FURIOUS CITIZENS",
        "Public approval collapsed completely. After weeks of gridlocked streets, recall petitions, and "
        "bipartisan outrage on the council floor, an emergency recall vote removed you from office before "
        "your term could even reach Election Day."
    };
    static const EndingInfo kHouseRaid = {
        "HOUSE_RAID",
        "DAWN RAID: FEDERAL INDICTMENT",
        "At 5:30 AM, federal marshals battered down your front door armed with grand jury indictments and "
        "boxes of subpoenaed bank ledgers. Every kickback, shell company, and backroom deal had been quietly "
        "logged by investigators. You leave City Hall in handcuffs."
    };
    static const EndingInfo kAirportEscape = {
        "AIRPORT_ESCAPE",
        "MIDNIGHT FLIGHT TO AN EXTRADITION-FREE HAVEN",
        "With a six-figure offshore nest egg and packed luggage waiting in the trunk, you slipped onto a "
        "private turboprop thirty minutes before the press caught wind of your departure. City Hall woke up "
        "to an empty desk while you toasted the sunrise on a tropical balcony."
    };
    static const EndingInfo kCaughtFleeing = {
        "CAUGHT_FLEEING",
        "INTERCEPTED ON THE TARMAC",
        "You tried to bolt with your illicit fortune, but federal agents had already placed your passport "
        "and charter tail number on a watchlist. Police cruisers boxed in your sedan beside the runway stairs, "
        "turning a tropical getaway into a no-bail flight-risk detention."
    };
    static const EndingInfo kHonestReelection = {
        "HONEST_REELECTION",
        "LANDSLIDE MANDATE: THE REFORM MAYOR",
        "Against every cynical prediction, you kept the city solvent, won the trust of working neighborhoods, "
        "and refused to sell out City Hall. Voters rewarded your integrity with a decisive second-term mandate "
        "and a spotless public record."
    };
    static const EndingInfo kCorruptReelection = {
        "CORRUPT_REELECTION",
        "THE VELVET MACHINE: RE-ELECTED UNDER A SHADOW",
        "Ribbon-cuttings, patronage deals, and carefully timed handouts kept the voters happy enough to return "
        "you to office. Whispers and investigative reporters still circle City Hall, but for now, the machine "
        "you built owns this city."
    };
    static const EndingInfo kVotedOutElection = {
        "VOTED_OUT_ELECTION",
        "CONCESSION SPEECH: ONE-TERM MAYOR",
        "You survived all twelve months without indictment or bankruptcy, but a weary electorate wanted fresh "
        "leadership. As ballot counts rolled in late on Election Night, you delivered a polite concession "
        "speech and packed up your family photos."
    };

    switch (t) {
        case EndingType::BANKRUPTCY:         return kBankruptcy;
        case EndingType::VOTED_OUT_EARLY:    return kVotedOutEarly;
        case EndingType::HOUSE_RAID:         return kHouseRaid;
        case EndingType::AIRPORT_ESCAPE:     return kAirportEscape;
        case EndingType::CAUGHT_FLEEING:     return kCaughtFleeing;
        case EndingType::HONEST_REELECTION:  return kHonestReelection;
        case EndingType::CORRUPT_REELECTION: return kCorruptReelection;
        case EndingType::VOTED_OUT_ELECTION: return kVotedOutElection;
        case EndingType::NONE:
        default:                             return kNone;
    }
}

#endif // CONSTANTS_HPP
