BEGIN TRANSACTION;

-- ============================================================================
-- EVENTS (first pass: months 1-3, 10 events, enough to prove the schema and the loader)
-- Naming convention: event_id = month * 100 + sequence_order
-- Portrait keys:
--   Core: treasurer, secretary, police_chief, activist, mayor
--   Expansion: judge, union_boss, editor, mob_boss
-- ============================================================================

INSERT INTO events (event_id, month, sequence_order, speaker_name, portrait_key, dialogue_text, required_flag, forbidden_flag) VALUES
-- MONTH 1
(101, 1, 1, 'City Treasurer', 'treasurer',
 'Welcome to City Hall, Mayor. Winter potholes have crippled Main Street, and paving contractors are waiting in the lobby for your signature.',
 NULL, NULL),
(102, 1, 2, 'Chronicle Editor', 'editor',
 'The Metropolitan Press Club wants an inaugural briefing on your administration''s priorities and public records policy before our Monday edition.',
 NULL, NULL),

-- MONTH 2 (Mutually Exclusive Chains from Month 1 + Core Events)
(201, 2, 1, 'Chronicle Editor', 'editor',
 'Mayor, my investigative desk pulled the filings on your cousin''s paving firm. It was incorporated two hours before you signed the check. Care to comment before print?',
 'corrupt_roads', NULL),
(202, 2, 1, 'Labor Union Boss', 'union_boss',
 'Your vetted union crews finished the Main Street repaving under budget, Mayor. Our Trades Council wants to co-sponsor an Eastside apprentice program with the savings.',
 'honest_roads', NULL),
(203, 2, 2, 'Community Activist', 'activist',
 'Heating pipes in the Eastside public housing towers burst last night. Families are freezing while landlords blame the municipal utility board.',
 NULL, NULL),
(204, 2, 3, 'City Treasurer', 'treasurer',
 'Our annual municipal bond auction closes today. Wall Street underwriters offered a private commission if we use their high-fee syndicate.',
 NULL, NULL),
(205, 2, 4, 'Don Moretti', 'mob_boss',
 'Welcome to the big leagues, Mayor. My associates keep construction sites peaceful along the riverfront, and we can deliver fast private cash if City Hall looks kindly on our haulers.',
 NULL, NULL),

-- MONTH 3 (Dock Thefts + Landlord Lawsuit Callback + Casino Rezoning)
(301, 3, 1, 'Police Chief', 'police_chief',
 'Cargo thefts at the riverfront docks are spiking. The union wants overtime patrols, while a dockside syndicate offered quiet campaign gifts to look away.',
 NULL, NULL),
(302, 3, 2, 'City Judge', 'judge',
 'Eastside tenants brought frozen pipes and your secret landlord waiver before my bench this morning, Mayor. I can order emergency repairs or delay the hearing.',
 'slumlord_bribe', NULL),
(303, 3, 3, 'Secretary', 'secretary',
 'A real estate conglomerate wants the historic riverside park rezoned for a luxury casino promenade and offered a consulting retainer.',
 NULL, NULL);










