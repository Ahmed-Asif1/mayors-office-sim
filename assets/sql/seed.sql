BEGIN TRANSACTION;

-- ============================================================================
-- EVENTS (48 Events across 12 Months: 26 Core + 22 Chained / Urgent Arcs)
-- Naming convention: event_id = month * 100 + sequence_order
-- Portrait keys:
--   Core: treasurer, secretary, police_chief, activist, mayor
--   Expansion: judge, union_boss, editor, mob_boss, council_speaker, prosecutor, developer
-- is_urgent: 1 marks a 15-second timed crisis call (16 total; core urgent in Months 2,4,5,6,8,9,10,11,12)
-- ============================================================================

INSERT INTO events (event_id, month, sequence_order, speaker_name, portrait_key, dialogue_text, required_flag, forbidden_flag, is_urgent) VALUES
-- MONTH 1
(101, 1, 1, 'City Treasurer', 'treasurer',
 'Welcome to City Hall, Mayor. The winter freeze tore up Main Street, and three paving contractors are waiting in the hall.',
 NULL, NULL, 0),
(102, 1, 2, 'Chronicle Editor', 'editor',
 'Press Club breakfast is Monday. Before we lock the Sunday page, are you opening the contract books or keeping them shut?',
 NULL, NULL, 0),

-- MONTH 2 (Mutually Exclusive Chains from Month 1 + Core Events)
(201, 2, 1, 'Chronicle Editor', 'editor',
 'We pulled state filings on your cousin''s paving firm. He registered it two hours before your check cleared. Care to comment?',
 'corrupt_roads', NULL, 0),
(202, 2, 1, 'Labor Union Boss', 'union_boss',
 'Our crews finished Main Street ahead of schedule and under budget. Put the leftover cash into Eastside trade apprentices.',
 'honest_roads', NULL, 0),
(203, 2, 2, 'Community Activist', 'activist',
 'Heating pipes burst in the Eastside towers! Tenants are freezing, seniors are trapped upstairs, and landlords duck our calls.',
 NULL, NULL, 1),
(204, 2, 3, 'City Treasurer', 'treasurer',
 'Bond bids close at four. A Wall Street syndicate slid a private offer under the door with hefty fees. Take a look, or stick with local banks?',
 NULL, NULL, 0),
(205, 2, 1, 'Don Moretti', 'mob_boss',
 'Fine dinner last month, Mayor. Your inspectors keep holding up my riverfront trucks. Call them off, and we look after our friends.',
 'bought_press', 'honest_roads', 0),

-- MONTH 3 (Dock Thefts + Landlord Lawsuit / Council Budget Showdown + Casino Rezoning)
(301, 3, 1, 'Police Chief', 'police_chief',
 'Cargo thefts spiked on four piers. Dockers want night boats, and some harbor broker left cash on my desk to skip Pier Four.',
 NULL, NULL, 0),
(302, 3, 2, 'City Judge', 'judge',
 'Eastside tenants brought your landlord waiver into my court. Order the boiler repairs today, or explain yourself on the stand.',
 'slumlord_bribe', NULL, 0),
(304, 3, 2, 'Council Speaker', 'council_speaker',
 'The Council floor is deadlocked on emergency bus and clinic cash. Roll call hits in sixty seconds. What is the play?',
 'eastside_heated', 'slumlord_bribe', 1),
(303, 3, 3, 'Victor Vance', 'developer',
 'Riverside Park sits empty half the week. Push my casino rezoning through, and my partners will hold a retainer for you.',
 NULL, NULL, 0),

-- MONTH 4 (Sunshine Subpoena vs Open-Press Audit + Reservoir + Traffic)
(401, 4, 1, 'City Judge', 'judge',
 'The Chronicle filed a Sunshine petition for your sealed road contracts. My disclosure order sits on my desk.',
 'reporter_blocked', NULL, 0),
(402, 4, 1, 'City Treasurer', 'treasurer',
 'Our audit found an empty Fifth Street garage packed with old trucks. Half the Council wants a quick sale; the trade school needs space.',
 'open_press', 'reporter_blocked', 0),
(403, 4, 2, 'Community Activist', 'activist',
 'Chemical runoff hit the reservoir last night! Taps are running brown, and the plant''s lawyer wants to bury the lab sheets.',
 NULL, NULL, 1),
(404, 4, 3, 'Police Chief', 'police_chief',
 'Fifth Avenue merchants are chewing out my beat cops. Double-parked freight trucks locked downtown six blocks deep.',
 NULL, NULL, 0),

-- MONTH 5 (Clean Water / Union Wage Showdown + Sanitation Strike + Summer Harbor Festival)
(500, 5, 1, 'City Treasurer', 'treasurer',
 'The chemical plant paid its settlement, leaving fresh cash in the vault. Now a bottler wants discount South Ward water rights.',
 'clean_water', NULL, 0),
(504, 5, 1, 'Council Speaker', 'council_speaker',
 'Your apprentice program plays well in the wards. Trouble is, big builders threaten to walk off the Civic Center unless we cut wages.',
 'union_ally', 'clean_water', 0),
(501, 5, 2, 'Labor Union Boss', 'union_boss',
 'Sanitation crews blocked Broadway with garbage trucks after two men threw out their backs. Buy hydraulic lifts, or the trash piles up.',
 NULL, NULL, 1),
(502, 5, 3, 'Secretary', 'secretary',
 'Local caterers and a slick outside promoter are waiting in the lobby over the Summer Harbor Festival. He wants sole food rights on the piers.',
 NULL, NULL, 0),

-- MONTH 6 (Harbor Customs / Prosecutor Council Probe + Developer Taxes + Heatwave)
(601, 6, 1, 'Police Chief', 'police_chief',
 'Smuggling tripled once we pulled night boats off Pier Four. Federal customs agents are in my office asking who signed the order.',
 'dock_kickback', NULL, 0),
(605, 6, 1, 'Federal Prosecutor', 'prosecutor',
 'A ward aide flipped on your March budget vote. Marshals wait downstairs: send those Council files down in an hour, or they come up.',
 'council_bribed', NULL, 1),
(602, 6, 2, 'Victor Vance', 'developer',
 'Three of my downtown towers fell behind on taxes. Wipe the late penalties, and my crews keep hammering all summer.',
 NULL, NULL, 0),
(603, 6, 3, 'Community Activist', 'activist',
 'The South Ward grid is failing in this heat! Clinics need backup generators while rail-yard factories pull full power.',
 NULL, NULL, 1),
(604, 6, 1, 'Don Moretti', 'mob_boss',
 'We shook hands in February, Mayor. The Port signs warehouse leases tonight, and my people expect Pier Seven with no auction.',
 'mob_pact', NULL, 0),

-- MONTH 7 (Reservoir Lawsuit vs Casino LLC Probe + Police Audit + River Bridge)
(701, 7, 1, 'City Judge', 'judge',
 'South Ward parents sued over your sealed spring water tests. Their chemists take the witness stand Monday.',
 'water_coverup', NULL, 0),
(702, 7, 1, 'Chronicle Editor', 'editor',
 'We traced two Riverside Casino shell firms straight to your Treasurer''s post office box. We run it at dawn unless you talk.',
 'casino_approved', 'water_coverup', 0),
(703, 7, 2, 'Police Chief', 'police_chief',
 'An ethics panel wants six months of precinct overtime slips and squad car bills. Half my captains locked their filing cabinets.',
 NULL, NULL, 0),
