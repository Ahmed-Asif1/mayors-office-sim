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
 'Welcome to City Hall, Mayor. Main Street is torn up from the winter freeze, and three paving contractors are already waiting in the hall.',
 NULL, NULL, 0),
(102, 1, 2, 'Chronicle Editor', 'editor',
 'Press Club breakfast is Monday morning. Before we print the weekend preview, are you opening the city contract books or keeping them shut?',
 NULL, NULL, 0),

-- MONTH 2 (Mutually Exclusive Chains from Month 1 + Core Events)
(201, 2, 1, 'Chronicle Editor', 'editor',
 'We pulled the state business filings on your cousin''s paving firm. It was registered two hours before the city check cleared. Want to explain that?',
 'corrupt_roads', NULL, 0),
(202, 2, 1, 'Labor Union Boss', 'union_boss',
 'Our crews finished Main Street early and came in under budget. Let''s put those leftover funds into an Eastside apprentice program for the kids over there.',
 'honest_roads', NULL, 0),
(203, 2, 2, 'Community Activist', 'activist',
 'The heating pipes just burst in the Eastside towers! Half the tenants are freezing, elderly folks are stuck upstairs, and landlords stopped picking up.',
 NULL, NULL, 1),
(204, 2, 3, 'City Treasurer', 'treasurer',
 'Our bond auction closes at four. One Wall Street syndicate passed along a private offer with higher city fees. Do you want to look at it, or stick to local bids?',
 NULL, NULL, 0),
(205, 2, 1, 'Don Moretti', 'mob_boss',
 'Good dinner last month, Mayor. My trucks keep the riverfront moving, and your inspectors keep slowing them down. Ease off. We look after people who work with us.',
 'bought_press', 'honest_roads', 0),

-- MONTH 3 (Dock Thefts + Landlord Lawsuit / Council Budget Showdown + Casino Rezoning)
(301, 3, 1, 'Police Chief', 'police_chief',
 'Cargo thefts jumped on four piers this week. Dockers want night patrols. Some harbor broker even left an envelope on my desk asking us to skip Pier Four.',
 NULL, NULL, 0),
(302, 3, 2, 'City Judge', 'judge',
 'Eastside tenants brought your landlord waiver into my courtroom this morning. Order the boiler repairs today, or explain why City Hall is holding up my docket.',
 'slumlord_bribe', NULL, 0),
(304, 3, 2, 'Council Speaker', 'council_speaker',
 'The floor is tied on emergency bus and clinic funding. The clerk calls the final roll in sixty seconds. Tell me where you want this to go.',
 'eastside_heated', 'slumlord_bribe', 1),
(303, 3, 3, 'Victor Vance', 'developer',
 'Riverside Park sits empty half the week. Push the rezoning through for my casino, and my group will set aside a consulting retainer for you.',
 NULL, NULL, 0),

-- MONTH 4 (Sunshine Subpoena vs Open-Press Audit + Reservoir + Traffic)
(401, 4, 1, 'City Judge', 'judge',
 'The Chronicle filed a Sunshine Law petition for your sealed road contracts, and my disclosure order is ready to sign.',
 'reporter_blocked', NULL, 0),
(402, 4, 1, 'City Treasurer', 'treasurer',
 'Opening the books turned up an unused city garage full of retired trucks on Fifth Street. Half the council wants to sell it off, while the trade school needs shop space.',
 'open_press', 'reporter_blocked', 0),
(403, 4, 2, 'Community Activist', 'activist',
 'Chemical plant runoff hit our reservoir last night! Kitchen taps are running brown, and the plant''s lawyer is already outside trying to sit on the lab tests.',
 NULL, NULL, 1),
(404, 4, 3, 'Police Chief', 'police_chief',
 'Shop owners on Fifth Avenue are chewing out my beat cops over morning gridlock. Delivery trucks are double-parked six blocks deep and nobody can move.',
 NULL, NULL, 0),

-- MONTH 5 (Clean Water / Union Wage Showdown + Sanitation Strike + Summer Harbor Festival)
(500, 5, 1, 'City Treasurer', 'treasurer',
 'The chemical plant settled the lawsuit, so we have extra cash on hand. Before the ink even dried, a bottling company called asking for cheap South Ward water rights.',
 'clean_water', NULL, 0),
(504, 5, 1, 'Council Speaker', 'council_speaker',
 'Your apprentice program plays well in the wards, Mayor. The catch is that big builders say they''ll walk off the Civic Center unless we trim union wages.',
 'union_ally', 'clean_water', 0),
(501, 5, 2, 'Labor Union Boss', 'union_boss',
 'Sanitation crews just parked their trucks sideways across Broadway. Two men hurt their backs this week. Approve safe hydraulic lifts, or the trash sits there.',
 NULL, NULL, 1),
(502, 5, 3, 'Secretary', 'secretary',
 'The lobby is packed with caterers, brass bands, and a big promoter for the Summer Harbor Festival, and bids close at five.',
 NULL, NULL, 0),

-- MONTH 6 (Harbor Customs / Prosecutor Council Probe + Developer Taxes + Heatwave)
(601, 6, 1, 'Police Chief', 'police_chief',
 'Smuggling tripled after we pulled the night shift off Pier Four. Federal customs officers are sitting in my office right now asking who signed that order.',
 'dock_kickback', NULL, 0),
(605, 6, 1, 'Federal Prosecutor', 'prosecutor',
 'A ward aide gave a sworn statement on your March budget vote. Marshals are waiting downstairs. Either those Council files come down in an hour, or they come up.',
 'council_bribed', NULL, 1),
(602, 6, 2, 'Victor Vance', 'developer',
 'Three of my downtown buildings fell behind on property taxes. Wipe the late penalties off the books, and my crews keep building through the summer.',
 NULL, NULL, 0),
(603, 6, 3, 'Community Activist', 'activist',
 'The South Ward power grid is failing in this heat! Clinics need backup generators right now while the rail-yard factories are running full blast.',
 NULL, NULL, 1),
(604, 6, 1, 'Don Moretti', 'mob_boss',
 'We had an understanding back in February. The Port signs warehouse leases tonight. My people expect Pier Seven without an open auction.',
 'mob_pact', NULL, 0),

-- MONTH 7 (Reservoir Lawsuit vs Casino LLC Probe + Police Audit + River Bridge)
(701, 7, 1, 'City Judge', 'judge',
 'South Ward parents filed a class-action suit over those sealed spring water tests, and their chemists take the stand Monday.',
 'water_coverup', NULL, 0),
(702, 7, 1, 'Chronicle Editor', 'editor',
 'We traced two shell firms behind the Riverside Casino straight to your treasurer''s post office box. We print in the morning unless you''ve got something to say.',
 'casino_approved', 'water_coverup', 0),
(703, 7, 2, 'Police Chief', 'police_chief',
 'An ethics panel asked for six months of precinct overtime slips and vehicle receipts. A few of my captains are sweating over what''s in those drawers.',
 NULL, NULL, 0),
(704, 7, 3, 'City Treasurer', 'treasurer',
 'The main river bridge failed inspection this morning. Engineers say it needs new steel before autumn freight trucks damage the span.',
 NULL, NULL, 0),

-- MONTH 8 (Mob Haulers Scandal vs Union School Roofs + Federal Grant Audit + State Auditors)
(801, 8, 1, 'Chronicle Editor', 'editor',
 'Our photographer caught your unlicensed haulers dumping city trash in Pine Creek marsh at two in the morning. We have clear shots of the plates.',
 'mob_haulers', NULL, 0),