-- ============================================================================
-- CHOICES (for the months 1-3 events above)
-- Rules enforced by SeedCheck:
-- 1. choice_id = event_id * 10 + choice_number
-- 2. Narrative wording only in choice_text (NO digits, $, %, or [Requires tags)
-- 3. Every event has at least one ungated (min_pop=0, min_res=0) non-negative reserve delta choice
-- ============================================================================

INSERT INTO choices (choice_id, event_id, choice_text, min_popularity, min_reserves, delta_popularity, delta_reserves, delta_personal, delta_heat, sets_flag, news_headline, news_body) VALUES
-- Event 101: Winter Potholes
(1011, 101, 'Hire vetted union crews for full citywide repaving', 0, 40000, 10, -40000, 0, -6, 'honest_roads',
 'MAYOR LAUNCHES TRANSPARENT WINTER ROAD REPAIR DRIVE',
 'Public works crews began repaving Main Street at dawn under open-book municipal oversight, drawing praise from commuters.'),
(1012, 101, 'Award a no-bid paving contract to your cousin''s firm', 0, 0, -6, -30000, 18000, 15, 'corrupt_roads',
 'WATCHDOGS QUESTION RUSHED PAVING CONTRACT AT CITY HALL',
 'Records show an unvetted firm won a lucrative street repair deal within hours of the Mayor taking office.'),
(1013, 101, 'Reallocate existing maintenance fees and patch priority lanes', 0, 0, -2, 4000, 0, 0, NULL,
 'CITY CREWS PATCH PRIORITY LANES UNDER TIGHT BUDGET',
 'Public works filled the most dangerous potholes on Main Street while postponing wider avenue resurfacing.'),
(1014, 101, 'Share emergency resurfacing costs evenly with downtown business associations', 0, 15000, 5, -12000, 0, -2, 'honest_roads',
 'DOWNTOWN MERCHANTS CO-FUND WINTER MAIN STREET REPAVING',
 'Neighborhood shopkeepers split resurfacing costs with City Hall, speeding repairs at half the municipal price.'),

-- Event 102: Press Club Briefing
(1021, 102, 'Pledge open budget ledgers and weekly press briefings', 0, 0, 8, -10000, 0, -6, 'open_press',
 'MAYOR PLEDGES OPEN LEDGERS AT PRESS CLUB BREAKFAST',
 'Reporters applauded a new executive order opening municipal contract logs to public inspection.'),
(1022, 102, 'Host a lavish private reception for friendly media owners', 0, 0, 3, -25000, 14000, 14, 'bought_press',
 'CLOSED-DOOR GALA MARKS MAYOR''S MEDIA OUTREACH',
 'Broadcast executives praised the new administration after an upscale banquet, while independent journalists were left outside.'),
(1023, 102, 'Issue a brief written statement and skip the banquet', 0, 0, 1, 4000, 0, 0, NULL,
 'CITY HALL RELEASES CAUTIOUS INAUGURAL POLICY MEMO',
 'The Mayor declined a live press conference in favor of a short written summary of legislative goals.'),

-- Event 201: Paving Shell Company Exposed (Callback: corrupt_roads)
(2011, 201, 'Cancel the irregular contract and return the disputed funds', 0, 0, 6, -20000, -10000, -14, 'roads_cleaned',
 'MAYOR CANCELS DISPUTED PAVING DEAL AFTER AUDIT REVIEW',
 'City Hall terminated a controversial road vendor and ordered new competitive bids to restore public confidence.'),
(2012, 201, 'Pay a PR lobbyist to bury the story and stonewall the editor', 0, 0, -5, -10000, 16000, 14, 'reporter_blocked',
 'PRESS ASSOCIATION PROTESTS STONEWALLING AT CITY HALL',
 'Investigative reporters accused the Mayor''s office of hiding public works invoices behind legal delays.'),
(2013, 201, 'Blame a clerical filing error and release redacted summaries', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY HALL BLAMES FILING ERROR FOR MISSING ROAD RECORDS',
 'Officials released heavily redacted contract summaries while promising updated bookkeeping standards.'),

-- Event 202: Union Trades Partnership (Callback: honest_roads)
(2021, 202, 'Launch a joint youth apprenticeship and sidewalk repair drive', 0, 25000, 10, -25000, 0, -5, 'union_ally',
 'MAYOR AND TRADES COUNCIL LAUNCH YOUTH APPRENTICE CORPS',
 'Union craftsmen will mentor neighborhood apprentices while rebuilding aging Eastside sidewalks ahead of schedule.'),
(2022, 202, 'Ask union stewards to steer subcontracts to loyal donors', 0, 0, -4, 8000, 18000, 13, 'union_kickback',
 'QUESTIONS RAISED OVER SUBCONTRACTS IN APPRENTICE PROGRAM',
 'Rival contractors questioned how secondary suppliers were chosen under the new municipal trades partnership.'),
(2023, 202, 'Accept the union commendation and return surplus funds to reserves', 0, 0, 2, 5000, 0, 0, NULL,
 'MAIN STREET REPAVING FINISHES UNDER BUDGET',
 'The City Treasurer credited competitive union bidding for leaving modest savings in the general fund.'),

-- Event 203: Eastside Heating Pipes
(2031, 203, 'Deploy emergency city boilermakers and replace the mains', 0, 0, 10, -35000, 0, -5, 'eastside_heated',
 'CITY CREWS RESTORE HEAT TO EASTSIDE TOWERS OVERNIGHT',
 'Tenants cheered as municipal engineers installed high-capacity boilers during sub-zero temperatures.'),
(2032, 203, 'Fine the landlords heavily but pocket a settlement waiver fee', 0, 0, -8, 10000, 16000, 14, 'slumlord_bribe',
 'TENANTS FREEZE AS CITY SETTLES HOUSING CODE DISPUTE',
 'Housing advocates condemned a closed-door settlement that left broken heating mains unrepaired for days.'),
(2033, 203, 'Open warming shelters in school gyms until pipes thaw', 0, 0, 1, 4000, 0, 0, NULL,
 'TEMPORARY WARMING SHELTERS OPEN ACROSS EASTSIDE WARD',
 'Volunteers staffed neighborhood gymnasiums while landlords and utility crews argued over repair costs.'),

-- Event 204: Municipal Bond Auction
(2041, 204, 'Select the lowest-cost public credit union syndicate', 45, 0, 6, 18000, 0, -5, 'clean_bonds',
 'LOW-FEE MUNICIPAL BOND SALE SAVES TAXPAYERS MILLIONS',
 'Financial analysts praised City Hall for choosing a transparent bidding process on infrastructure bonds.'),
(2042, 204, 'Steer the bond issuance to the Wall Street syndicate for a kickback', 0, 0, -4, 5000, 21000, 15, 'corrupt_bonds',
 'HIGH UNDERWRITING FEES RAISE EYEBROWS IN CITY BOND SALE',
 'Watchdogs questioned why City Hall paid premium brokerage fees on routine municipal financing.'),
(2043, 204, 'Roll over existing short-term notes without new fees', 0, 0, -1, 4000, 0, 0, NULL,
 'TREASURY ROLLS OVER SHORT-TERM NOTES IN QUIET AUCTION',
 'The Finance Department opted for a conservative note renewal to keep borrowing costs steady.'),

-- Event 301: Riverfront Dock Thefts
(3011, 301, 'Fund a dedicated harbor police task force and floodlights', 0, 0, 9, -30000, 0, -6, 'harbor_secured',
 'HARBOR TASK FORCE CRACKS DOWN ON WATERFRONT CARGO THEFT',
 'New patrol launches and floodlit piers cut dockside pilfering in half within two weeks.'),
(3012, 301, 'Pull patrols back from Pier Four in exchange for syndicate envelopes', 0, 0, -6, 0, 21000, 16, 'dock_kickback',
 'DOCKWORKERS COMPLAIN OF VANISHING NIGHT PATROLS AT PIER FOUR',
 'Union stewards say police cruisers rarely appear near waterfront warehouses after midnight.'),
(3013, 301, 'Require shipping firms to hire their own private gate guards', 0, 0, -2, 4000, 0, 0, NULL,
 'CITY SHIFTS PIER SECURITY COSTS TO FREIGHT OPERATORS',
 'Harbor warehouses will fund their own gate security under new municipal licensing rules.'),

-- Event 302: Emergency Housing Writ (Callback: slumlord_bribe)
(3021, 302, 'Compel landlords to pay restitution and co-fund emergency heat', 0, 0, 7, -20000, 0, -11, 'court_reformed',
 'JUDGE ORDERS LANDLORD RESTITUTION IN EASTSIDE HEAT CASE',
 'Following a stern courtroom hearing, City Hall joined tenants in forcing property owners to rebuild basement boilers.'),
(3022, 302, 'Have city attorneys file procedural motions to delay the hearing', 0, 0, -6, -5000, 14000, 13, 'court_obstructed',
 'HOUSING ADVOCATES ANGERED BY CITY HALL COURT DELAYS',
 'Eastside residents walked out of municipal court after city lawyers sought another ninety-day continuance.'),
(3023, 302, 'Agree to non-binding mediation while keeping existing fines', 0, 0, -2, 3500, 0, 3, NULL,
 'COURT REFERS EASTSIDE HOUSING DISPUTE TO MEDIATION',
 'The municipal judge ordered city housing inspectors and landlords into closed mediation talks.'),

-- Event 303: Riverside Park Rezoning
(3031, 303, 'Preserve the park and expand community walking trails', 0, 25000, 10, -25000, 0, -5, 'park_saved',
 'RIVERSIDE PARK PROTECTED UNDER NEW GREENWAY CHARTER',
 'Families packed the riverfront to celebrate new lighting, gardens, and pedestrian paths.'),
(3032, 303, 'Approve the casino rezoning and accept the offshore retainer', 0, 0, -9, 22000, 24000, 16, 'casino_approved',
 'OUTRAGE AS HISTORIC PARK REZONED FOR LUXURY CASINO STRIP',
 'Protesters jeered outside council chambers after a sudden vote cleared trees for commercial development.'),
(3033, 303, 'Lease a small corner of the lot for weekend farmers markets', 0, 0, -2, 5000, 0, 0, NULL,
 'WEEKEND MARKET PERMITS BRING MODEST REVENUE TO RIVERSIDE',
 'City Hall balanced preservation and commerce by licensing temporary weekend market stalls.'),
(3034, 303, 'Auction naming rights to the amphitheater to civic philanthropists', 50, 0, 5, 16000, 0, -2, 'park_saved',
 'CIVIC ENDOWMENT REBUILDS RIVERSIDE AMPHITHEATER WITHOUT DEBT',
 'Local arts patrons funded park restoration in exchange for a historic plaque beside the riverfront stage.'),
































-- Event 205: Don Moretti's Waterfront Protection Offer (Month 2, Unconditional)
(2051, 205, 'Order state racketeering inspectors onto every syndicate construction gate', 0, 0, 7, -15000, 0, -6, 'mob_refused',
 'MAYOR REJECTS WATERFRONT SYNDICATE AND ORDERS SITE INSPECTIONS',
 'City inspectors accompanied state investigators onto riverfront construction yards in a show of independence.'),
(2052, 205, 'Accept Don Moretti''s private envelope and exempt his haulers from city inspections', 0, 0, -6, 15000, 16000, 14, 'mob_pact',
 'SYNDICATE-LINKED CONTRACTORS GAIN FAST PERMITS ON RIVERFRONT',
 'Construction permits moved overnight without safety inspections, raising quiet alarms among civic watchdogs.'),
(2053, 205, 'Maintain routine municipal inspections and decline private meetings', 0, 0, 1, 4000, 0, 0, NULL,
 'CITY HALL MAINTAINS STANDARD PERMIT RULES AT RIVERFRONT',
 'The Mayor kept existing building inspection schedules in place without special exemptions.'),
(2054, 205, 'Split the pier hauling permits with an outside regional cartel for quiet fees', 0, 0, -3, 8000, 11000, 9, 'mob_pact',
 'REGIONAL FREIGHT BROKERS WIN SPLIT WATERFRONT PERMITS',
 'Rival trucking firms grumbled after backroom brokerage fees reshuffled midnight dock schedules.');



-- ============================================================================
-- RUMORS (Hidden Corruption Heat Feedback Channel - Spec v2 Section 4.5 & 7)
-- Tiers: 20, 40, 60, 75
-- ============================================================================

INSERT INTO rumors (min_heat, headline, body) VALUES
(20, 'WHISPERS AT CITY HALL',
 'Staffers say certain contracts moved suspiciously fast this season.'),
(40, 'WATCHDOG GROUP REQUESTS MAYOR''S RECORDS',
 'A civic watchdog has filed a formal request for the Mayor''s calendar and contracts.'),
(60, 'INVESTIGATORS SEEN NEAR CITY HALL',
 'Unmarked cars and men with folders were spotted outside the finance office twice this week.'),
(75, 'SOURCES: GRAND JURY SUBPOENAS ISSUED',
 'Officials close to the case say the net is tightening around the Mayor''s inner circle.');

COMMIT;
