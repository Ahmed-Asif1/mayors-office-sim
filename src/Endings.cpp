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
        "City Hall ran dry on payday, and fire crew checks bounced before noon. "
        "The Governor sent state trustees to take the keys.",
        "Padlocks on the City Hall doors.",
        "BANKRUPT",
        "Run city reserves down to $0."
    };
    static const EndingInfo VOTED_OUT_EARLY_INFO = {
        "VOTED_OUT_EARLY",
        "VOTERS RECALL MAYOR EARLY",
        "Neighborhood captains filled recall petitions in ten days flat. "
        "Voters threw the Mayor out months before Election Day.",
        "Pickets pack the City Hall steps.",
        "RECALLED",
        "Let public approval drop to 0%."
    };
    static const EndingInfo HOUSE_RAID_INFO = {
        "HOUSE_RAID",
        "FEDS RAID CITY HALL AT DAWN",
        "Federal marshals sealed the lobby at 5:30 AM and hauled out the bank ledgers. "
        "Agents traced the kickbacks straight to the Mayor's desk.",
        "Federal marshals lock down the lobby.",
        "INDICTED",
        "Push hidden corruption heat past the limit."
    };
    static const EndingInfo AIRPORT_ESCAPE_INFO = {
        "AIRPORT_ESCAPE",
        "MAYOR FLEES ON MIDNIGHT CHARTER",
        "The Mayor wired six figures offshore and boarded a midnight charter out of town. "
        "Clerks opened City Hall Monday to a bare desk.",
        "A midnight charter clears the runway.",
        "ESCAPED",
        "Stash $120k and flee before feds watch the runway."
    };
    static const EndingInfo CAUGHT_FLEEING_INFO = {
        "CAUGHT_FLEEING",
        "POLICE NAB MAYOR ON RUNWAY",
        "Agents flagged the Mayor's passport hours before takeoff. "
        "Patrol cars boxed in the sedan by the boarding stairs, and the judge denied bail.",
        "Patrol cars trap the Mayor's sedan.",
        "ARRESTED",
        "Try to flee with $120k under heavy federal heat."
    };
    static const EndingInfo HONEST_REELECTION_INFO = {
        "HONEST_REELECTION",
        "REFORM MAYOR WINS SECOND TERM",
        "The Mayor kept the vault full, paved the streets, and opened the contract books. "
        "Working wards turned out in force for a clean second term.",
        "Crowds cheer on Election Night.",
        "RE-ELECTED",
        "Finish Month 12 with 55%+ approval and a clean record."
    };
    static const EndingInfo CORRUPT_REELECTION_INFO = {
        "CORRUPT_REELECTION",
        "CROOKED MAYOR KEEPS CITY HALL",
        "Ward bosses and street cash locked up enough precincts to keep City Hall. "
        "Reporters still hunt the ledgers while the Mayor pours drinks upstairs.",
        "Ward bosses toast behind closed doors.",
        "RIGGED WIN",
        "Finish Month 12 with 55%+ approval and heavy corruption heat."
    };
    static const EndingInfo VOTED_OUT_ELECTION_INFO = {
        "VOTED_OUT_ELECTION",
        "VOTERS OUST ONE-TERM MAYOR",
        "The Mayor finished twelve months without bankruptcy or indictment, then lost at the polls. "
        "After a short concession speech, aides cleared the desk.",
        "One packed box in a dark office.",
        "DEFEATED",
        "Reach Election Night with under 55% approval."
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