(802, 8, 1, 'Labor Union Boss', 'union_boss',
 'You stood by our sanitation crews back in May, and we remember that. Our roofers want to fix those leaking school roofs at cost.',
 'sanitation_settled', 'mob_haulers', 0),
(805, 8, 2, 'Federal Prosecutor', 'prosecutor',
 'Our grant auditors flagged missing backup on your union payroll sheets. Sign the full disclosure by five. Otherwise Treasury freezes next quarter''s transit wire.',
 'sanitation_settled', 'mob_haulers', 1),
(803, 8, 2, 'Community Activist', 'activist',
 'Parents and teachers are standing outside with rain buckets from flooded classrooms. School opens in three weeks and the roofs are rotting through.',
 NULL, 'sanitation_settled', 0),
(804, 8, 3, 'Secretary', 'secretary',
 'State auditors just walked into the lobby unannounced. Your deputy is on line two, offering to pull the messier folders before they head down.',
 NULL, NULL, 1),

-- MONTH 9 (Federal Wiretap Prosecutor + Freight Hub + Flooded Subway)
(901, 9, 1, 'Federal Prosecutor', 'prosecutor',
 'We''ve got switchboard wiretaps tying City Hall directly to the Pier Four leak. Take a court-appointed monitor today. The grand jury sits Thursday.',
 'tipped_smugglers', NULL, 1),
(902, 9, 2, 'Victor Vance', 'developer',
 'My freight group wants the city rail lot for a trucking hub. Skip the air-quality hearings and we''ll close tonight at top dollar.',
 NULL, NULL, 0),
(903, 9, 3, 'Police Chief', 'police_chief',
 'Storm water just flooded the subway tunnels during rush hour! Riders are stuck on the platforms and transit engineers need heavy pumps down there now.',
 NULL, NULL, 1),

-- MONTH 10 (Shredded Vouchers Prosecutor + Whistleblower Clerk + Council Speaker Budget)
(1000, 10, 1, 'Federal Prosecutor', 'prosecutor',
 'Building maintenance pulled shredded audit vouchers out of your basement drain. I''ve filed a contempt notice, and the judge expects your answer before noon.',
 'files_shredded', NULL, 1),
(1001, 10, 2, 'Chronicle Editor', 'editor',
 'A finance clerk from your office is sitting in my newsroom with copied contract memos. The Sunday front page locks in ten minutes. Talk now, or we run it as is.',
 NULL, NULL, 1),
(1002, 10, 3, 'Council Speaker', 'council_speaker',
 'Two months till Election Day, Mayor. Ward leaders are leaning on me over this final budget, and the reserve cushion is getting thin.',
 NULL, NULL, 0),
(1003, 10, 2, 'Don Moretti', 'mob_boss',
 'Funny how concrete mixers headed to your street sites keep blowing tires. Whenever you''re ready to talk concrete subcontracts, you''ve got my number.',
 'mob_refused', NULL, 0),

-- MONTH 11 (Salvage Pumps / Pier Seven Federal Seizure + Civic Square Protests + Grand Hotel Gala)
(1100, 11, 1, 'Labor Union Boss', 'union_boss',
 'Those painted-over scrap subway pumps just blew out in the freeze. Ten thousand commuters are stuck underground. What are we doing?',
 'salvage_pumps', NULL, 1),
(1103, 11, 1, 'Federal Prosecutor', 'prosecutor',
 'Customs cracked a Moretti container at Pier Seven with your signature on the lease. Hand over his dock ledgers right now, or you go on the indictment.',
 'mob_warehouses', 'salvage_pumps', 1),
(1101, 11, 2, 'Police Chief', 'police_chief',
 'Three thousand protesters just filled Civic Square and news cameras are live. My line is holding for now, but I need clear orders before someone gets hurt.',
 NULL, NULL, 1),
(1102, 11, 3, 'Secretary', 'secretary',
 'The Grand Hotel ballroom is full of major donors and ward captains, and nearly every table sent down a private request before writing checks.',
 NULL, NULL, 0),

-- MONTH 12 (Crackdown Injunction vs Union Turnout Mobilization + Debate + Election Eve)
(1201, 12, 1, 'City Judge', 'judge',
 'Civil rights attorneys filed an injunction over last month''s Civic Square sweep, and I issue my ruling at six.',
 'protest_crackdown', NULL, 0),
(1202, 12, 1, 'Labor Union Boss', 'union_boss',
 'Heard you turned down the big donors at the Grand Hotel. The union halls want to run free voter shuttles all day tomorrow.',
 'clean_campaign', 'protest_crackdown', 0),
(1203, 12, 2, 'Community Activist', 'activist',
 'The debate goes live in five minutes. Half my neighborhood is outside the studio asking about city debt and backroom deals. What are you going to tell them?',
 NULL, NULL, 1),
(1204, 12, 3, 'Police Chief', 'police_chief',
 'Polls open at six, Mayor. Precinct captains are asking how heavy a police presence you want at the school doors.',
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
 'Paving crews rolled onto Main Street before eight under an open city contract. Merchants welcomed the smooth asphalt.'),
(1012, 101, 'Give the contract to my cousin', 0, 0, -6, -30000, 18000, 15, 'corrupt_roads',
 'MAYOR''S COUSIN WINS MAIN STREET DEAL',
 'State records show the winning paving firm was registered two hours before picking up the city check.'),
(1013, 101, 'Patch only the worst spots', 0, 0, -2, 4000, 0, 0, NULL,
 'CREWS PATCH MAIN STREET ON BUDGET',
 'Public works filled the deepest ruts along Main Street. Side streets will wait until spring.'),
(1014, 101, 'Split union paving with local shops', 0, 15000, 5, -12000, 0, -2, 'honest_roads',
 'MERCHANTS SPLIT MAIN STREET PAVING',
 'Downtown shop owners covered half the union paving bill to keep delivery trucks and shoppers moving.'),

-- Event 102: Press Club Briefing
(1021, 102, 'Open the contract books', 0, 0, 8, -10000, 0, -6, 'open_press',
 'MAYOR OPENS CITY CONTRACT BOOKS',
 'Reporters left the Press Club with full invoice copies and a promise of weekly briefings.'),
(1022, 102, 'Host a private dinner for publishers', 0, 0, 3, -25000, 14000, 14, 'bought_press',
 'PRIVATE DINNER COURTS PAPER OWNERS',
 'Newspaper publishers dined with the Mayor at the Regency Club. Beat reporters waited outside on the sidewalk.'),
(1023, 102, 'Send a short written memo', 0, 0, 1, 4000, 0, 0, NULL,
 'MAYOR SKIPS PRESS CLUB BREAKFAST',
 'Aides dropped a two-page statement on the lectern and hurried back to City Hall without taking questions.'),

-- Event 201: Paving Shell Company Exposed (Callback: corrupt_roads)
(2011, 201, 'Cancel the deal and return the money', 0, 0, 6, -20000, -10000, -14, 'roads_cleaned',
 'MAYOR CANCELS COUSIN''S ROAD DEAL',
 'City Hall tore up the no-bid paving contract at noon. Fresh bids went up on the clerk''s board by three.'),
(2012, 201, 'Hire a fixer to block the records', 0, 0, -5, -10000, 16000, 14, 'reporter_blocked',
 'CITY HALL BLOCKS PAVING RECORDS',
 'A hired consultant stonewalled Chronicle records requests at the clerk''s counter all week.'),