(704, 7, 3, 'City Treasurer', 'treasurer',
 'The main river bridge failed inspection. Engineers demand fresh steel before autumn freight rigs buckle the span.',
 NULL, NULL, 0),

-- MONTH 8 (Mob Haulers Scandal vs Union School Roofs + Federal Grant Audit + State Auditors)
(801, 8, 1, 'Chronicle Editor', 'editor',
 'Our cameraman caught your cut-rate haulers dumping trash in Pine Creek marsh at 2 AM. We have clear shots of the license plates.',
 'mob_haulers', NULL, 0),
(802, 8, 1, 'Labor Union Boss', 'union_boss',
 'You backed our sanitation crews in May, and union men remember. Our roofers want to fix the leaking school roofs at cost.',
 'sanitation_settled', 'mob_haulers', 0),
(805, 8, 2, 'Federal Prosecutor', 'prosecutor',
 'Grant auditors flagged gaps in your union payroll sheets. Sign full disclosure by five, or Treasury freezes next quarter''s wire.',
 'sanitation_settled', 'mob_haulers', 1),
(803, 8, 2, 'Community Activist', 'activist',
 'Parents and teachers packed the steps with rain buckets from flooded rooms. School opens in three weeks under rotted roofs.',
 NULL, 'sanitation_settled', 0),
(804, 8, 3, 'Secretary', 'secretary',
 'State auditors just walked into the lobby. Your deputy is on line two, offering to pull the messier folders right now.',
 NULL, NULL, 1),

-- MONTH 9 (Federal Wiretap Prosecutor + Freight Hub + Flooded Subway)
(901, 9, 1, 'Federal Prosecutor', 'prosecutor',
 'Wiretaps tie your switchboard to the Pier Four leak. Accept a court monitor today, or meet the grand jury Thursday.',
 'tipped_smugglers', NULL, 1),
(902, 9, 2, 'Victor Vance', 'developer',
 'My freight outfit wants the city rail lot for a hub. Skip the air-quality hearings, and we close tonight at top dollar.',
 NULL, NULL, 0),
(903, 9, 3, 'Police Chief', 'police_chief',
 'Storm water flooded the rush-hour subway! Riders are stranded on platforms, and engineers need heavy pumps underground now.',
 NULL, NULL, 1),

-- MONTH 10 (Shredded Vouchers Prosecutor + Whistleblower Clerk + Council Speaker Budget)
(1000, 10, 1, 'Federal Prosecutor', 'prosecutor',
 'Janitors pulled shredded audit vouchers from your basement drain. I filed contempt papers, and the judge wants your answer by noon.',
 'files_shredded', NULL, 1),
(1001, 10, 2, 'Chronicle Editor', 'editor',
 'Your finance clerk is in my newsroom with copied contract memos. Page one locks in ten minutes: talk now, or we print it raw.',
 NULL, NULL, 1),
(1002, 10, 3, 'Council Speaker', 'council_speaker',
 'Two months to Election Day, Mayor. Ward bosses are leaning on me over the final budget, and our vault cushion is thin.',
 NULL, NULL, 0),
(1003, 10, 2, 'Don Moretti', 'mob_boss',
 'Funny how concrete mixers headed to your street jobs keep blowing tires. Ready to talk subcontracts? You got my number.',
 'mob_refused', NULL, 0),

-- MONTH 11 (Salvage Pumps / Pier Seven Federal Seizure + Civic Square Protests + Grand Hotel Gala)
(1100, 11, 1, 'Labor Union Boss', 'union_boss',
 'Those painted-over scrap subway pumps blew out in the freeze. Ten thousand riders are trapped underground. Your call.',
 'salvage_pumps', NULL, 1),
(1103, 11, 1, 'Federal Prosecutor', 'prosecutor',
 'Customs cracked a Moretti crate at Pier Seven under your signed lease. Hand over his dock ledgers now, or join the indictment.',
 'mob_warehouses', 'salvage_pumps', 1),
(1101, 11, 2, 'Police Chief', 'police_chief',
 'Three thousand marchers packed Civic Square with news cameras rolling. My line holds for now, Mayor, so give me clear orders.',
 NULL, NULL, 1),
(1102, 11, 3, 'Secretary', 'secretary',
 'Big contractors and ward captains packed the Grand Hotel ballroom tonight. Nearly every check arrived folded around a private favor.',
 NULL, NULL, 0),

-- MONTH 12 (Crackdown Injunction vs Union Turnout Mobilization + Debate + Election Eve)
(1201, 12, 1, 'City Judge', 'judge',
 'Civil rights lawyers filed an injunction over your Civic Square sweep. I sign my ruling at six.',
 'protest_crackdown', NULL, 0),
(1202, 12, 1, 'Labor Union Boss', 'union_boss',
 'Word spread you walked out on the Grand Hotel donors. Union halls want to run free voter shuttles all day tomorrow.',
 'clean_campaign', 'protest_crackdown', 0),
(1203, 12, 2, 'Community Activist', 'activist',
 'The debate goes live in five minutes. My neighbors are outside asking about city debt and backroom deals. What is your answer?',
 NULL, NULL, 1),
(1204, 12, 3, 'Police Chief', 'police_chief',
 'Polls open at six, Mayor. Ward bosses are already leaning on precinct captains. How many badges do you want at the school doors?',
 NULL, NULL, 0);

