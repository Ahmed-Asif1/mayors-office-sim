// Stores the short code, newspaper headline, epilogue story, photo caption, verdict tag,
// category, unlock hint, and contextual twist lines for all 8 endings.
#include "Endings.hpp"
#include "Constants.hpp"

using namespace std;

const EndingInfo& endingInfo(EndingType type) {
    static const EndingInfo NONE_INFO = {
        "NONE",
        "Term in Progress",
        "Your term at City Hall is still underway.",
        "City Hall at sunset.",
        "IN OFFICE",
        "In Office",
        ""
    };
    static const EndingInfo BANKRUPTCY_INFO = {
        "BANKRUPTCY",
        "CITY GOES BROKE; STATE STEPS IN",
        "City Hall ran dry on payday, and fire crew checks bounced before noon. "
        "The Governor sent state trustees to take the keys.",
        "Padlocks on the City Hall doors.",
        "BANKRUPT",
        "Downfall Ending",
        "Run city reserves down to $0."
    };
    static const EndingInfo VOTED_OUT_EARLY_INFO = {
        "VOTED_OUT_EARLY",
        "VOTERS RECALL MAYOR EARLY",
        "Neighborhood captains filled recall petitions in ten days flat. "
        "Voters threw the Mayor out months before Election Day.",
        "Pickets pack the City Hall steps.",
        "RECALLED",
        "Downfall Ending",
        "Let public approval drop to 0%."
    };
    static const EndingInfo HOUSE_RAID_INFO = {
        "HOUSE_RAID",
        "FEDS RAID CITY HALL AT DAWN",
        "Federal marshals sealed the lobby at 5:30 AM and hauled out the bank ledgers. "
        "Agents traced the kickbacks straight to the Mayor's desk.",
        "Federal marshals lock down the lobby.",
        "INDICTED",
        "Downfall Ending",
        "Push hidden corruption heat past the breaking point."
    };
    static const EndingInfo AIRPORT_ESCAPE_INFO = {
        "AIRPORT_ESCAPE",
        "MAYOR FLEES ON MIDNIGHT CHARTER",
        "The Mayor wired six figures offshore and boarded a midnight charter out of town. "
        "Clerks opened City Hall Monday to a bare desk.",
        "A midnight charter clears the runway.",
        "ESCAPED",
        "Escape Ending",
        "Stash $120k in personal cash and flee before feds watch the runway."
    };
    static const EndingInfo CAUGHT_FLEEING_INFO = {
        "CAUGHT_FLEEING",
        "POLICE NAB MAYOR ON RUNWAY",
        "Agents flagged the Mayor's passport hours before takeoff. "
        "Patrol cars boxed in the sedan by the boarding stairs, and the judge denied bail.",
        "Patrol cars trap the Mayor's sedan.",
        "ARRESTED",
        "Escape Ending",
        "Try to flee with $120k after heavy heat puts you on a federal watchlist."
    };
    static const EndingInfo HONEST_REELECTION_INFO = {
        "HONEST_REELECTION",
        "REFORM MAYOR WINS SECOND TERM",
        "The Mayor kept the vault full, paved the streets, and opened the contract books. "
        "Working wards turned out in force for a clean second term.",
        "Crowds cheer on Election Night.",
        "RE-ELECTED",
        "Election Ending",
        "Finish Month 12 with 55%+ approval and a clean record."
    };
    static const EndingInfo CORRUPT_REELECTION_INFO = {
        "CORRUPT_REELECTION",
        "CROOKED MAYOR KEEPS CITY HALL",
        "Ward bosses and street cash locked up enough precincts to keep City Hall. "
        "Reporters still hunt the ledgers while the Mayor pours drinks upstairs.",
        "Ward bosses toast behind closed doors.",
        "RIGGED WIN",
        "Election Ending",
        "Finish Month 12 with 55%+ approval despite heavy corruption heat."
    };
    static const EndingInfo VOTED_OUT_ELECTION_INFO = {
        "VOTED_OUT_ELECTION",
        "VOTERS OUST ONE-TERM MAYOR",
        "The Mayor finished twelve months without bankruptcy or indictment, then lost at the polls. "
        "After a short concession speech, aides cleared the desk.",
        "One packed box in a dark office.",
        "DEFEATED",
        "Election Ending",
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

// Looks up an EndingType from its stored SQLite code (used to color-code Past Terms badges).
EndingType endingTypeFromCode(const string& code) {
    for (EndingType e : ALL_ENDINGS) {
        if (code == endingInfo(e).code) {
            return e;
        }
    }
    return EndingType::NONE;
}

// Appends one short contextual twist to the ending story based on what else happened in the term.
string buildContextualEpilogue(EndingType type, int popularity, int reserves,
                               int personal, int heat,
                               const unordered_set<string>& flags) {
    string story = endingInfo(type).epilogue;
    const bool mobTies = flags.contains("mob_pact") || flags.contains("mob_warehouses");

    switch (type) {
        case EndingType::BANKRUPTCY:
            if (heat >= Constants::HEAT_CRISIS_MUSIC_THRESHOLD) {
                story += " State auditors also found federal kickback trails, and marshals waited by the side door.";
            } else if (flags.contains("bond_issued")) {
                story += " The emergency bailout loan bought a few extra weeks, then buried the ledger under interest.";
            } else if (personal >= 60000) {
                story += " Reporters noticed the city ran dry while the Mayor's private accounts swelled.";
            }
            break;

        case EndingType::VOTED_OUT_EARLY:
            if (heat >= Constants::HEAT_CRISIS_MUSIC_THRESHOLD) {
                story += " Voters beat the federal grand jury by days; prosecutors filed charges before the desk cleared.";
            } else if (flags.contains("protest_crackdown")) {
                story += " Photos of the Civic Square sweep hung on every precinct wall as recall ballots opened.";
            } else if (flags.contains("water_coverup")) {
                story += " South Ward parents brought jars of brown tap water straight to the recall hearing.";
            } else if (mobTies) {
                story += " Dockside rumors tied City Hall to Don Moretti right as the recall ballots opened.";
            }
            break;

        case EndingType::HOUSE_RAID:
            if (flags.contains("files_shredded")) {
                story += " Plumbers and federal agents pulled wet voucher strips straight out of the basement drain.";
            } else if (mobTies) {
                story += " Wiretaps from Don Moretti's waterfront crew sealed the conspiracy counts.";
            } else if (personal >= Constants::FLEE_MIN_BALANCE) {
                story += " Marshals froze the offshore charter account minutes before the Mayor reached the strip.";
            } else if (popularity <= Constants::CRISIS_APPROVAL_THRESHOLD) {
                story += " Crowds lined the marble steps cheering as agents walked the Mayor out.";
            }
            break;

        case EndingType::AIRPORT_ESCAPE:
            if (mobTies || flags.contains("casino_approved")) {
                story += " Back home, reporters traced the offshore wire straight to waterfront and casino kickbacks.";
            } else if (flags.contains("water_coverup")) {
                story += " The Mayor cleared the coast hours before South Ward lab sheets hit the front page.";
            } else if (reserves <= Constants::CRISIS_TREASURY_THRESHOLD) {
                story += " City Hall was left nearly broke while the charter crossed the coast.";
            }
            break;

        case EndingType::CAUGHT_FLEEING:
            if (flags.contains("flipped_on_mob")) {
                story += " Turning over Moretti's dock ledgers did not erase the rest of the Mayor's paper trail.";
            } else if (mobTies) {
                story += " Don Moretti's port brokers cut deals with prosecutors before sunrise.";
            } else if (popularity <= Constants::CRISIS_APPROVAL_THRESHOLD) {
                story += " Angry taxpayers packed the courthouse steps as bail was denied.";
            }
            break;

        case EndingType::HONEST_REELECTION:
            if (flags.contains("whistleblower_protected")) {
                story += " Shielding the finance clerk turned a late-October leak into the campaign's finest hour.";
            } else if (flags.contains("open_press") || flags.contains("union_ally")) {
                story += " Open ledgers and loyal union halls turned Election Night into a landmark sweep.";
            } else if (reserves >= Constants::START_RESERVES) {
                story += " Bond raters praised the strong city surplus heading into Term Two.";
            }
            break;

        case EndingType::CORRUPT_REELECTION:
            if (heat >= Constants::HEAT_CRISIS_MUSIC_THRESHOLD) {
                story += " Federal prosecutors watched the victory speech from across the street, sharpening subpoenas.";
            } else if (flags.contains("protest_crackdown")) {
                story += " Downtown precincts stayed quiet behind police barricades while ward captains counted ballots.";
            } else if (mobTies) {
                story += " Don Moretti's crews toasted from the riverfront, expecting four more quiet years.";
            }
            break;

        case EndingType::VOTED_OUT_ELECTION:
            if (heat >= Constants::HEAT_CORRUPT_ELECTION_MIN) {
                story += " Losing the vote was only the start; the incoming Mayor promised to hand the ledgers to federal agents.";
            } else if (flags.contains("bond_issued")) {
                story += " Voters never forgave the steep bailout bond and the monthly debt drain that followed.";
            } else if (personal >= 80000) {
                story += " Even in defeat, the Mayor walked out with a heavy private bank account.";
            }
            break;

        case EndingType::NONE:
        default:
            break;
    }

    return story;
}