(2013, 201, 'Pin it on a clerk and redact files', 0, 0, -2, 3500, 0, 4, NULL,
 'AIDES BLAME CLERK FOR REDACTED FILES',
 'City Hall handed out heavily blacked-out pages and promised tighter filing rules next quarter.'),

-- Event 202: Union Trades Partnership (Callback: honest_roads)
(2021, 202, 'Fund the Eastside apprentice program', 0, 25000, 10, -25000, 0, -5, 'union_ally',
 'UNION MASONS TRAIN EASTSIDE TEENS',
 'Local bricklayers took on thirty Eastside teenagers to rebuild cracked ward sidewalks this spring.'),
(2022, 202, 'Steer supply orders to campaign donors', 0, 0, -4, 8000, 18000, 13, 'union_kickback',
 'CAMPAIGN DONORS WIN TRADE ORDERS',
 'Rival lumber yards questioned why city cement and timber orders went straight to campaign backers.'),
(2023, 202, 'Keep the savings in city reserves', 0, 0, 2, 5000, 0, 0, NULL,
 'ROAD SAVINGS GO TO CITY VAULT',
 'The Treasurer deposited leftover Main Street paving funds straight into city reserves.'),

-- Event 203: Eastside Heating Pipes
(2031, 203, 'Send city boiler crews right now', 0, 0, 10, -35000, 0, -5, 'eastside_heated',
 'CREWS RESTORE EASTSIDE TOWER HEAT',
 'City pipefitters worked through the night in freezing rain. Radiators hissed back on before seven.'),
(2032, 203, 'Sign the landlords'' repair waiver', 0, 0, -8, 10000, 16000, 14, 'slumlord_bribe',
 'EASTSIDE SHIVERS AFTER REPAIR WAIVER',
 'Tenants gathered on the City Hall steps once word spread that a closed waiver paused boiler fines.'),
(2033, 203, 'Open school gyms as warming shelters', 0, 0, 1, 4000, 0, 0, NULL,
 'SCHOOL GYMS OPEN FOR COLD TENANTS',
 'Church volunteers set up canvas cots and hot coffee. Landlords still refused to return calls.'),

-- Event 204: Municipal Bond Auction
(2041, 204, 'Take the local credit union offer', 45, 0, 6, 18000, 0, -5, 'clean_bonds',
 'LOCAL CREDIT UNION WINS BOND SALE',
 'City Hall skipped Wall Street commissions and locked in a lower local bond rate.'),
(2042, 204, 'Accept the Wall Street offer', 0, 0, -4, 5000, 21000, 15, 'corrupt_bonds',
 'HIGH FEES MARK CITY BOND SALE',
 'Local accountants questioned why City Hall paid steep Wall Street fees on routine municipal debt.'),
(2043, 204, 'Renew the short-term loans for now', 0, 0, -1, 4000, 0, 0, NULL,
 'TREASURY RENEWS SHORT-TERM LOANS',
 'Finance clerks extended expiring city notes for another season to avoid fresh underwriting costs.'),

-- Event 301: Riverfront Dock Thefts
(3011, 301, 'Put patrol boats on the piers', 0, 0, 9, -30000, 0, -6, 'harbor_secured',
 'HARBOR PATROLS CUT PIER THEFTS',
 'New floodlights and night police launches pushed cargo thieves off the docks within two days.'),
(3012, 301, 'Pull patrols off Pier Four', 0, 0, -6, 0, 21000, 16, 'dock_kickback',
 'NIGHT CRUISERS VANISH FROM PIER FOUR',
 'Dockworkers reported that police cruisers stopped passing Pier Four after midnight.'),
(3013, 301, 'Make warehouse owners hire guards', 0, 0, -2, 4000, 0, 0, NULL,
 'SHIPPERS TOLD TO HIRE PIER GUARDS',
 'Updated port rules require warehouse owners to post private watchmen at riverfront gates.'),

-- Event 302: Emergency Housing Writ (Callback: slumlord_bribe)
(3021, 302, 'Back the tenants in court', 0, 0, 7, -20000, 0, -11, 'court_reformed',
 'JUDGE ORDERS LANDLORD BOILER FIX',
 'City Hall dropped its objections in court. Building owners must install new boilers by Friday.'),
(3022, 302, 'Tell city lawyers to stall the hearing', 0, 0, -6, -5000, 14000, 13, 'court_obstructed',
 'CITY LAWYERS STALL HEATING HEARING',
 'Eastside families walked out of the courtroom when city attorneys asked for another postponement.'),
(3023, 302, 'Send the dispute to closed talks', 0, 0, -2, 3500, 0, 3, NULL,
 'BOILER DISPUTE MOVED TO CLOSED TALKS',
 'The judge pushed landlords and housing inspectors into private mediation. Daily fines remain active.'),

-- Event 303: Riverside Park Rezoning
(3031, 303, 'Protect the park and add paths', 0, 25000, 10, -25000, 0, -5, 'park_saved',
 'CHARTER PROTECTS RIVERSIDE PARK',
 'Families walked freshly lit riverfront trails once the Mayor locked the park against builders.'),
(3032, 303, 'Rezone the park for Vance''s casino', 0, 0, -9, 22000, 24000, 16, 'casino_approved',
 'PROTESTERS PACK CASINO PARK VOTE',
 'Residents filled the gallery at City Hall as a rapid vote cleared riverfront oaks for Vance''s project.'),
(3033, 303, 'Rent one corner for weekend markets', 0, 0, -2, 5000, 0, 0, NULL,
 'WEEKEND MARKET OPENS AT RIVERSIDE',
 'Truck farmers now rent a paved corner of the park every Saturday, bringing steady permit fees.'),
(3034, 303, 'Let arts donors fund the bandshell', 50, 0, 5, 16000, 0, -2, 'park_saved',
 'DONORS REBUILD RIVERSIDE BANDSHELL',
 'Local arts patrons paid to restore the park stage in exchange for brass donor plaques.'),

-- Event 401: Sunshine Law Subpoena (Callback: reporter_blocked)
(4011, 401, 'Obey the court and release the files', 0, 0, 7, 0, 0, -12, 'subpoena_complied',
 'COURT FORCES PAVING FILE RELEASE',
 'The Chronicle printed full vendor invoices on page two once City Hall complied with the Sunshine order.'),
(4012, 401, 'Hire outside lawyers to fight it', 0, 0, -4, -20000, 0, 13, 'subpoena_fought',
 'CITY SPENDS PUBLIC FUNDS FIGHTING ORDER',
 'City Hall paid outside attorneys twenty thousand dollars to keep paving receipts sealed.'),
(4013, 401, 'Submit brief summaries under seal', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY FILES SEALED PAVING SUMMARIES',
 'City attorneys turned in typed summaries under seal. Reporters are still pressing for raw invoices.'),

-- Event 402: Surplus Vehicle Depot (Callback: open_press, forbidden: reporter_blocked)
(4021, 402, 'Convert the garage into a trade school', 0, 25000, 10, -25000, 0, -6, 'trade_school',
 'FIFTH STREET GARAGE BECOMES TRADE SCHOOL',
 'Neighborhood teenagers are learning welding and shop wiring inside the old city motor pool.'),
(4022, 402, 'Sell the lot cheap to a private buyer', 0, 0, -5, 10000, 18000, 14, 'depot_flip',
 'LOW-PRICE DEPOT SALE DRAWS QUESTIONS',
 'Deed clerks noticed an obscure holding firm bought the Fifth Street lot far below market value.'),