-- ============================================================================
-- CHOICES (3 to 4 choices per event = 152 choices across 48 events)
-- Rules enforced by SeedCheck:
-- 1. choice_id = event_id * 10 + choice_number
-- 2. Narrative wording only in choice_text (NO digits, $, %, or [Requires tags)
-- 3. Every event has at least one ungated (min_pop=0, min_res=0) non-negative reserve delta choice
-- ============================================================================

INSERT INTO choices (choice_id, event_id, choice_text, min_popularity, min_reserves, delta_popularity, delta_reserves, delta_personal, delta_heat, sets_flag, news_headline, news_body) VALUES
-- Event 101: Winter Potholes
(1011, 101, 'Hire union paving crews', 0, 40000, 10, -40000, 0, -6, 'honest_roads',
 'UNION CREWS REPAVE MAIN STREET',
 'Union crews paved Main Street before eight under an open contract. Shopkeepers cheered the fresh asphalt.'),
(1012, 101, 'Hand the deal to my cousin', 0, 0, -6, -30000, 18000, 15, 'corrupt_roads',
 'MAYOR''S COUSIN WINS PAVING DEAL',
 'State records show the Mayor''s cousin registered his paving firm two hours before cashing the city check.'),
(1013, 101, 'Patch only the worst ruts', 0, 0, -2, 4000, 0, 0, NULL,
 'CREWS PATCH MAIN STREET ON BUDGET',
 'City crews filled the deepest ruts on Main Street. Side streets will wait until spring.'),
(1014, 101, 'Split union paving with shops', 0, 15000, 5, -12000, 0, -2, 'honest_roads',
 'SHOPS SPLIT MAIN STREET PAVING',
 'Downtown merchants paid half the union paving bill to keep delivery trucks and shoppers rolling.'),

-- Event 102: Press Club Briefing
(1021, 102, 'Open the contract books', 0, 0, 8, -10000, 0, -6, 'open_press',
 'MAYOR OPENS CITY CONTRACT BOOKS',
 'Reporters left the Press Club with full invoice stacks and a pledge of weekly briefings.'),
(1022, 102, 'Host a private publishers dinner', 0, 0, 3, -25000, 14000, 14, 'bought_press',
 'PRIVATE DINNER COURTS PAPER BOSSES',
 'Newspaper owners dined with the Mayor at the Regency Club while beat reporters stood on the curb.'),
(1023, 102, 'Send a brief written memo', 0, 0, 1, 4000, 0, 0, NULL,
 'MAYOR SKIPS PRESS CLUB BREAKFAST',
 'Aides dropped a two-page memo on the podium and hurried back to City Hall with no answers.'),

-- Event 201: Paving Shell Company Exposed (Callback: corrupt_roads)
(2011, 201, 'Scrap the deal and refund cash', 0, 0, 6, -20000, -10000, -14, 'roads_cleaned',
 'MAYOR CANCELS COUSIN''S ROAD DEAL',
 'City Hall tore up the no-bid paving contract at noon. Clerks posted fresh bids by three.'),
(2012, 201, 'Hire a fixer to block records', 0, 0, -5, -10000, 16000, 14, 'reporter_blocked',
 'CITY HALL BLOCKS PAVING RECORDS',
 'A hired fixer stalled Chronicle records requests at the clerk''s window all week.'),
(2013, 201, 'Blame a clerk and black out files', 0, 0, -2, 3500, 0, 4, NULL,
 'AIDES BLAME CLERK FOR BLACKED FILES',
 'City Hall released pages inked black and promised tighter filing rules next quarter.'),

-- Event 202: Union Trades Partnership (Callback: honest_roads)
(2021, 202, 'Fund Eastside trade apprentices', 0, 25000, 10, -25000, 0, -5, 'union_ally',
 'UNION MASONS TRAIN EASTSIDE TEENS',
 'Local bricklayers hired thirty Eastside teenagers to rebuild cracked ward sidewalks this spring.'),
(2022, 202, 'Steer supply orders to donors', 0, 0, -4, 8000, 18000, 13, 'union_kickback',
 'DONORS LAND TRADE SUPPLY ORDERS',
 'Rival lumber yards questioned why city timber and cement checks went straight to campaign donors.'),
(2023, 202, 'Bank the savings in city reserves', 0, 0, 2, 5000, 0, 0, NULL,
 'ROAD SAVINGS GO TO CITY VAULT',
 'The Treasurer banked leftover Main Street paving funds straight into city reserves.'),

-- Event 203: Eastside Heating Pipes
(2031, 203, 'Send city boiler crews now', 0, 0, 10, -35000, 0, -5, 'eastside_heated',
 'CREWS RESTORE EASTSIDE TOWER HEAT',
 'City pipefitters worked all night in freezing rain. Radiators clanked back to life before seven.'),
(2032, 203, 'Sign the landlords'' repair waiver', 0, 0, -8, 10000, 16000, 14, 'slumlord_bribe',
 'EASTSIDE SHIVERS UNDER REPAIR WAIVER',
 'Tenants packed the City Hall steps once word leaked that a closed waiver halted boiler fines.'),
(2033, 203, 'Open school gyms as shelters', 0, 0, 1, 4000, 0, 0, NULL,
 'SCHOOL GYMS OPEN FOR COLD TENANTS',
 'Church volunteers lined gym floors with cots and hot coffee. Landlords kept dodging calls.'),

-- Event 204: Municipal Bond Auction
(2041, 204, 'Take the local credit union bid', 45, 0, 6, 18000, 0, -5, 'clean_bonds',
 'LOCAL CREDIT UNION WINS BOND SALE',
 'City Hall skipped Wall Street fees and locked in a lower local bond rate.'),
(2042, 204, 'Accept the Wall Street offer', 0, 0, -4, 5000, 21000, 15, 'corrupt_bonds',
 'STEEP FEES MARK CITY BOND SALE',
 'Local accountants questioned why City Hall paid heavy Wall Street commissions on routine bonds.'),
(2043, 204, 'Roll over short-term notes', 0, 0, -1, 4000, 0, 0, NULL,
 'TREASURY RENEWS SHORT-TERM NOTES',
 'Finance clerks extended expiring city notes for one more season to dodge underwriting fees.'),

-- Event 301: Riverfront Dock Thefts
(3011, 301, 'Put patrol boats on the piers', 0, 0, 9, -30000, 0, -6, 'harbor_secured',
 'HARBOR PATROLS CUT PIER THEFTS',
 'Floodlights and night police launches ran cargo thieves off the docks in forty-eight hours.'),
(3012, 301, 'Pull night patrols off Pier Four', 0, 0, -6, 0, 21000, 16, 'dock_kickback',
 'NIGHT CRUISERS VANISH AT PIER FOUR',
 'Dockworkers noticed police cruisers stopped rolling past Pier Four after midnight.'),
(3013, 301, 'Make shippers hire pier guards', 0, 0, -2, 4000, 0, 0, NULL,
 'SHIPPERS TOLD TO HIRE PIER GUARDS',
 'New port rules force warehouse owners to station private watchmen at riverfront gates.'),

-- Event 302: Emergency Housing Writ (Callback: slumlord_bribe)
(3021, 302, 'Back the tenants in court', 0, 0, 7, -20000, 0, -11, 'court_reformed',
 'JUDGE ORDERS LANDLORD BOILER FIX',
 'City Hall dropped its objections in court. Building owners must install new boilers by Friday.'),
(3022, 302, 'Tell city lawyers to stall court', 0, 0, -6, -5000, 14000, 13, 'court_obstructed',
 'CITY LAWYERS STALL BOILER HEARING',
 'Eastside families walked out of court when city attorneys asked for another delay.'),
(3023, 302, 'Move the fight to closed talks', 0, 0, -2, 3500, 0, 3, NULL,
 'BOILER FIGHT MOVED TO CLOSED TALKS',
 'The judge sent landlords and inspectors into closed mediation while daily fines keep ticking.'),

-- Event 303: Riverside Park Rezoning
(3031, 303, 'Protect the park and build paths', 0, 25000, 10, -25000, 0, -5, 'park_saved',
 'CHARTER PROTECTS RIVERSIDE PARK',
 'Families strolled lit riverfront paths once the Mayor barred builders from the park.'),
(3032, 303, 'Rezone the park for Vance''s casino', 0, 0, -9, 22000, 24000, 16, 'casino_approved',
 'CROWDS PACK CASINO PARK VOTE',
 'Residents packed the gallery as a snap vote cleared riverfront oaks for Vance''s casino.'),
(3033, 303, 'Rent a corner for weekend markets', 0, 0, -2, 5000, 0, 0, NULL,
 'WEEKEND MARKET OPENS AT RIVERSIDE',
 'Farmers rent a paved corner of Riverside Park each Saturday, bringing steady permit cash.'),
(3034, 303, 'Let arts patrons fund the bandshell', 50, 0, 5, 16000, 0, -2, 'park_saved',
 'PATRONS REBUILD RIVERSIDE BANDSHELL',
 'Local arts donors paid to restore the park stage in trade for brass nameplates.'),

-- Event 401: Sunshine Law Subpoena (Callback: reporter_blocked)
(4011, 401, 'Obey the court and release files', 0, 0, 7, 0, 0, -12, 'subpoena_complied',
 'COURT FORCES PAVING FILE RELEASE',
 'The Chronicle printed raw vendor invoices on page two once City Hall obeyed the Sunshine order.'),
(4012, 401, 'Hire outside lawyers to fight it', 0, 0, -4, -20000, 0, 13, 'subpoena_fought',
 'CITY FUNDS FIGHT COURT ORDER',
 'City Hall spent twenty thousand in public cash on outside lawyers to keep road receipts shut.'),
(4013, 401, 'File brief summaries under seal', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY FILES SEALED ROAD SUMMARIES',
 'City attorneys filed typed summaries under seal. Reporters still press for raw invoices.'),

-- Event 402: Surplus Vehicle Depot (Callback: open_press, forbidden: reporter_blocked)
(4021, 402, 'Turn the garage into a trade school', 0, 25000, 10, -25000, 0, -6, 'trade_school',
 'OLD GARAGE BECOMES TRADE SCHOOL',
 'Ward teenagers now learn welding and shop wiring inside the old Fifth Street motor pool.'),
(4022, 402, 'Sell the lot cheap to a friend', 0, 0, -5, 10000, 18000, 14, 'depot_flip',
 'CUT-RATE DEPOT SALE DRAWS HEAT',
 'Deed clerks flagged an obscure holding firm buying the Fifth Street lot far under market.'),
(4023, 402, 'Auction old trucks and lease lot', 0, 0, 3, 18000, 0, -2, NULL,
 'TRUCK AUCTION BOOSTS CITY VAULT',
 'Open bids on retired dump trucks brought fresh cash into the municipal budget.'),

-- Event 403: Reservoir Contamination
(4031, 403, 'Install filters and sue the plant', 50, 35000, 12, -32000, 0, -7, 'clean_water',
 'CITY ADDS FILTERS AND SUES PLANT',
 'Water crews bolted carbon filters in place by noon. City lawyers served the chemical plant before five.'),
(4032, 403, 'Keep the water lab report sealed', 0, 0, -8, 8000, 18000, 15, 'water_coverup',
 'FAMILIES BOIL BROWN TAP WATER',
 'South Ward kitchens reeked of sulfur all morning while City Hall locked up the lab sheets.'),
(4033, 403, 'Issue a boil notice and flush mains', 0, 0, 1, 4000, 0, 0, NULL,
 'BOIL NOTICE FOLLOWS PLANT RUNOFF',
 'Water crews opened street hydrants all weekend to flush chemical runoff from city mains.'),
(4034, 403, 'Sign a closed cleanup deal', 0, 0, -4, 4000, 10000, 8, 'water_coverup',
 'BOARD SIGNS CLOSED CLEANUP PACT',
 'Utility bosses skipped public hearings and let the chemical plant write its own cleanup schedule.'),

-- Event 404: Downtown Traffic Gridlock
(4041, 404, 'Install timed traffic signals', 0, 0, 8, -30000, 0, -4, 'smart_traffic',
 'TIMED SIGNALS CLEAR FIFTH AVENUE',
 'Commuters shaved ten minutes off the downtown crawl once crews synced Fifth Avenue lights.'),
(4042, 404, 'Sell curb passes to big fleets', 0, 0, -5, 10000, 18000, 13, 'curb_racket',
 'SHOPS PROTEST FLEET CURB PERMITS',
 'Corner grocers fumed as connected trucking fleets grabbed every yellow loading zone downtown.'),
(4043, 404, 'Stagger city office hours', 0, 0, 1, 4000, 0, 0, NULL,
 'STAGGERED HOURS EASE BRIDGE JAM',
 'City Hall shifted clerk start times by half an hour to thin out morning bridge traffic.'),

-- Event 500: Clean Water Court Settlement & Bottling Plant (Callback: clean_water)
(5001, 500, 'Replace South Ward water mains', 0, 0, 10, -15000, 0, -6, 'south_ward_parks',
 'PAYOUT FUNDS SOUTH WARD PIPES',
 'Settlement checks from the chemical plant will replace old lead mains across the South Ward.'),
(5002, 500, 'Give the bottler cheap water rights', 0, 0, -5, 12000, 20000, 15, 'aquifer_sold',
 'BOTTLER WINS DISCOUNT WATER LEASE',
 'Council members blasted cheap reservoir rates right after taxpayers bought new filters.'),
(5003, 500, 'Park the payout in city reserves', 0, 0, 2, 18000, 0, -2, NULL,
 'PLANT PAYOUT LIFTS CITY RESERVES',
 'The Treasurer banked the full reservoir settlement in the city rainy-day vault.'),

-- Event 501: Sanitation Strike
(5011, 501, 'Approve the hydraulic lifts now', 0, 0, 11, -35000, 0, -5, 'sanitation_settled',
 'TRASH CREWS WIN HYDRAULIC LIFTS',
 'Garbage trucks rolled off Broadway before supper once City Hall approved full hydraulic lifts.'),
(5012, 501, 'Bring in non-union haulers', 0, 0, -8, -20000, 20000, 15, 'mob_haulers',
 'UNMARKED TRUCKS CLEAR BROADWAY',
 'Non-union haulers cleared Broadway before noon under a no-bid emergency voucher.'),
(5013, 501, 'Pay overtime during union talks', 0, 0, 1, 4000, 0, 0, NULL,
 'TRASH PICKUPS RESUME UNDER TRUCE',
 'Drivers climbed back in their cabs for overtime pay. Union bosses return to talks Monday.'),
(5014, 501, 'Add a commercial hauling fee', 45, 0, 6, 8000, 0, -2, 'sanitation_settled',
 'COMMERCIAL FEE FUNDS TRUCK LIFTS',
 'Office towers and hotels will pay for new sanitation lifts through a small hauling fee.'),

-- Event 502: Summer Harbor Festival
(5021, 502, 'Keep it free for local vendors', 0, 0, 9, -25000, 0, -4, 'free_festival',
 'CROWDS PACK FREE HARBOR FAIR',
 'Neighborhood food carts and brass bands drew packed crowds along the piers all afternoon.'),
(5022, 502, 'Sell sole rights to one promoter', 0, 0, -6, 10000, 16000, 14, 'festival_graft',
 'FAMILIES BALK AT HIGH FAIR PRICES',
 'One promoter bought sole food rights on the piers and shut out neighborhood diners.'),
(5023, 502, 'Run a small parade on booth fees', 0, 0, -2, 6000, 0, 0, NULL,
 'HARBOR PARADE STAYS ON BUDGET',
 'Vendor booth fees covered police overtime and sweepers for a lean Sunday parade.'),

-- Event 601: Federal Customs Inquiry at the Docks (Callback: dock_kickback)
(6011, 601, 'Join the raid and restore patrols', 0, 0, 4, -20000, 0, -14, 'customs_assisted',
 'POLICE JOIN FEDERAL PIER SWEEP',
 'City launches joined customs agents to raid three sheds and put night boats back on the water.'),
(6012, 601, 'Tip off the smugglers first', 0, 0, -5, 0, 22000, 19, 'tipped_smugglers',
 'AGENTS RAID EMPTY PIER SHEDS',
 'Customs officers cut Pier Four padlocks and found swept floors and warm coffee pots.'),
(6013, 601, 'Reassign the harbor captain', 0, 0, -2, 3500, 0, 4, NULL,
 'HARBOR CAPTAIN MOVED AFTER ROW',
 'Police brass shuffled waterfront commanders and blamed radio logs for missing patrols.'),

-- Event 602: Overdue Developer Taxes
(6021, 602, 'Slap tax liens on his towers', 55, 0, 8, 32000, 0, -6, 'tax_enforced',
 'MARSHALS COLLECT TOWER BACK TAXES',
 'City marshals posted liens across three downtown towers until Vance paid up.'),
(6022, 602, 'Waive Vance''s late penalties', 0, 0, -7, -15000, 24000, 16, 'tax_amnesty_bribe',
 'VANCE GETS PRIVATE TAX WAIVER',
 'Leaked tax rolls show City Hall wiped steep penalties off three downtown towers.'),
(6023, 602, 'Set a standard payment plan', 0, 0, -1, 12000, 0, 0, NULL,
 'BUILDERS SIGN BACK-TAX PLAN',
 'Delinquent tower owners began sending monthly catch-up checks at standard interest.'),

-- Event 603: Summer Heatwave Power Grid
(6031, 603, 'Rent generators for the clinics', 0, 0, 10, -32000, 0, -4, 'grid_protected',
 'GENERATORS COOL SOUTH WARD CLINICS',
 'City crews hauled diesel generators onto clinic curbs before the afternoon heat peaked.'),
(6032, 603, 'Keep factories on full power', 0, 0, -10, 10000, 18000, 14, 'rolling_blackouts',
 'HOMES GO DARK WHILE MILLS RUN',
 'South Ward blocks baked in the dark while rail-yard floodlights blazed all night.'),
(6033, 603, 'Cut cooling in office towers', 0, 0, -2, 4000, 0, 0, NULL,
 'DOWNTOWN TOWERS DIM IN HEATWAVE',
 'City engineers ordered downtown skyscrapers to cut air cooling and save ward transformers.'),

-- Event 701: Reservoir Lawsuit Injunction (Callback: water_coverup)
(7011, 701, 'Unseal tests and open clinics', 0, 0, 8, -30000, 0, -14, 'water_remediated',
 'CITY UNSEALS TESTS, OPENS CLINICS',
 'South Ward parents got the spring water data plus free checkups at two neighborhood clinics.'),
(7012, 701, 'Pay lawyers to block chemists', 0, 0, -6, -15000, 0, 13, 'water_litigated',
 'CITY FUNDS FIGHT PARENT LAWSUIT',
 'Outside lawyers asked the judge to bar water chemists from testifying Monday.'),
(7013, 701, 'Agree to routine water checks', 0, 0, -2, 4000, 0, 3, NULL,
 'CITY AGREES TO ROUTINE WATER TESTS',
 'City lawyers accepted quarterly lab checks without admitting fault for the spring spill.'),

-- Event 702: Casino Offshore Deed Probe (Callback: casino_approved, forbidden: water_coverup)
(7021, 702, 'Freeze the casino and audit deeds', 0, 0, 6, -20000, 0, -12, 'casino_frozen',
 'MAYOR HALTS CASINO FOR DEED AUDIT',
 'Crews stopped work on the riverfront once reporters tied shell firms to the Treasurer''s box.'),
(7022, 702, 'Trade city ad buys to kill it', 0, 0, -4, -10000, 16000, 14, 'press_paid_off',
 'RIVAL PAPER EXPOSES AD-BUY OFFER',
 'Newsroom leaks exposed an offer of city ad money in exchange for killing the casino story.'),
(7023, 702, 'Stay quiet and let crews build', 0, 0, -2, 3500, 0, 4, NULL,
 'MAYOR DUCKS CASINO SHELL QUESTIONS',
 'Spokesmen told reporters the zoning board checks blueprints, not post office boxes.'),

-- Event 703: Police Overtime & Procurement Audit
(7031, 703, 'Bring in an outside inspector', 50, 0, 9, 8000, 0, -10, 'police_audited',
 'INSPECTOR CUTS POLICE OVERTIME',
 'An outside auditor slashed padded shifts across three precincts and returned unspent cash.'),
(7032, 703, 'Pad the squad car purchase bills', 0, 0, -5, -20000, 20000, 15, 'precinct_skim',
 'AUDITORS FLAG PRICEY SQUAD CARS',
 'Receipts show headquarters paid double sticker price for a batch of unmarked sedans.'),
(7033, 703, 'Cap precinct overtime in-house', 0, 0, -1, 4000, 0, 0, NULL,
 'PRECINCTS CAP MONTHLY OVERTIME',
 'Captains tightened weekly shift sheets to keep police payroll inside the summer budget.'),

-- Event 704: River Bridge Structural Retrofit
(7041, 704, 'Hire ironworkers for full rebuild', 0, 45000, 11, -42000, 0, -5, 'bridge_rebuilt',
 'IRONWORKERS REBUILD RIVER BRIDGE',
 'Steel crews riveted fresh girders under the river span before autumn freight arrived.'),
(7042, 704, 'Slap on cheap concrete patches', 0, 0, -6, -20000, 21000, 15, 'shoddy_bridge',
 'INSPECTOR WARNS OF BRIDGE PATCH',
 'A bridge engineer found fresh mortar hiding rusted steel beneath the main river span.'),
(7043, 704, 'Charge freight rigs a night toll', 0, 0, -2, 10000, 0, 0, NULL,
 'FREIGHT RIGS PAY NIGHT BRIDGE TOLL',
 'Heavy trucks now pay midnight tolls to slow deck wear and fund bridge repairs.'),
(7044, 704, 'Split steel costs with railroads', 50, 15000, 5, -10000, 0, -2, 'bridge_rebuilt',
 'RAILROADS SPLIT BRIDGE STEEL BILL',
 'Freight lines paid half the steel overhaul in trade for reserved night crossing slots.'),

-- Event 801: Midnight Wetland Dumping Scandal (Callback: mob_haulers)
(8011, 801, 'Seize the trucks and clean marsh', 0, 0, 7, -30000, 0, -12, 'marsh_cleaned',
 'POLICE SEIZE ROGUE TRASH FLEET',
 'City crews hauled trash from Pine Creek marsh while police padlocked the hauler''s yard.'),
(8012, 801, 'Settle in secret and cite drivers', 0, 0, -6, -10000, 15000, 13, 'dumping_coverup',
 'PINE CREEK DUMPING PROBE STALLS',
 'City Hall billed taxpayers for the cleanup and cited only the hired truck drivers.'),
(8013, 801, 'Fine the firm for marsh cleanup', 0, 0, -2, 4000, 0, 3, NULL,
 'CITY FINES HAULER FOR MARSH DUMP',
 'Code officers hit the trucking firm with civil fines and a thirty-day cleanup order.'),

-- Event 802: Union Volunteer School Roof Repairs (Callback: sanitation_settled, forbidden: mob_haulers)
(8021, 802, 'Hire the union roofers now', 0, 20000, 12, -20000, 0, -6, 'schools_fixed',
 'UNION CREWS SEAL SCHOOL ROOFS',
 'Teachers put away rain buckets as union roofers tarred twelve school roofs before fall.'),
(8022, 802, 'Rent temporary school trailers', 0, 0, -8, -20000, 18000, 15, 'portable_scandal',
 'PARENTS BLAST SCHOOL TRAILERS',
 'PTA parents demanded answers over pricey rental trailers parked beside leaking gyms.'),
(8023, 802, 'Pair volunteers with state grants', 0, 0, 3, 8000, 0, 0, NULL,
 'VOLUNTEERS AND GRANTS PATCH ROOFS',
 'Weekend carpenters joined district crews to seal leaky gyms before classes opened.'),

-- Event 803: School Roof Repairs Rally (Unconditional except forbidden: sanitation_settled)
(8031, 803, 'Fix every school roof before fall', 0, 0, 11, -35000, 0, -5, 'schools_fixed',
 'NEW SCHOOL ROOFS READY FOR FALL',
 'Contractors stripped rotted shingles off twelve schools days before the opening bell.'),
(8032, 803, 'Lease trailers from a donor', 0, 0, -7, -25000, 18000, 15, 'portable_scandal',
 'DONOR TRAILERS ANGER PARENTS',
 'Records show the board leased trailers from a campaign donor instead of hiring roofers.'),
(8033, 803, 'Double up rooms on state grants', 0, 0, -2, 5000, 0, 0, NULL,
 'SCHOOLS DOUBLE ROOMS FOR REPAIRS',
 'Principals combined homerooms so state grant cash could patch the worst leaks.'),

-- Event 804: Unannounced State Auditors
(8041, 804, 'Open every cabinet for auditors', 0, 0, 7, 0, 0, -10, 'audit_welcomed',
 'STATE AUDITORS PRAISE OPEN BOOKS',
 'State examiners finished in two days after clerks wheeled out every voucher box.'),
(8042, 804, 'Tell the deputy to shred folders', 0, 0, -6, -15000, -5000, -10, 'files_shredded',
 'SIX AUDIT FOLDERS VANISH IN DRAIN',
 'Clerks blamed a jammed shredder and clogged basement drain for six missing voucher folders.'),
(8043, 804, 'Show totals and ask for a month', 0, 0, -2, 3500, 0, 3, NULL,
 'CITY ASKS AUDITORS FOR EXTRA MONTH',
 'Treasury aides handed over summary totals and asked for thirty days to pull raw vouchers.'),

-- Event 901: Federal Wiretap & Receiver Motion (Callback: tipped_smugglers)
(9011, 901, 'Accept the monitor and hand logs', 0, 0, 2, -15000, 0, -15, 'monitor_accepted',
 'FEDERAL MONITOR ENTERS CITY HALL',
 'The Mayor handed switchboard logs to a court monitor to avoid a full federal takeover.'),
(9012, 901, 'Use city funds to fight wiretaps', 0, 0, -5, -25000, 0, 13, 'wiretap_fought',
 'CITY CASH FIGHTS FEDERAL WIRETAPS',
 'Defense lawyers burned twenty-five thousand in public funds trying to bury the tapes.'),
(9013, 901, 'Refer it to counsel and say nothing', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY LAWYERS TAKE OVER PIER PROBE',
 'City Hall handed grand jury requests to the law department and refused all comment.'),

-- Event 902: Automated Freight Hub Lease
(9021, 902, 'Demand clean trucks and local jobs', 55, 0, 9, 20000, 0, -5, 'green_freight',
 'FREIGHT HUB PLEDGES LOCAL JOBS',
 'Vance''s rail outfit signed a clean-air pact and saved half the yard jobs for ward residents.'),
(9022, 902, 'Skip hearings and close tonight', 0, 0, -8, 20000, 26000, 16, 'freight_bribe',
 'SNAP VOTE CLEARS DIESEL FREIGHT HUB',
 'South Ward homeowners sued after City Hall skipped air-quality hearings behind closed doors.'),
(9023, 902, 'Lease the lot for light storage', 0, 0, -2, 10000, 0, 0, NULL,
 'CITY LEASES RAIL LOT FOR STORAGE',
 'Light storage sheds brought steady rent and kept heavy diesel rigs off side streets.'),

-- Event 903: Flooded Subway Tunnels
(9031, 903, 'Buy heavy pumps and refund fares', 0, 0, 10, -35000, 0, -4, 'subway_pumped',
 'HEAVY PUMPS CLEAR FLOODED SUBWAY',
 'Heavy pumps drained the downtown loop by dawn. Token clerks handed riders free passes.'),
(9032, 903, 'Bill for new pumps, install scrap', 0, 0, -7, -20000, 20000, 15, 'salvage_pumps',
 'CREWS FIND SCRAP PUMPS IN SUBWAY',
 'Mechanics scraped blue paint off new subway pumps and uncovered junkyard serial tags.'),
(9033, 903, 'Send fire pumpers and buses', 0, 0, 1, 4000, 0, 0, NULL,
 'FIRE PUMPERS DRAIN SUBWAY STAIRS',
 'Firefighters ran hoses down subway steps while extra buses ferried wet riders downtown.'),

-- Event 1000: Shredded Vouchers Found in Basement Drain (Callback: files_shredded)
(10001, 1000, 'Fire the deputy and rebuild books', 0, 0, 5, -20000, 0, -12, 'shredding_confessed',
 'ACCOUNTANTS REBUILD SHRED VOUCHERS',
 'Outside accountants pieced wet paper strips back together once the Mayor fired the deputy.'),
(10002, 1000, 'Pay the janitor to burn the bags', 0, 0, -5, -10000, 14000, 17, 'drain_evidence_burned',
 'GRAND JURY PROBES MISSING BAGS',
 'Prosecutors subpoenaed City Hall janitors when bagged voucher scraps vanished from storage.'),
(10003, 1000, 'Send bank slips and cite boilers', 0, 0, -2, 3500, 0, 5, NULL,
 'CITY BLAMES BOILER FOR LOST FILES',
 'Clerks sent bank statements to examiners in place of ruined basement receipt boxes.'),

-- Event 1001: Disgruntled Clerk Memos at News Desk
(10011, 1001, 'Let them print and shield clerk', 50, 0, 8, 0, 0, -10, 'whistleblower_protected',
 'MAYOR BACKS WHISTLEBLOWER CLERK',
 'City Hall told the Chronicle to print the memos and shielded the clerk from firing.'),
(10012, 1001, 'Pay the clerk to drop the story', 0, 0, -5, -20000, 15000, 14, 'clerk_hushed',
 'FINANCE CLERK QUITS, LEAVES TOWN',
 'The finance clerk emptied his desk before noon and caught a train out of state.'),
(10013, 1001, 'Call them drafts and show minutes', 0, 0, -2, 3500, 0, 4, NULL,
 'MAYOR CALLS LEAKED MEMOS DRAFTS',
 'Aides stacked Council minutes on the press table to wave off contract questions.'),

-- Event 1002: Final Pre-Election Fiscal Forecast
(10021, 1002, 'Fund evening clinics and parks', 0, 35000, 12, -35000, 0, -5, 'clinics_funded',
 'FALL BUDGET OPENS WARD CLINICS',
 'Working wards won evening clinic hours and playground repairs weeks before Election Day.'),
(10022, 1002, 'Sell off city parking garages', 0, 0, -8, 20000, 24000, 16, 'parking_selloff',
 'GARAGE SALE DOUBLES METER RATES',
 'Downtown meter rates doubled Monday after City Hall sold public garages to a private group.'),
(10023, 1002, 'Freeze hiring to guard reserves', 0, 0, -2, 8000, 0, 0, NULL,
 'CITY HOLDS LINE WITH HIRING FREEZE',
 'Bond raters held the city''s credit grade once the Mayor froze hiring through December.'),

-- Event 1100: Salvage Subway Pumps Burn Out in Freeze (Callback: salvage_pumps)
(11001, 1100, 'Fly in real pumps and refund fares', 0, 0, 8, -32000, 0, -11, 'pumps_replaced',
 'AIRLIFTED PUMPS REOPEN SUBWAY',
 'Mechanics bolted factory pumps in place by noon. Clerks passed out fare vouchers to riders.'),
(11002, 1100, 'File insurance and blame crews', 0, 0, -9, 5000, 16000, 16, 'transit_insurance_scam',
 'TRANSIT UNION THREATENS WALKOUT',
 'Angry mechanics held junkyard pump tags up to cameras on the City Hall steps.'),
(11003, 1100, 'Close the loop and run shuttles', 0, 0, -2, 3500, 0, 3, NULL,
 'RIDERS PACK SHUTTLE BUSES IN COLD',
 'Commuter lines stretched two blocks in the freeze while crews swapped burnt drainage motors.'),

-- Event 1101: Civic Square Protests
(11011, 1101, 'Step on the balcony and speak', 60, 0, 10, 0, 0, -5, 'protest_calmed',
 'BALCONY SPEECH CALMS CIVIC SQUARE',
 'Marchers lowered their bullhorns as the Mayor stepped outside and pledged open rate hearings.'),
(11012, 1101, 'Order a police sweep and curfew', 0, 0, -19, -15000, 0, 13, 'protest_crackdown',
 'RIOT POLICE CLEAR CIVIC SQUARE',
 'Police lines drove protesters off the plaza under floodlights. Council members slammed the sweep.'),
(11013, 1101, 'Send a statement and wait it out', 0, 0, 1, 4000, 0, 0, NULL,
 'CIVIC SQUARE RALLY THINS AT NIGHT',
 'Marchers folded their signs before midnight once aides promised a public rate review.'),
(11014, 1101, 'Send off-duty guards to clear steps', 0, 0, -9, -8000, 8000, 9, 'protest_crackdown',
 'UNBADGED GUARDS CLEAR PLAZA STEPS',
 'News cameras caught plainclothes guards shoving marchers down side alleys without badges.'),

-- Event 1102: Grand Hotel Fundraising Gala
(11021, 1102, 'Skip the gala for a ward hall', 0, 0, 10, -15000, 0, -7, 'clean_campaign',
 'SMALL DONORS PACK WARD HALL',
 'Voters stuffed five-dollar bills in coffee cans while Grand Hotel tables sat empty.'),
(11022, 1102, 'Trade board seats for big checks', 0, 0, -6, 8000, 26000, 16, 'gala_payoffs',
 'LIMOS LINE GRAND HOTEL BALLROOM',
 'Contractors toasted inside the Grand Hotel ballroom while guards barred reporters at the door.'),
(11023, 1102, 'Give a short speech and leave', 0, 0, -2, 4000, 0, 0, NULL,
 'MAYOR SPEAKS AT GRAND HOTEL DINNER',
 'Bankers and shop owners sat through a brief, safe speech on downtown commerce.'),

-- Event 1201: Civil Rights Injunction (Callback: protest_crackdown)
(12011, 1201, 'Apologize and form a review board', 0, 0, 9, -15000, 0, -10, 'crackdown_atoned',
 'MAYOR FORMS POLICE REVIEW BOARD',
 'The judge dropped court monitors once City Hall handed crowd-control review to citizens.'),
(12012, 1201, 'Keep curfews near downtown polls', 0, 0, -7, 0, 15000, 14, 'curfew_enforced',
 'JUDGE BLASTS ELECTION-EVE CURFEWS',
 'Civil rights lawyers rushed back to court over barricades ringing downtown polling halls.'),
(12013, 1201, 'Pull barricades before polls open', 0, 0, 1, 4000, 0, 0, NULL,
 'POLICE PULL BARRICADES BEFORE VOTE',
 'Cruisers hauled wooden sawhorses off the plaza. Clerks set review hearings for January.'),

-- Event 1202: Union Turnout Mobilization (Callback: clean_campaign, forbidden: protest_crackdown)
(12021, 1202, 'Run shuttles with open monitors', 0, 0, 10, -15000, 0, -5, 'union_turnout',
 'UNION HALLS LAUNCH VOTER SHUTTLES',
 'Trade halls gassed up forty vans and signed open monitors ahead of Election Day.'),
(12022, 1202, 'Let ward bosses pass street cash', 0, 0, -4, 0, 15000, 14, 'union_street_money',
 'MONITORS SPOT WARD CASH ENVELOPES',
 'Poll watchers caught ward stewards handing cash envelopes to canvassers outside three gyms.'),
(12023, 1202, 'Thank them and keep normal buses', 0, 0, 3, 0, 0, 0, NULL,
 'TRADES COUNCIL BACKS MAYOR AT POLLS',
 'Shop stewards passed out sample ballots at factory gates before the morning whistle.'),

-- Event 1203: Televised Mayoral Debate
(12031, 1203, 'Run on my audited budget record', 55, 0, 10, 0, 0, -5, 'debate_won',
 'MAYOR PRESSES RECORD IN DEBATE',
 'Challengers stumbled on budget math while the Mayor rattled off paved streets and open books.'),
(12032, 1203, 'Smear rivals with raw rumor files', 0, 0, 4, -15000, 15000, 14, 'dirty_debate',
 'SHOUTING MATCH DERAILS FINAL DEBATE',
 'The Mayor waved unchecked folders on live TV, turning the broadcast into a shouting match.'),
(12033, 1203, 'Play it safe on talking points', 0, 0, 1, 4000, 0, 0, NULL,
 'CAUTIOUS DEBATE LEAVES RACE TIGHT',
 'Both candidates dodged tough tax questions during a quiet ninety-minute broadcast.'),

-- Event 1204: Election Eve Operations (Polling Security & Ballot Chain-of-Custody)
(12041, 1204, 'Assign citizen escorts and watchers', 0, 20000, 9, -20000, 0, -6, 'fair_election',
 'OPEN WATCHERS GUARD BALLOT COUNT',
 'Citizen monitors rode with precinct officers as sealed steel ballot boxes reached City Hall.'),
(12042, 1204, 'Post loyal captains at swing polls', 0, 0, 6, -15000, 15000, 16, 'ward_machine',
 'VOTERS REPORT PRESSURE AT POLLS',
 'Precinct captains turned away commuters without paper slips at three downtown schools.'),
(12043, 1204, 'Keep normal hours and escorts', 0, 0, 1, 4000, 0, 0, NULL,
 'BALLOTS ARRIVE WITHOUT INCIDENT',
 'Clerks reported steady lines all day. Officers delivered every sealed ballot box before nine.'),
(12044, 1204, 'Set up cider tables outside polls', 45, 0, 4, -8000, 0, 0, 'fair_election',
 'CIDER TABLES GREET EVENING VOTERS',
 'Ward volunteers poured hot cider outside school gyms for commuters walking in after five.'),

-- Event 205: Don Moretti's Waterfront Protection Offer (Month 2)
(2051, 205, 'Refuse Moretti and send inspectors', 0, 0, 7, -15000, 0, -6, 'mob_refused',
 'INSPECTORS RAID RIVERFRONT YARDS',
 'State agents marched past Moretti''s gates beside port safety inspectors before nine.'),
(2052, 205, 'Exempt his trucks from pier checks', 0, 0, -6, 15000, 16000, 14, 'mob_pact',
 'MORETTI TRUCKS SKIP PIER CHECKS',
 'Riverfront haulers cleared city permits without a single safety check on file.'),
(2053, 205, 'Keep normal checks and hang up', 0, 0, 1, 4000, 0, 0, NULL,
 'CITY KEEPS STANDARD PIER CHECKS',
 'Port inspectors stuck to normal schedules and refused special waterfront exemptions.'),
(2054, 205, 'Split pier permits with his brokers', 0, 0, -3, 8000, 11000, 9, 'mob_pact',
 'OUTSIDE BROKERS SPLIT PIER HAULING',
 'Local truckers fumed after late permit swaps handed half the docks to outside brokers.'),

-- Event 604: Don Moretti Demands Port Warehouse Leases (Callback: mob_pact)
(6041, 604, 'Scrap the deal and open bidding', 0, 0, 6, -25000, -8000, -14, 'mob_broken',
 'MAYOR SCRAPS NO-BID PIER DEAL',
 'Port commissioners threw every riverfront warehouse lease back onto open public bidding.'),
(6042, 604, 'Sign Pier Seven over to Moretti', 0, 0, -8, 10000, 16000, 16, 'mob_warehouses',
 'MORETTI GROUP WINS PIER SEVEN',
 'Rival shippers blasted City Hall for handing prime riverfront bays to an unvetted group.'),
(6043, 604, 'Stall the lease vote for review', 0, 0, -2, 3500, 0, 3, NULL,
 'PORT BOARD STALLS PIER LEASE VOTE',
 'City attorneys ordered a ninety-day legal review before signing the new pier leases.'),

-- Event 1003: Don Moretti Retaliatory Slowdown (Callback: mob_refused)
(10031, 1003, 'Put police escorts on gravel trucks', 0, 0, 8, -22000, 0, -5, 'mob_broken',
 'POLICE BREAK CONCRETE BLOCKADE',
 'Squad cars escorted union gravel trucks across town. Autumn street paving finished on time.'),
(10032, 1003, 'Give Moretti night concrete jobs', 0, 0, -6, 0, 16000, 14, 'mob_pact',
 'STALLED CONCRETE TRUCKS ROLL AGAIN',
 'Job-site flat tires stopped overnight once City Hall reshuffled midnight concrete deals.'),
(10033, 1003, 'Reroute crews to stretch asphalt', 0, 0, -1, 4000, 0, 0, NULL,
 'CREWS STRETCH ASPHALT AMID DELAYS',
 'Engineers shifted patching crews onto bus routes to work around the concrete slowdown.'),

-- Event 304: Council Speaker Emergency Budget Deadlock (Month 3, Urgent)
(3041, 304, 'Pass the bus and clinic bill', 0, 25000, 9, -25000, 0, -5, 'council_ally',
 'COUNCIL PASSES BUS AND CLINIC BILL',
 'Buses and ward clinics won fast funding once the Mayor broke the floor deadlock.'),
(3042, 304, 'Offer holdout chairmen side favors', 0, 0, -4, -10000, 16000, 12, 'council_bribed',
 'SNAP COUNCIL VOTE FLIPS DEADLOCK',
 'Three holdout ward chairmen flipped their votes minutes after a closed hallway huddle.'),
(3043, 304, 'Table the bill to guard reserves', 0, 0, -1, 5000, 0, 0, NULL,
 'COUNCIL TABLES EMERGENCY BUS BILL',
 'City Hall pushed new transit spending to summer to keep spring reserves intact.'),

-- Event 605: Federal Prosecutor Council Subpoena (Callback: council_bribed, Urgent)
(6051, 605, 'Hand over the Council files today', 0, 0, 5, -15000, 0, -13, 'prosecutor_cooperated',
 'MAYOR SENDS FILES TO PROSECUTOR',
 'Messengers delivered untouched Council memos to the courthouse before the hour ran out.'),
(6052, 605, 'Pay a fixer to bury the invoices', 0, 0, -6, -10000, 15000, 15, 'prosecutor_obstructed',
 'PROSECUTOR FLAGS MISSING WARD FILES',
 'Federal investigators demanded answers over three months of vanished Council expense slips.'),
(6053, 605, 'Have city counsel ask for a delay', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY LAWYERS SEEK SUBPOENA DELAY',
 'Outside counsel filed courtroom motions to slow down the federal records review.'),

-- Event 805: Federal Prosecutor Grant Compliance Audit (Callback: sanitation_settled, Urgent)
(8051, 805, 'Sign full disclosure for the grant', 0, 0, 7, 12000, 0, -8, 'federal_cleared',
 'CITY CLEARS FEDERAL GRANT AUDIT',
 'Clean union payroll sheets unlocked twelve thousand dollars in bonus federal transit aid.'),
(8052, 805, 'Skim a broker fee off the grant', 0, 0, -6, 8000, 18000, 14, 'grant_skimmed',
 'AUDITORS FLAG GRANT BROKER PAYOUT',
 'Federal examiners flagged a mystery consulting check wired straight out of the transit grant.'),
(8053, 805, 'Return disputed lines and close it', 0, 0, 1, 4000, 0, -2, NULL,
 'TREASURY SETTLES GRANT AUDIT',
 'City clerks returned a few disputed receipts and closed the federal review with no fine.'),

-- Event 504: Civic Center Union Wage Showdown (Callback: union_ally)
(5041, 504, 'Keep union pay and cover the gap', 0, 20000, 8, -20000, 0, -4, 'labor_champion',
 'MAYOR BACKS CIVIC CENTER CREWS',
 'City Hall covered the wage gap so carpenters and masons stayed on the Civic Center job.'),
(5042, 504, 'Cut crew wages for the builders', 0, 0, -7, 12000, 14000, 12, 'union_betrayed',
 'TRADES WALK OFF CIVIC CENTER SITE',
 'Union pickets ringed City Hall once big builders won a wage cut on the project.'),
(5043, 504, 'Split a finish bonus between them', 0, 0, 2, 3000, 0, 0, NULL,
 'CITY BROKERS CIVIC CENTER TRUCE',
 'Builders and trade halls agreed to split a finish bonus without raising city costs.'),

-- Event 1103: Pier Seven Federal Container Seizure (Callback: mob_warehouses, Urgent)
(11031, 1103, 'Turn over Moretti''s dock ledgers', 0, 0, 5, -15000, -10000, -18, 'flipped_on_mob',
 'MAYOR FLIPS IN PIER SEVEN PROBE',
 'City Hall turned over signed port manifests, and federal marshals chained Pier Seven.'),
(11032, 1103, 'Deny it and shred the office copy', 0, 0, -8, -10000, 15000, 18, 'pier_obstructed',
 'FEDERAL AGENTS RAID PORT OFFICE',
 'Prosecutors widened the Pier Seven probe after signed lease copies vanished from City Hall.'),
(11033, 1103, 'Blame the port clerk and stay mute', 0, 0, -3, 3500, 0, 5, NULL,
 'CITY HALL BLAMES PIER PAPERWORK',
 'Aides blamed clerical sign-offs while marshals padlocked two riverfront warehouse bays.');

-- ============================================================================
-- RUMORS (Hidden Corruption Heat Feedback Channel - Tiers: 20, 40, 60, 75)
-- Kept under 135 chars so every body fits cleanly in 2 lines on the broadsheet.
-- ============================================================================

INSERT INTO rumors (min_heat, headline, body) VALUES
(20, 'CLERKS QUESTION UNCHECKED CITY HALL VOUCHERS',
 'Second-floor clerks say no-bid vouchers keep clearing the Mayor''s desk after five. Nobody will put a name to it yet.'),
(40, 'CHRONICLE TRACES SHELL FIRMS TO CITY HALL',
 'Reporters pulled county filings matching three city vendors to the same downtown post office box. Tough questions await.'),
(60, 'FEDS SEIZE SIX BOXES FROM FINANCE VAULT',
 'Unmarked sedans pulled behind City Hall at dusk as federal agents carried sealed invoice cartons straight out the alley.'),
(75, 'GRAND JURY SWORN IN; FEDS WATCH THE RUNWAY',
 'Two City Hall aides took the oath behind closed doors at dawn. Hangar crews say federal marshals now log every charter.');

COMMIT;
