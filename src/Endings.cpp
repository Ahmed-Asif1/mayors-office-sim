// Stores the short code, newspaper headline, epilogue story, photo caption, and verdict tag
// for each of the 8 endings. Keeping all ending text here makes it easy to rewrite stories
// without touching game logic or drawing code.
#include "Endings.hpp"

const EndingInfo& endingInfo(EndingType type) {
    static const EndingInfo NONE_INFO = {
        "NONE",
        "Term in Progress",
        "Your term at City Hall is still underway.",
        "City Hall at sunset.",
        "IN OFFICE",
        ""
    };
    static const EndingInfo BANKRUPTCY_INFO = {
        "BANKRUPTCY",
        "CITY GOES BROKE; STATE STEPS IN",
        "City Hall ran dry on payday, and checks for fire crews bounced before noon. "
        "The Governor declared a fiscal emergency and took over the building.",
        "Chained doors outside City Hall.",
        "BANKRUPT",
        "Drain the city treasury down to $0 or below."
    };
    static const EndingInfo VOTED_OUT_EARLY_INFO = {
        "VOTED_OUT_EARLY",
        "VOTERS RECALL MAYOR EARLY",
        "Public approval collapsed, and neighborhood groups collected recall signatures in two weeks. "
        "Voters removed the Mayor months before Election Day.",
        "Crowds demand a recall at City Hall.",
        "RECALLED",
        "Let public approval drop all the way to 0%."
    };
    static const EndingInfo HOUSE_RAID_INFO = {
        "HOUSE_RAID",
        "FEDS RAID CITY HALL AT DAWN",
        "Federal marshals sealed the marble doors at 5:30 AM with indictments and seized bank ledgers. "
        "Agents traced kickbacks straight to the Mayor's desk.",
        "Federal agents lock down City Hall before sunrise.",
        "INDICTED",
        "Push hidden corruption heat past the breaking point."
    };
    static const EndingInfo AIRPORT_ESCAPE_INFO = {
        "AIRPORT_ESCAPE",
        "MAYOR FLEES ON MIDNIGHT CHARTER",
        "With six figures wired offshore, a private charter lifted off before reporters reached the strip. "
        "City Hall opened Monday to a cleared-out desk.",
        "A private charter lifts off into the rain after midnight.",
        "ESCAPED",
        "Stash $120k in personal cash and flee before the feds watch the runway."
    };
    static const EndingInfo CAUGHT_FLEEING_INFO = {
        "CAUGHT_FLEEING",
        "POLICE NAB MAYOR ON RUNWAY",
        "Federal agents flagged the Mayor's passport hours before departure. "
        "Cruisers boxed in the sedan beside the boarding stairs, and a judge denied bail.",
        "Cruisers block the Mayor's sedan beside a waiting plane.",
        "ARRESTED",
        "Try to flee with $120k after heavy heat puts you on a watchlist."
    };
    static const EndingInfo HONEST_REELECTION_INFO = {
        "HONEST_REELECTION",
        "REFORM MAYOR WINS SECOND TERM",
        "City Hall stayed solvent, repaired the streets, and kept its contract books open. "
        "Working wards turned out in force to award a clear second term.",
        "Supporters gather on Election Night.",
        "RE-ELECTED",
        "Finish Month 12 with 55%+ approval and a clean record."
    };
    static const EndingInfo CORRUPT_REELECTION_INFO = {
        "CORRUPT_REELECTION",
        "MACHINE MAYOR HOLDS CITY HALL",
        "Ribbon-cuttings and ward favors carried enough precincts to keep City Hall. "
        "Reporters are still pulling ledgers, though the voters spoke.",
        "Ward bosses toast another term behind closed doors.",
        "MACHINE WINS",
        "Finish Month 12 with 55%+ approval despite heavy corruption heat."
    };
    static const EndingInfo VOTED_OUT_ELECTION_INFO = {
        "VOTED_OUT_ELECTION",
        "VOTERS OUST ONE-TERM MAYOR",
        "The administration finished twelve months without bankruptcy or indictment, though voters chose a challenger. "
        "The Mayor delivered a brief concession speech and packed up.",
        "One packed box left in the dark office.",
        "DEFEATED",
        "Survive to Election Night with less than 55% approval."
    };

    switch (type) {
        case EndingType::BANKRUPTCY:         return BANKRUPTCY_INFO;
        case EndingType::VOTED_OUT_EARLY:    return VOTED_OUT_EARLY_INFO;
        case EndingType::HOUSE_RAID:         return HOUSE_RAID_INFO;
        case EndingType::AIRPORT_ESCAPE:     return AIRPORT_ESCAPE_INFO;
        case EndingType::CAUGHT_FLEEING:     return CAUGHT_FLEEING_INFO;
        case EndingType::HONEST_REELECTION:  return HONEST_REELECTION_INFO;
        case EndingType::CORRUPT_REELECTION: return CORRUPT_REELECTION_INFO;
        case EndingType::VOTED_OUT_ELECTION: return VOTED_OUT_ELECTION_INFO;
        case EndingType::NONE:
        default:                             return NONE_INFO;
    }
}