(4023, 402, 'Auction the old trucks and lease the lot', 0, 0, 3, 18000, 0, -2, NULL,
 'TRUCK AUCTION ADDS TO CITY RESERVES',
 'Open bidding on retired dump trucks brought fresh cash into the municipal budget.'),

-- Event 403: Reservoir Contamination
(4031, 403, 'Install filters and sue the plant', 50, 35000, 12, -32000, 0, -7, 'clean_water',
 'CITY ADDS FILTERS AND SUES PLANT',
 'Water crews bolted carbon filters in place by afternoon. City lawyers served the chemical plant before five.'),
(4032, 403, 'Keep the lab report sealed', 0, 0, -8, 8000, 18000, 15, 'water_coverup',
 'FAMILIES BOIL BROWN TAP WATER',
 'South Ward kitchens smelled of sulfur all morning. City Hall kept the water lab sheets locked up.'),
(4033, 403, 'Issue a boil notice and flush mains', 0, 0, 1, 4000, 0, 0, NULL,
 'BOIL NOTICE ISSUED AFTER PLANT RUNOFF',
 'Water crews cranked open street hydrants all weekend to flush chemical runoff from the mains.'),
(4034, 403, 'Sign a private cleanup deal', 0, 0, -4, 4000, 10000, 8, 'water_coverup',
 'BOARD SIGNS CLOSED PLANT CLEANUP PACT',
 'Utility commissioners skipped public hearings and let the chemical plant write its own cleanup schedule.'),

-- Event 404: Downtown Traffic Gridlock
(4041, 404, 'Install timed traffic signals', 0, 0, 8, -30000, 0, -4, 'smart_traffic',
 'TIMED SIGNALS CLEAR FIFTH AVENUE',
 'Morning commuters cut ten minutes off the downtown crawl once crews synced Fifth Avenue lights.'),
(4042, 404, 'Sell reserved curb passes to big fleets', 0, 0, -5, 10000, 18000, 13, 'curb_racket',
 'SMALL SHOPS PROTEST CURB PERMITS',
 'Local grocers complained that connected trucking fleets took every yellow loading zone downtown.'),
(4043, 404, 'Stagger city office hours', 0, 0, 1, 4000, 0, 0, NULL,
 'STAGGERED HOURS EASE BRIDGE TRAFFIC',
 'City Hall shifted clerk arrival times by thirty minutes to thin out morning bridge traffic.'),

-- Event 500: Clean Water Court Settlement & Bottling Plant (Callback: clean_water)
(5001, 500, 'Replace South Ward pipes and fountains', 0, 0, 10, -15000, 0, -6, 'south_ward_parks',
 'SETTLEMENT FUNDS SOUTH WARD PIPES',
 'Payout checks from the chemical plant lawsuit will replace old lead mains across the South Ward.'),
(5002, 500, 'Grant the bottler discount water rights', 0, 0, -5, 12000, 20000, 15, 'aquifer_sold',
 'BOTTLER GETS DISCOUNT WATER LEASE',
 'Council members questioned cheap reservoir rates right after taxpayers paid for new filters.'),
(5003, 500, 'Put the settlement in city reserves', 0, 0, 2, 18000, 0, -2, NULL,
 'PLANT PAYOUT BOOSTS CITY RESERVES',
 'The Treasurer placed the entire reservoir settlement into the city rainy-day fund.'),

-- Event 501: Sanitation Strike
(5011, 501, 'Buy the hydraulic lifts now', 0, 0, 11, -35000, 0, -5, 'sanitation_settled',
 'TRASH CREWS WIN HYDRAULIC LIFTS',
 'Garbage trucks rolled off Broadway before supper. City Hall approved the new hydraulic lifts in full.'),
(5012, 501, 'Bring in non-union haulers', 0, 0, -8, -20000, 20000, 15, 'mob_haulers',
 'UNMARKED TRUCKS CLEAR BROADWAY',
 'Private non-union haulers cleared Broadway before noon under a no-bid emergency voucher.'),
(5013, 501, 'Pay overtime while talks continue', 0, 0, 1, 4000, 0, 0, NULL,
 'TRASH PICKUPS RESUME UNDER TRUCE',
 'Drivers climbed back into their cabs for overtime pay. Union leaders return to the table Monday.'),
(5014, 501, 'Add a commercial hauling fee', 45, 0, 6, 8000, 0, -2, 'sanitation_settled',
 'COMMERCIAL FEE FUNDS TRUCK LIFTS',
 'Office towers and hotels will cover new sanitation lifts through a small hauling surcharge.'),

-- Event 502: Summer Harbor Festival
(5021, 502, 'Keep it free for local vendors', 0, 0, 9, -25000, 0, -4, 'free_festival',
 'CROWDS PACK FREE HARBOR FAIR',
 'Neighborhood food carts and brass bands drew large crowds along the piers all afternoon.'),
(5022, 502, 'Sell exclusive rights to one promoter', 0, 0, -6, 10000, 16000, 14, 'festival_graft',
 'FAMILIES BALK AT HIGH FAIR PRICES',
 'Local diners were shut out once a single promoter bought exclusive food rights along the piers.'),
(5023, 502, 'Run a modest parade on booth fees', 0, 0, -2, 6000, 0, 0, NULL,
 'HARBOR PARADE STAYS ON BUDGET',
 'Vendor permits covered police overtime and street sweepers for a low-key Sunday march.'),

-- Event 601: Federal Customs Inquiry at the Docks (Callback: dock_kickback)
(6011, 601, 'Join the federal sweep and restore patrols', 0, 0, 4, -20000, 0, -14, 'customs_assisted',
 'POLICE JOIN FEDERAL PIER SWEEP',
 'City launches joined customs agents to raid three sheds and restore night dock patrols.'),
(6012, 601, 'Warn the smugglers before the raid', 0, 0, -5, 0, 22000, 19, 'tipped_smugglers',
 'AGENTS RAID EMPTY PIER WAREHOUSES',
 'Customs officers cut padlocks at Pier Four and found nothing but swept floors and warm coffee.'),
(6013, 601, 'Reassign the harbor captain', 0, 0, -2, 3500, 0, 4, NULL,
 'HARBOR CAPTAIN MOVED AFTER PIER ROW',
 'Police brass shifted waterfront supervisors and blamed mixed radio logs for the missing patrols.'),

-- Event 602: Overdue Developer Taxes
(6021, 602, 'Put liens on his buildings', 55, 0, 8, 32000, 0, -6, 'tax_enforced',
 'MARSHALS COLLECT OVERDUE TOWER TAXES',
 'City marshals posted tax liens across three downtown towers until Vance settled the bill.'),
(6022, 602, 'Waive Vance''s late penalties', 0, 0, -7, -15000, 24000, 16, 'tax_amnesty_bribe',
 'VANCE RECEIVES PRIVATE TAX WAIVER',
 'Leaked tax rolls show City Hall erased steep penalties for three major downtown buildings.'),
(6023, 602, 'Put him on a standard payment plan', 0, 0, -1, 12000, 0, 0, NULL,
 'BUILDERS SIGN BACK-TAX PAYMENT PLAN',
 'Delinquent tower owners began sending monthly catch-up checks with standard interest.'),

-- Event 603: Summer Heatwave Power Grid
(6031, 603, 'Rent generators for the clinics', 0, 0, 10, -32000, 0, -4, 'grid_protected',
 'GENERATORS COOL SOUTH WARD CLINICS',
 'Public works hauled diesel generators onto clinic sidewalks before afternoon heat peaked.'),
