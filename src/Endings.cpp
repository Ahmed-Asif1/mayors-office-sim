// Stores the short code, newspaper headline, and epilogue paragraph for each of the 8 endings.
#include "Endings.hpp"

const EndingInfo& endingInfo(EndingType type) {
    static const EndingInfo NONE_INFO = {
        "NONE",
        "Term in Progress",
        "Your term at City Hall is still underway."
    };
    static const EndingInfo BANKRUPTCY_INFO = {
        "BANKRUPTCY",
        "CITY GOES BROKE; STATE STEPS IN",
        "City Hall ran out of cash on payday, and checks for fire crews bounced before breakfast. "
        "By noon, the Governor declared a fiscal emergency and took your keys."
    };
    static const EndingInfo VOTED_OUT_EARLY_INFO = {
        "VOTED_OUT_EARLY",
        "VOTERS RECALL MAYOR EARLY",
        "Your approval hit zero and angry neighborhoods gathered recall signatures in two weeks. "
        "Voters threw you out of City Hall months before Election Day."
    };
    static const EndingInfo HOUSE_RAID_INFO = {
        "HOUSE_RAID",
        "FEDS RAID MAYOR'S HOME AT DAWN",
        "Federal marshals broke down your front door at 5:30 AM with indictments and bank ledgers. "
        "They traced the kickbacks straight to your desk, and you left in handcuffs."
    };
    static const EndingInfo AIRPORT_ESCAPE_INFO = {
        "AIRPORT_ESCAPE",
        "MAYOR FLEES ON MIDNIGHT CHARTER",
        "With six figures offshore and bags in the trunk, your private plane cleared the runway before reporters arrived. "
        "City Hall woke up to an empty desk while you had breakfast by the beach."
    };
    static const EndingInfo CAUGHT_FLEEING_INFO = {
        "CAUGHT_FLEEING",
        "POLICE NAB MAYOR ON RUNWAY",
        "You made a run for the charter strip, but federal agents had already flagged your passport. "
        "Police cruisers boxed in your sedan beside the stairs, and a judge denied bail."
    };
    static const EndingInfo HONEST_REELECTION_INFO = {
        "HONEST_REELECTION",
        "REFORM MAYOR WINS SECOND TERM",
        "You kept the city solvent, paved the streets, and kept the books open. "
        "Working neighborhoods turned out in force and handed you a second term."
    };
    static const EndingInfo CORRUPT_REELECTION_INFO = {
        "CORRUPT_REELECTION",
        "MACHINE MAYOR HOLDS CITY HALL",
        "Ribbon-cuttings and ward favors kept enough voters happy on Election Day. "
        "Reporters are still digging through your files, but for now, you own this town."
    };
    static const EndingInfo VOTED_OUT_ELECTION_INFO = {
        "VOTED_OUT_ELECTION",
        "VOTERS OUST ONE-TERM MAYOR",
        "You survived twelve months without a bankruptcy or a raid, but voters wanted someone new. "
        "You gave a short concession speech and packed your desk before dawn."
    };

    switch (type) {
        case EndingType::BANKRUPTCY:         return BANKRUPTCY_INFO; // using enums to return the ending info for each ending type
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
