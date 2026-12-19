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
        "City Hall ran dry on payday, and checks for fire crews bounced before breakfast. "
        "By noon, the Governor declared a fiscal emergency and took your keys.",
        "Chained doors and spilled ledgers outside City Hall.",
        "BANKRUPT",
        "Drain the city treasury down to $0 or below."
    };
    static const EndingInfo VOTED_OUT_EARLY_INFO = {
        "VOTED_OUT_EARLY",
        "VOTERS RECALL MAYOR EARLY",
        "Your approval hit rock bottom and angry neighborhoods gathered recall signatures in two weeks. "
        "Voters threw you out of City Hall months before Election Day.",
        "Crowds gather on the City Hall steps demanding a recall.",
        "RECALLED",
        "Let public approval drop all the way to 0%."
    };
    static const EndingInfo HOUSE_RAID_INFO = {
        "HOUSE_RAID",
        "FEDS RAID MAYOR'S HOME AT DAWN",
        "Federal marshals broke down your front door at 5:30 AM with indictments and bank ledgers. "
        "They traced every kickback straight to your desk, and you left in handcuffs.",
        "Federal agents lock down City Hall before sunrise.",
        "INDICTED",
        "Push hidden corruption heat past the breaking point."
    };
    static const EndingInfo AIRPORT_ESCAPE_INFO = {
        "AIRPORT_ESCAPE",
        "MAYOR FLEES ON MIDNIGHT CHARTER",
        "With six figures offshore and bags in the trunk, your private plane cleared the runway before reporters arrived. "
        "City Hall woke up to an empty desk while you had breakfast by the beach.",
        "A private charter lifts off into the rain after midnight.",
        "ESCAPED",
        "Stash $120k in personal cash and flee before the feds watch the runway."
    };
    static const EndingInfo CAUGHT_FLEEING_INFO = {
        "CAUGHT_FLEEING",
        "POLICE NAB MAYOR ON RUNWAY",
        "You made a run for the charter strip, but federal agents had already flagged your passport. "
        "Cruisers boxed in your sedan beside the boarding stairs, and a judge denied bail.",
        "Cruisers block the Mayor's sedan beside a waiting plane.",
        "ARRESTED",
        "Try to flee with $120k after heavy heat puts you on a watchlist."
    };
    static const EndingInfo HONEST_REELECTION_INFO = {
        "HONEST_REELECTION",
        "REFORM MAYOR WINS SECOND TERM",
        "You kept the city solvent, fixed the streets, and kept the books clean. "
        "Working neighborhoods turned out in force and handed you a clear second term.",
        "Supporters cheer on the City Hall steps on Election Night.",
        "RE-ELECTED",
        "Finish Month 12 with 55%+ approval and a clean record."
    };
    static const EndingInfo CORRUPT_REELECTION_INFO = {
        "CORRUPT_REELECTION",
        "MACHINE MAYOR HOLDS CITY HALL",
        "Ribbon-cuttings and backroom favors kept enough voters happy on Election Day. "
        "Reporters are still digging through your files, but for now, you run this town.",
        "Ward bosses toast another term behind closed doors.",
        "MACHINE WINS",
        "Finish Month 12 with 55%+ approval despite heavy corruption heat."
    };
    static const EndingInfo VOTED_OUT_ELECTION_INFO = {
        "VOTED_OUT_ELECTION",
        "VOTERS OUST ONE-TERM MAYOR",
        "You survived twelve months without a bankruptcy or a raid, but voters wanted a fresh start. "
        "You gave a short concession speech and packed up your desk before dawn.",
        "One packed banker's box left in the darkened Mayor's Office.",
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