(6032, 603, 'Keep the factories on full power', 0, 0, -10, 10000, 18000, 14, 'rolling_blackouts',
 'HOMES LOSE POWER WHILE FACTORIES RUN',
 'South Ward blocks sat dark in the heat. Down by the rail yard, industrial floodlights never flickered.'),
(6033, 603, 'Cut air conditioning in office towers', 0, 0, -2, 4000, 0, 0, NULL,
 'DOWNTOWN TOWERS DIM IN HEATWAVE',
 'City engineers ordered downtown office skyscrapers to cut cooling to protect ward transformers.'),

-- Event 701: Reservoir Lawsuit Injunction (Callback: water_coverup)
(7011, 701, 'Release the tests and fund clinics', 0, 0, 8, -30000, 0, -14, 'water_remediated',
 'CITY UNSEALS TESTS, OPENS CLINICS',
 'South Ward parents received spring water data along with free screenings at two clinics.'),
(7012, 701, 'Hire lawyers to block the chemists', 0, 0, -6, -15000, 0, 13, 'water_litigated',
 'CITY FUNDS FIGHT PARENT LAWSUIT',
 'Outside city lawyers asked the bench to bar water chemists from testifying Monday.'),
(7013, 701, 'Agree to routine water testing', 0, 0, -2, 4000, 0, 3, NULL,
 'CITY AGREES TO QUARTERLY WATER CHECKS',
 'City lawyers accepted quarterly lab tests without admitting fault for the spring runoff.'),

-- Event 702: Casino Offshore Deed Probe (Callback: casino_approved, forbidden: water_coverup)
(7021, 702, 'Halt the casino and audit the deeds', 0, 0, 6, -20000, 0, -12, 'casino_frozen',
 'MAYOR HALTS CASINO FOR DEED AUDIT',
 'Work stopped along the riverfront once reporters linked shell owners to the Treasurer''s post office box.'),
(7022, 702, 'Offer city ad contracts to spike it', 0, 0, -4, -10000, 16000, 14, 'press_paid_off',
 'RIVAL PAPER REPORTS AD-MONEY OFFER',
 'Newsroom leaks detailed an offer to steer city ad spending in return for dropping the story.'),
(7023, 702, 'Decline comment and let work continue', 0, 0, -2, 3500, 0, 4, NULL,
 'MAYOR DECLINES CASINO SHELL QUESTIONS',
 'Spokesmen told reporters the zoning board inspects blueprints, not post office boxes.'),

-- Event 703: Police Overtime & Procurement Audit
(7031, 703, 'Bring in an outside inspector', 50, 0, 9, 8000, 0, -10, 'police_audited',
 'INSPECTOR CLEANS UP POLICE OVERTIME',
 'An outside auditor cut padded overtime shifts across three precincts and returned unspent pay.'),
(7032, 703, 'Pad the squad car purchase bills', 0, 0, -5, -20000, 20000, 15, 'precinct_skim',
 'AUDITORS FLAG OVERPRICED SQUAD CARS',
 'Receipts showed headquarters paid nearly double sticker price for a batch of unmarked sedans.'),
(7033, 703, 'Cap precinct overtime in-house', 0, 0, -1, 4000, 0, 0, NULL,
 'PRECINCTS CAP MONTHLY OVERTIME',
 'Captains tightened weekly shift rosters to keep police payroll inside the summer budget.'),

-- Event 704: River Bridge Structural Retrofit
(7041, 704, 'Hire ironworkers for a full overhaul', 0, 45000, 11, -42000, 0, -5, 'bridge_rebuilt',
 'IRONWORKERS REBUILD MAIN RIVER BRIDGE',
 'Steel crews riveted fresh girders beneath the main river span before autumn freight arrived.'),
(7042, 704, 'Use cheap concrete patches', 0, 0, -6, -20000, 21000, 15, 'shoddy_bridge',
 'ENGINEER WARNS OF CHEAP BRIDGE PATCH',
 'An inspector reported that fresh mortar was hiding rusted steel under the main river span.'),
(7043, 704, 'Charge freight trucks a night toll', 0, 0, -2, 10000, 0, 0, NULL,
 'FREIGHT TRUCKS PAY NIGHT BRIDGE TOLL',
 'Heavy rigs now pay midnight crossing fees to slow deck wear and fund bridge maintenance.'),
(7044, 704, 'Split the steel cost with railroads', 50, 15000, 5, -10000, 0, -2, 'bridge_rebuilt',
 'RAILROADS SPLIT BRIDGE STEEL BILL',
 'Freight lines agreed to pay half the overhaul in exchange for reserved night crossing windows.'),

-- Event 801: Midnight Wetland Dumping Scandal (Callback: mob_haulers)
(8011, 801, 'Impound the trucks and clean the marsh', 0, 0, 7, -30000, 0, -12, 'marsh_cleaned',
 'POLICE SEIZE UNLICENSED TRASH FLEET',
 'City crews pulled garbage from Pine Creek marsh. Police padlocked the hauler''s yard before five.'),
(8012, 801, 'Settle privately and cite the drivers', 0, 0, -6, -10000, 15000, 13, 'dumping_coverup',
 'PINE CREEK DUMPING PROBE STALLS',
 'City Hall paid cleanup costs out of public funds and cited only the hired drivers.'),
(8013, 801, 'Fine the company for marsh cleanup', 0, 0, -2, 4000, 0, 3, NULL,
 'CITY FINES HAULER OVER MARSH TRASH',
 'Code officers handed the trucking firm civil fines and a thirty-day cleanup deadline.'),

-- Event 802: Union Volunteer School Roof Repairs (Callback: sanitation_settled, forbidden: mob_haulers)
(8021, 802, 'Hire the union roofers now', 0, 20000, 12, -20000, 0, -6, 'schools_fixed',
 'UNION CREWS SEAL SCHOOL ROOFS',
 'Teachers put away hallway buckets as union roofers laid fresh tar across twelve schools.'),
(8022, 802, 'Rent temporary classroom trailers', 0, 0, -8, -20000, 18000, 15, 'portable_scandal',
 'PARENTS OBJECT TO SCHOOL TRAILERS',
 'PTA groups demanded answers over pricey rented trailers left sitting beside leaking gyms.'),
(8023, 802, 'Pair volunteers with state grant funds', 0, 0, 3, 8000, 0, 0, NULL,
 'VOLUNTEERS AND GRANTS PATCH SCHOOLS',
 'Weekend carpenters worked with district crews to seal leaky gym roofs before classes opened.'),

-- Event 803: School Roof Repairs Rally (Unconditional except forbidden: sanitation_settled)
(8031, 803, 'Repair every school roof before fall', 0, 0, 11, -35000, 0, -5, 'schools_fixed',
 'NEW SCHOOL ROOFS READY FOR FALL',
 'Contractors stripped rotted shingles off twelve schools days before fall classes began.'),
(8032, 803, 'Lease classroom trailers from a donor', 0, 0, -7, -25000, 18000, 15, 'portable_scandal',
 'PRICEY TRAILERS ANGER SCHOOL PARENTS',
 'Records showed the board leased trailers from a campaign donor rather than hiring local roofers.'),
(8033, 803, 'Combine rooms and use state grants', 0, 0, -2, 5000, 0, 0, NULL,
 'SCHOOLS COMBINE ROOMS FOR REPAIRS',
 'Principals doubled up homerooms so state grants could patch the worst main-building leaks.'),

