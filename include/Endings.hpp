#ifndef ENDINGS_HPP
#define ENDINGS_HPP

// Maps each EndingType (from EventModels.hpp) to its short code, headline, and story text.
// Used by DatabaseManager (when archiving a finished term), GameRenderOverlays (ending screen),
// and tests/sim_bot.cpp (printing ending names).
#include "EventModels.hpp"

// Text shown on the ending screen, trophy gallery, and saved archives.
struct EndingInfo {
    const char* code;
    const char* title;
    const char* epilogue;
    const char* photoCaption; // Short newspaper caption under the front-page photo
    const char* verdictStamp; // One- or two-word summary tag (e.g. "RE-ELECTED", "INDICTED")
    const char* unlockHint;   // One-line clue shown on locked trophies in the gallery
};

// All 8 endings in display order for the Trophy Gallery and SimBot report.
constexpr EndingType ALL_ENDINGS[8] = {
    EndingType::HONEST_REELECTION,
    EndingType::CORRUPT_REELECTION,
    EndingType::VOTED_OUT_ELECTION,
    EndingType::AIRPORT_ESCAPE,
    EndingType::CAUGHT_FLEEING,
    EndingType::HOUSE_RAID,
    EndingType::BANKRUPTCY,
    EndingType::VOTED_OUT_EARLY
};

const EndingInfo& endingInfo(EndingType type);

#endif // ENDINGS_HPP