-- Event 804: Unannounced State Auditors
(8041, 804, 'Open every cabinet for the auditors', 0, 0, 7, 0, 0, -10, 'audit_welcomed',
 'STATE AUDITORS PRAISE OPEN BOOKS',
 'State examiners wrapped their review in two days. Clerks wheeled out every voucher box without delay.'),
(8042, 804, 'Have the deputy shred the folders', 0, 0, -6, -15000, -5000, -10, 'files_shredded',
 'SIX AUDIT FOLDERS VANISH IN BASEMENT',
 'Clerks blamed a jammed shredder and clogged basement drain for the loss of six voucher folders.'),
(8043, 804, 'Hand over totals and ask for a month', 0, 0, -2, 3500, 0, 3, NULL,
 'CITY ASKS AUDITORS FOR EXTRA MONTH',
 'Treasury aides gave inspectors summary sheets and asked for thirty days to pull raw vouchers.'),

-- Event 901: Federal Wiretap & Receiver Motion (Callback: tipped_smugglers)
(9011, 901, 'Accept the monitor and turn over logs', 0, 0, 2, -15000, 0, -15, 'monitor_accepted',
 'FEDERAL MONITOR MOVES INTO CITY HALL',
 'The Mayor turned over switchboard logs to a court monitor to avoid a full federal takeover.'),
(9012, 901, 'Spend city funds fighting the wiretaps', 0, 0, -5, -25000, 0, 13, 'wiretap_fought',
 'CITY FUNDS USED TO FIGHT WIRETAPS',
 'Defense attorneys spent twenty-five thousand in public money trying to keep tapes out of court.'),
(9013, 901, 'Refer it to city counsel and say nothing', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY ATTORNEY TAKES OVER PIER PROBE',
 'City Hall referred all grand jury inquiries to the law department. Aides declined comment.'),

-- Event 902: Automated Freight Hub Lease
(9021, 902, 'Require clean trucks and local jobs', 55, 0, 9, 20000, 0, -5, 'green_freight',
 'FREIGHT HUB PLEDGES NEIGHBORHOOD JOBS',
 'Vance''s rail group signed a clean-air pact and reserved half the yard jobs for local residents.'),
(9022, 902, 'Skip the hearings and close tonight', 0, 0, -8, 20000, 26000, 16, 'freight_bribe',
 'LATE VOTE CLEARS DIESEL FREIGHT HUB',
 'South Ward homeowners filed suit over City Hall waiving air-quality hearings behind closed doors.'),
(9023, 902, 'Lease the lot for light storage', 0, 0, -2, 10000, 0, 0, NULL,
 'CITY LEASES RAIL LOT FOR STORAGE',
 'City Hall took steady rent from light storage sheds, keeping heavy diesel rigs off side streets.'),

-- Event 903: Flooded Subway Tunnels
(9031, 903, 'Buy heavy pumps and refund riders', 0, 0, 10, -35000, 0, -4, 'subway_pumped',
 'HEAVY PUMPS CLEAR FLOODED SUBWAY',
 'Industrial pumps drained the downtown loop by morning. Token booths handed riders free passes.'),
(9032, 903, 'Bill for new pumps, install scrap ones', 0, 0, -7, -20000, 20000, 15, 'salvage_pumps',
 'MECHANICS FIND JUNK PUMPS IN SUBWAY',
 'Transit crews scraped blue paint off new pumps and found scrapyard serial tags underneath.'),
(9033, 903, 'Send fire pumpers and run shuttles', 0, 0, 1, 4000, 0, 0, NULL,
 'FIRE PUMPERS DRAIN SUBWAY STAIRS',
 'Firefighters ran hoses down subway entrances. Extra city buses ferried damp commuters downtown.'),

-- Event 1000: Shredded Vouchers Found in Basement Drain (Callback: files_shredded)
(10001, 1000, 'Fire the deputy and rebuild ledgers', 0, 0, 5, -20000, 0, -12, 'shredding_confessed',
 'ACCOUNTANTS REBUILD PULPED VOUCHERS',
 'Outside accountants pieced wet paper strips back together once City Hall dismissed the deputy.'),
(10002, 1000, 'Pay the janitor to burn the bags', 0, 0, -5, -10000, 14000, 17, 'drain_evidence_burned',
 'GRAND JURY PROBES MISSING PAPER BAGS',
 'Prosecutors summoned City Hall janitors when bagged voucher scraps disappeared from storage.'),
(10003, 1000, 'Send bank slips and cite boiler trouble', 0, 0, -2, 3500, 0, 5, NULL,
 'CITY CITES BOILER TROUBLE FOR RECEIPTS',
 'Clerks delivered bank statements to examiners in place of ruined basement receipt boxes.'),

-- Event 1001: Disgruntled Clerk Memos at News Desk
(10011, 1001, 'Let them print and protect the clerk', 50, 0, 8, 0, 0, -10, 'whistleblower_protected',
 'MAYOR BACKS WHISTLEBLOWER CLERK',
 'City Hall told the Chronicle to print the memos and set up protections for honest clerks.'),
(10012, 1001, 'Pay the clerk to drop it', 0, 0, -5, -20000, 15000, 14, 'clerk_hushed',
 'FINANCE CLERK QUITS AND LEAVES TOWN',
 'The finance clerk cleared out his desk before noon and caught a train out of state.'),
(10013, 1001, 'Call them rough drafts and show minutes', 0, 0, -2, 3500, 0, 4, NULL,
 'MAYOR CALLS LEAKED MEMOS ROUGH DRAFTS',
 'Aides stacked approved Council minutes on the press table to wave off contract questions.'),

-- Event 1002: Final Pre-Election Fiscal Forecast
(10021, 1002, 'Fund ward clinics and parks', 0, 35000, 12, -35000, 0, -5, 'clinics_funded',
 'FALL BUDGET OPENS EVENING WARD CLINICS',
 'Working wards gained evening clinic hours and playground repairs weeks before Election Day.'),
(10022, 1002, 'Sell the city parking lots', 0, 0, -8, 20000, 24000, 16, 'parking_selloff',
 'PARKING LOT SALE DOUBLES METER RATES',
 'Downtown meter rates doubled Monday. City Hall sold public garages to a private holding group.'),
(10023, 1002, 'Freeze hiring and protect reserves', 0, 0, -2, 8000, 0, 0, NULL,
 'TREASURY HOLDS LINE WITH HIRING FREEZE',
 'Bond raters kept the city''s credit grade intact once the Mayor froze hiring through December.'),

-- Event 1100: Salvage Subway Pumps Burn Out in Freeze (Callback: salvage_pumps)
(11001, 1100, 'Fly in real pumps and refund riders', 0, 0, 8, -32000, 0, -11, 'pumps_replaced',
 'AIRLIFTED PUMPS REOPEN FROZEN SUBWAY',
 'Mechanics bolted factory pumps in place by noon. Clerks handed stranded riders fare vouchers.'),
(11002, 1100, 'File an insurance claim and fault crews', 0, 0, -9, 5000, 16000, 16, 'transit_insurance_scam',
 'TRANSIT UNION THREATENS CITY WALKOUT',
 'Mechanics held scrapyard pump tags up to cameras on the steps of City Hall.'),
(11003, 1100, 'Shut the loop and run shuttle buses', 0, 0, -2, 3500, 0, 3, NULL,
 'COMMUTERS PACK SHUTTLE BUSES IN COLD',
 'Lines stretched two blocks in the cold. Crews worked underground to swap burnt drainage motors.'),

-- Event 1101: Civic Square Protests
(11011, 1101, 'Go out on the balcony and address them', 60, 0, 10, 0, 0, -5, 'protest_calmed',
 'BALCONY SPEECH CALMS CIVIC SQUARE',
 'Marchers lowered their bullhorns. The Mayor stepped outside and promised open utility hearings.'),
(11012, 1101, 'Order a police sweep and curfew', 0, 0, -19, -15000, 0, 13, 'protest_crackdown',
 'RIOT POLICE CLEAR CIVIC SQUARE',
 'Police lines pushed protesters off the plaza under floodlights. Several Council members condemned the sweep.'),
(11013, 1101, 'Issue a statement and wait it out', 0, 0, 1, 4000, 0, 0, NULL,
 'CIVIC SQUARE RALLY THINS AT MIDNIGHT',
 'Most marchers folded their signs and went home once aides promised a public rate review.'),
(11014, 1101, 'Use off-duty guards to clear the steps', 0, 0, -9, -8000, 8000, 9, 'protest_crackdown',
 'UNBADGED GUARDS CLEAR PLAZA STEPS',
 'Cameras filmed plainclothes guards shoving marchers down side alleys without badges.'),

-- Event 1102: Grand Hotel Fundraising Gala
(11021, 1102, 'Skip the gala for a small-donor hall', 0, 0, 10, -15000, 0, -7, 'clean_campaign',
 'SMALL DONORS PACK NEIGHBORHOOD HALL',
 'Voters dropped five-dollar bills in coffee cans. The Mayor left the Grand Hotel tables empty.'),
(11022, 1102, 'Promise city board seats to big donors', 0, 0, -6, 8000, 26000, 16, 'gala_payoffs',
 'LIMOS LINE GRAND HOTEL BALLROOM',
 'Contractors toasted inside the Grand Hotel ballroom. Reporters outside were refused the guest list.'),
(11023, 1102, 'Give a standard speech and leave early', 0, 0, -2, 4000, 0, 0, NULL,
 'MAYOR SPEAKS AT GRAND HOTEL DINNER',
 'Bankers and shopkeepers sat through a brief, cautious speech on downtown commerce.'),

-- Event 1201: Civil Rights Injunction (Callback: protest_crackdown)
(12011, 1201, 'Apologize and form a review board', 0, 0, 9, -15000, 0, -10, 'crackdown_atoned',
 'MAYOR FORMS POLICE REVIEW BOARD',
 'The judge dropped court monitors once City Hall handed crowd-control review to citizens.'),
(12012, 1201, 'Keep curfews near downtown polls', 0, 0, -7, 0, 15000, 14, 'curfew_enforced',
 'JUDGE CRITICIZES ELECTION-EVE CURFEWS',
 'Civil rights lawyers returned to court over barricades left outside downtown polling halls.'),
(12013, 1201, 'Remove the barricades before polls open', 0, 0, 1, 4000, 0, 0, NULL,
 'POLICE PULL BARRICADES BEFORE VOTE',
 'Cruisers hauled wooden sawhorses off the plaza. Clerks scheduled review hearings for January.'),

-- Event 1202: Union Turnout Mobilization (Callback: clean_campaign, forbidden: protest_crackdown)
(12021, 1202, 'Run the shuttles with open monitors', 0, 0, 10, -15000, 0, -5, 'union_turnout',
 'UNION HALLS LAUNCH VOTER SHUTTLES',
 'Trade halls fueled forty vans and signed up open monitors ahead of Election Day.'),
(12022, 1202, 'Let ward bosses pass walking-around money', 0, 0, -4, 0, 15000, 14, 'union_street_money',
 'CLERKS SPOT WARD CASH ENVELOPES',
 'Poll monitors flagged ward stewards handing cash envelopes to canvassers outside three gyms.'),
(12023, 1202, 'Thank them and run normal bus lines', 0, 0, 3, 0, 0, 0, NULL,
 'TRADES COUNCIL BACKS MAYOR AT POLLS',
 'Shop stewards handed out sample ballots at factory gates before the morning shift.'),

-- Event 1203: Televised Mayoral Debate
(12031, 1203, 'Run on my audited budget record', 55, 0, 10, 0, 0, -5, 'debate_won',
 'MAYOR PRESSES RECORD IN LIVE DEBATE',
 'Challengers stumbled on budget math. The incumbent ticked off paved streets and open books.'),
(12032, 1203, 'Attack rivals with unverified files', 0, 0, 4, -15000, 15000, 14, 'dirty_debate',
 'SHOUTING MATCH DOMINATES FINAL DEBATE',
 'The Mayor waved unverified folders on live television, turning the broadcast into a brawl.'),
(12033, 1203, 'Play it safe and stick to talking points', 0, 0, 1, 4000, 0, 0, NULL,
 'CAUTIOUS DEBATE LEAVES RACE CLOSE',
 'Both candidates sidestepped hard tax questions during a quiet ninety-minute broadcast.'),

-- Event 1204: Election Eve Operations (Polling Security & Ballot Chain-of-Custody)
(12041, 1204, 'Assign nonpartisan escorts and observers', 0, 20000, 9, -20000, 0, -6, 'fair_election',
 'OPEN OBSERVERS WATCH BALLOT COUNT',
 'Citizen monitors rode beside precinct officers as sealed steel ballot boxes arrived at City Hall.'),
(12042, 1204, 'Station loyal captains at swing-ward doors', 0, 0, 6, -15000, 15000, 16, 'ward_machine',
 'VOTERS REPORT PRESSURE AT SWING POLLS',
 'Precinct captains turned away commuters without paper slips at three downtown schools.'),
(12043, 1204, 'Keep regular hours and ballot escorts', 0, 0, 1, 4000, 0, 0, NULL,
 'BALLOTS ARRIVE WITHOUT INCIDENT',
 'Precinct clerks reported steady lines all day. Officers delivered every sealed box before nine.'),
(12044, 1204, 'Set up cider tables outside the polls', 45, 0, 4, -8000, 0, 0, 'fair_election',
 'CIDER TABLES DRAW EVENING VOTERS',
 'Neighborhood volunteers served hot cider outside school gyms to greet commuters after five.'),

-- Event 205: Don Moretti's Waterfront Protection Offer (Month 2)
(2051, 205, 'Refuse Moretti and send inspectors', 0, 0, 7, -15000, 0, -6, 'mob_refused',
 'INSPECTORS RAID RIVERFRONT YARDS',
 'State agents walked past Moretti''s gates alongside port safety inspectors before nine.'),
(2052, 205, 'Exempt his trucks from pier checks', 0, 0, -6, 15000, 16000, 14, 'mob_pact',
 'MORETTI TRUCKS CLEAR FAST PERMITS',
 'Riverfront haulers cleared city permits without a single safety check on file.'),
(2053, 205, 'Keep normal checks and hang up', 0, 0, 1, 4000, 0, 0, NULL,
 'CITY KEEPS STANDARD PIER CHECKS',
 'Port inspectors stuck to routine waterfront schedules and refused special exemptions.'),
(2054, 205, 'Split the pier permits with his brokers', 0, 0, -3, 8000, 11000, 9, 'mob_pact',
 'OUTSIDE BROKERS SPLIT PIER HAULING',
 'Local truckers complained over late permit swaps handing half the docks to outside brokers.'),

-- Event 604: Don Moretti Demands Port Warehouse Leases (Callback: mob_pact)
(6041, 604, 'Cancel the deal and open the bids', 0, 0, 6, -25000, -8000, -14, 'mob_broken',
 'MAYOR SCRAPS NO-BID PIER DEAL',
 'Port commissioners threw every riverfront warehouse lease back onto open public bidding.'),
(6042, 604, 'Sign Pier Seven over to Moretti', 0, 0, -8, 10000, 16000, 16, 'mob_warehouses',
 'MORETTI GROUP WINS PIER SEVEN',
 'Rival shippers protested prime riverfront bays going to an unvetted group without hearings.'),
(6043, 604, 'Delay the lease vote for review', 0, 0, -2, 3500, 0, 3, NULL,
 'PORT BOARD STALLS PIER LEASE VOTE',
 'City attorneys ordered a ninety-day legal review before signing the new pier leases.'),

-- Event 1003: Don Moretti Retaliatory Slowdown (Callback: mob_refused)
(10031, 1003, 'Put police escorts on union gravel trucks', 0, 0, 8, -22000, 0, -5, 'mob_broken',
 'POLICE BREAK CONCRETE BLOCKADE',
 'Squad cars escorted union gravel trucks across town. Autumn street repairs finished on time.'),
(10032, 1003, 'Give Moretti night concrete subcontracts', 0, 0, -6, 0, 16000, 14, 'mob_pact',
 'STALLED CONCRETE TRUCKS ROLL AGAIN',
 'Job-site breakdowns stopped at once when City Hall reshuffled midnight concrete contracts.'),
(10033, 1003, 'Reroute crews to stretch our asphalt', 0, 0, -1, 4000, 0, 0, NULL,
 'CREWS STRETCH ASPHALT AMID DELAYS',
 'Engineers shifted patching crews onto bus routes to work around the concrete slowdown.'),

-- Event 304: Council Speaker Emergency Budget Deadlock (Month 3, Urgent)
(3041, 304, 'Pass the bus and clinic bill', 0, 25000, 9, -25000, 0, -5, 'council_ally',
 'COUNCIL PASSES BUS AND CLINIC BILL',
 'Buses and neighborhood clinics won fast funding once the Mayor broke the floor deadlock.'),
(3042, 304, 'Offer holdout chairmen side favors', 0, 0, -4, -10000, 16000, 12, 'council_bribed',
 'SNAP COUNCIL VOTE FLIPS DEADLOCK',
 'Three holdout ward chairmen switched their votes minutes after a closed hallway meeting.'),
(3043, 304, 'Table the bill to save reserves', 0, 0, -1, 5000, 0, 0, NULL,
 'COUNCIL TABLES EMERGENCY BUS BILL',
 'City Hall postponed new transit spending until summer to keep spring reserves intact.'),

-- Event 605: Federal Prosecutor Council Subpoena (Callback: council_bribed, Urgent)
(6051, 605, 'Deliver the Council files today', 0, 0, 5, -15000, 0, -13, 'prosecutor_cooperated',
 'MAYOR HANDS FILES TO PROSECUTOR',
 'Messengers delivered untouched Council memos to the courthouse before the deadline expired.'),
(6052, 605, 'Pay a fixer to bury the invoices', 0, 0, -6, -10000, 15000, 15, 'prosecutor_obstructed',
 'PROSECUTOR FLAGS MISSING WARD FILES',
 'Federal investigators demanded answers over three months of missing Council expense slips.'),
(6053, 605, 'Ask city counsel to request a delay', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY LAWYERS SEEK SUBPOENA DELAY',
 'Outside counsel filed procedural motions to slow down the federal records review.'),

-- Event 805: Federal Prosecutor Grant Compliance Audit (Callback: sanitation_settled, Urgent)
(8051, 805, 'Sign full disclosure for the grant', 0, 0, 7, 12000, 0, -8, 'federal_cleared',
 'CITY CLEARS FEDERAL GRANT AUDIT',
 'Clean union payroll sheets unlocked twelve thousand dollars in bonus federal transit aid.'),
(8052, 805, 'Divert a consulting fee off the grant', 0, 0, -6, 8000, 18000, 14, 'grant_skimmed',
 'AUDITORS FLAG GRANT BROKER PAYOUT',
 'Federal examiners questioned an unexplained consulting check wired from the transit grant.'),
(8053, 805, 'Return the disputed lines and close it', 0, 0, 1, 4000, 0, -2, NULL,
 'TREASURY SETTLES FEDERAL GRANT AUDIT',
 'City clerks trimmed a handful of disputed receipts and closed the review without penalty.'),

-- Event 504: Civic Center Union Wage Showdown (Callback: union_ally)
(5041, 504, 'Keep union pay and cover the gap', 0, 20000, 8, -20000, 0, -4, 'labor_champion',
 'MAYOR BACKS CIVIC CENTER CREWS',
 'City Hall covered the wage gap so carpenters and masons stayed on the Civic Center site.'),
(5042, 504, 'Cut crew wages for the builders', 0, 0, -7, 12000, 14000, 12, 'union_betrayed',
 'TRADES WALK OFF CIVIC CENTER SITE',
 'Union pickets ringed City Hall once big contractors secured a wage cut on the project.'),
(5043, 504, 'Split a completion bonus between them', 0, 0, 2, 3000, 0, 0, NULL,
 'CITY BROKERS CIVIC CENTER TRUCE',
 'Contractors and trade halls agreed to a completion bonus without raising city costs.'),

-- Event 1103: Pier Seven Federal Container Seizure (Callback: mob_warehouses, Urgent)
(11031, 1103, 'Turn over Moretti''s dock ledgers', 0, 0, 5, -15000, -10000, -18, 'flipped_on_mob',
 'MAYOR COOPERATES IN PIER SEVEN PROBE',
 'City Hall handed over signed port manifests. Federal marshals chained the gates of Pier Seven.'),
(11032, 1103, 'Deny it and shred the office copy', 0, 0, -8, -10000, 15000, 18, 'pier_obstructed',
 'FEDERAL AGENTS RAID PORT OFFICE',
 'Prosecutors widened the Pier Seven case once signed lease copies vanished from City Hall.'),
(11033, 1103, 'Point to the port clerk and stay silent', 0, 0, -3, 3500, 0, 5, NULL,
 'CITY HALL BLAMES PIER PAPERWORK',
 'Aides pointed to clerical sign-offs as marshals sealed two riverfront warehouse bays.');

-- ============================================================================
-- RUMORS (Hidden Corruption Heat Feedback Channel - Tiers: 20, 40, 60, 75)
-- Kept under 138 chars so every body fits cleanly in 2 lines on the broadsheet.
-- ============================================================================

INSERT INTO rumors (min_heat, headline, body) VALUES
(20, 'WHISPERS IN THE SECOND-FLOOR HALL',
 'Clerks in records say several city contracts cleared the desk without a second look. Nobody will speak on the record yet.'),
(40, 'CHRONICLE REPORTERS PULL CITY LEDGERS',
 'Two beat reporters spent the afternoon checking city invoices and vendor filings at the county clerk''s counter.'),
(60, 'FEDERAL AGENTS REMOVE FINANCE BOXES',
 'Men in dark suits parked unmarked sedans behind City Hall and loaded six cartons of folders into the trunk.'),
(75, 'GRAND JURY MEETS AS FEDS WATCH AIRPORT',
 'Two City Hall aides testified before a federal grand jury this morning. Airfield sources say charter flights are now watched.');

COMMIT;
