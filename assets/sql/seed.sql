BEGIN TRANSACTION;

-- ============================================================================
-- EVENTS (48 Events across 12 Months: 26 Core + 22 Chained / Urgent Arcs)
-- Naming convention: event_id = month * 100 + sequence_order
-- Portrait keys:
--   Core: treasurer, secretary, police_chief, activist, mayor
--   Expansion: judge, union_boss, editor, mob_boss, council_speaker, prosecutor, developer
-- is_urgent: 1 marks a 15-second timed crisis call
-- ============================================================================

INSERT INTO events (event_id, month, sequence_order, speaker_name, portrait_key, dialogue_text, required_flag, forbidden_flag, is_urgent) VALUES
-- MONTH 1
(101, 1, 1, 'City Treasurer', 'treasurer',
 'Welcome to City Hall, Mayor. Main Street is torn up with potholes, and paving contractors are waiting outside.',
 NULL, NULL, 0),
(102, 1, 2, 'Chronicle Editor', 'editor',
 'The Press Club wants an opening briefing before Monday. Are you opening City Hall''s books or keeping them shut?',
 NULL, NULL, 0),

-- MONTH 2 (Mutually Exclusive Chains from Month 1 + Core Events)
(201, 2, 1, 'Chronicle Editor', 'editor',
 'My desk pulled filings on your cousin''s paving firm. It incorporated two hours before you signed the check.',
 'corrupt_roads', NULL, 0),
(202, 2, 1, 'Labor Union Boss', 'union_boss',
 'Our crews finished Main Street under budget, Mayor. Let''s put those savings into an Eastside apprentice program.',
 'honest_roads', NULL, 0),
(203, 2, 2, 'Community Activist', 'activist',
 'Heating pipes just burst in the Eastside towers! Families are freezing right now while landlords blame the city.',
 NULL, NULL, 1),
(204, 2, 3, 'City Treasurer', 'treasurer',
 'Our bond auction closes at four. Wall Street offered a private kickback if we take their high-fee bid.',
 NULL, NULL, 0),
(205, 2, 1, 'Don Moretti', 'mob_boss',
 'Heard you hosted a private gala last month, Mayor. Look kindly on my riverfront haulers and cash stays on your desk.',
 'bought_press', 'honest_roads', 0),

-- MONTH 3 (Dock Thefts + Landlord Lawsuit / Council Budget Showdown + Casino Rezoning)
(301, 3, 1, 'Police Chief', 'police_chief',
 'Cargo thefts are spiking at the docks. The union wants night patrols, while a syndicate offered cash to look away.',
 NULL, NULL, 0),
(302, 3, 2, 'City Judge', 'judge',
 'Eastside tenants brought frozen pipes and your landlord waiver into court. Order repairs, or stall the hearing?',
 'slumlord_bribe', NULL, 0),
(304, 3, 2, 'Council Speaker', 'council_speaker',
 'The Council floor is deadlocked on emergency transit funds! Roll call closes in minutes. What is your order?',
 'eastside_heated', 'slumlord_bribe', 1),
(303, 3, 3, 'Victor Vance', 'developer',
 'I want Riverside Park rezoned for a luxury casino, Mayor. Sign the variance and my retainer is already on your desk.',
 NULL, NULL, 0),

-- MONTH 4 (Sunshine Subpoena vs Open-Press Audit + Reservoir + Traffic)
(401, 4, 1, 'City Judge', 'judge',
 'The Chronicle sued under the Sunshine Law for your sealed road contracts. My disclosure subpoena is ready.',
 'reporter_blocked', NULL, 0),
(402, 4, 1, 'City Treasurer', 'treasurer',
 'Since you opened our books, auditors found an idle city garage. Convert it, auction the trucks, or flip the lot?',
 'open_press', 'reporter_blocked', 0),
(403, 4, 2, 'Community Activist', 'activist',
 'Factory runoff hit our reservoir overnight. New filters cost a fortune, and the plant owner wants the lab report sealed.',
 NULL, NULL, 0),
(404, 4, 3, 'Police Chief', 'police_chief',
 'Downtown shops are furious about gridlock. Upgrade traffic signals, sell curb permits, or stagger city shifts?',
 NULL, NULL, 0),

-- MONTH 5 (Clean Water / Union Wage Showdown + Sanitation Strike + Summer Harbor Festival)
(500, 5, 1, 'City Treasurer', 'treasurer',
 'That factory lawsuit paid off with a fat settlement. Now a bottler wants cheap South Ward water rights.',
 'clean_water', NULL, 0),
(504, 5, 1, 'Council Speaker', 'council_speaker',
 'Your apprentice corps is popular, Mayor, but big contractors threaten to walk off the Civic Center unless we cut union pay.',
 'union_ally', 'clean_water', 0),
(501, 5, 2, 'Labor Union Boss', 'union_boss',
 'Sanitation crews parked garbage trucks across Broadway. They want safe hydraulic lifts before July heat hits.',
 NULL, NULL, 0),
(502, 5, 3, 'Secretary', 'secretary',
 'Summer Harbor Festival bids close at five. Caterers and promoters are packing the lobby for a slot.',
 NULL, NULL, 0),

-- MONTH 6 (Harbor Customs / Prosecutor Council Probe + Developer Taxes + Heatwave)
(601, 6, 1, 'Police Chief', 'police_chief',
 'Smuggling tripled after you pulled Pier Four patrols. Federal customs agents want to know who signed the order.',
 'dock_kickback', NULL, 0),
(605, 6, 1, 'Federal Prosecutor', 'prosecutor',
 'A ward aide just flipped on your March budget sweetener! Hand over Council records now, or face a subpoena.',
 'council_bribed', NULL, 1),
(602, 6, 2, 'Victor Vance', 'developer',
 'Three of my towers owe months of overdue taxes, Mayor. Sign a quiet penalty waiver and we''ll keep cranes moving.',
 NULL, NULL, 0),
(603, 6, 3, 'Community Activist', 'activist',
 'This heatwave is frying the South Ward grid right now! Clinics need generators while factories demand power.',
 NULL, NULL, 1),
(604, 6, 1, 'Don Moretti', 'mob_boss',
 'We had a deal in February, Mayor. The Port leases warehouses tonight, and my family expects no-bid papers.',
 'mob_pact', NULL, 0),

-- MONTH 7 (Reservoir Lawsuit vs Casino LLC Probe + Police Audit + River Bridge)
(701, 7, 1, 'City Judge', 'judge',
 'South Ward parents filed a class-action suit over those sealed water tests. Their chemists are ready to testify.',
 'water_coverup', NULL, 0),
(702, 7, 1, 'Chronicle Editor', 'editor',
 'We traced two shell firms behind the Riverside Casino straight to your treasurer''s P.O. box. We print tomorrow.',
 'casino_approved', 'water_coverup', 0),
(703, 7, 2, 'Police Chief', 'police_chief',
 'An ethics panel wants six months of precinct overtime logs and supplier receipts. Open the cabinets or stall?',
 NULL, NULL, 0),
(704, 7, 3, 'City Treasurer', 'treasurer',
 'The main river bridge flunked inspection. Engineers want a steel overhaul before autumn freight buckles the span.',
 NULL, NULL, 0),

-- MONTH 8 (Mob Haulers Scandal vs Union School Roofs + Federal Grant Audit + State Auditors)
(801, 8, 1, 'Chronicle Editor', 'editor',
 'We caught your unlicensed haulers dumping city trash in Pine Creek marsh. We have the photos and plates.',
 'mob_haulers', NULL, 0),
(802, 8, 1, 'Labor Union Boss', 'union_boss',
 'You backed our sanitation crews in May, Mayor. Our roofers want to fix leaking school roofs at a discount.',
 'sanitation_settled', 'mob_haulers', 0),
(805, 8, 2, 'Federal Prosecutor', 'prosecutor',
 'Federal grant auditors flagged city union receipts! Sign full disclosure before five, or we freeze your funds.',
 'sanitation_settled', 'mob_haulers', 1),
(803, 8, 2, 'Community Activist', 'activist',
 'Parents and teachers are outside with buckets from flooded classrooms. School roofs are rotting before fall.',
 NULL, 'sanitation_settled', 0),
(804, 8, 3, 'Secretary', 'secretary',
 'State auditors showed up unannounced to check our vouchers. A fixer offered to shred the messy folders tonight.',
 NULL, NULL, 0),

-- MONTH 9 (Federal Wiretap Prosecutor + Freight Hub + Flooded Subway)
(901, 9, 1, 'Federal Prosecutor', 'prosecutor',
 'We have wiretaps linking City Hall phones to that Pier Four leak! Accept a court monitor right now, or fight us.',
 'tipped_smugglers', NULL, 1),
(902, 9, 2, 'Victor Vance', 'developer',
 'My logistics group wants city land for a freight hub. Skip clean-air hearings and we pay top dollar tonight.',
 NULL, NULL, 0),
(903, 9, 3, 'Police Chief', 'police_chief',
 'Storm surges just flooded the subway at rush hour! Riders are trapped and engineers need heavy pumps now.',
 NULL, NULL, 1),

-- MONTH 10 (Shredded Vouchers Prosecutor + Whistleblower Clerk + Council Speaker Budget)
(1000, 10, 1, 'Federal Prosecutor', 'prosecutor',
 'Plumbers pulled your shredded audit vouchers out of the drain! Answer this contempt notice before noon.',
 'files_shredded', NULL, 1),
(1001, 10, 2, 'Chronicle Editor', 'editor',
 'A bitter finance clerk brought leaked contract memos into my newsroom. Comment now, or they print Sunday.',
 NULL, NULL, 0),
(1002, 10, 3, 'Council Speaker', 'council_speaker',
 'Election Day is two months out. For the final budget: fund ward clinics, freeze hiring, or sell city lots?',
 NULL, NULL, 0),
(1003, 10, 2, 'Don Moretti', 'mob_boss',
 'Funny how concrete trucks keep stalling near your rallies, Mayor. Ready to talk asphalt before November?',
 'mob_refused', NULL, 0),

-- MONTH 11 (Salvage Pumps / Pier Seven Federal Seizure + Civic Square Protests + Grand Hotel Gala)
(1100, 11, 1, 'Labor Union Boss', 'union_boss',
 'Those painted-over scrap subway pumps you bought burned out in the freeze. Ten thousand commuters are stranded.',
 'salvage_pumps', NULL, 0),
(1103, 11, 1, 'Federal Prosecutor', 'prosecutor',
 'Customs just seized a Moretti shipping container at Pier Seven with your signature on the lease! Flip on him now, or face indictment.',
 'mob_warehouses', 'salvage_pumps', 1),
(1101, 11, 2, 'Police Chief', 'police_chief',
 'Three thousand protesters just packed Civic Square! News choppers are live overhead. Give us your order now!',
 NULL, NULL, 1),
(1102, 11, 3, 'Secretary', 'secretary',
 'Big donors and ward bosses are upstairs at the Grand Hotel gala. Every table wants a quiet promise before voting.',
 NULL, NULL, 0),

-- MONTH 12 (Crackdown Injunction vs Union Turnout Mobilization + Debate + Election Eve)
(1201, 12, 1, 'City Judge', 'judge',
 'Civil rights lawyers filed an election-eve injunction over last month''s Civic Square batons. My ruling drops at dawn.',
 'protest_crackdown', NULL, 0),
(1202, 12, 1, 'Labor Union Boss', 'union_boss',
 'You turned away corporate lobbyists at the Grand Hotel, Mayor. Union halls want to run free voter shuttles tomorrow.',
 'clean_campaign', 'protest_crackdown', 0),
(1203, 12, 2, 'Community Activist', 'activist',
 'The live mayoral debate starts in twenty minutes. Moderators plan to grill you on city debt and backroom deals.',
 NULL, NULL, 0),
(1204, 12, 3, 'Police Chief', 'police_chief',
 'Polls open at dawn. Ward captains are calling in about ballot security and election-day voter buses.',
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
(1011, 101, 'Hire union crews to repave', 0, 40000, 10, -40000, 0, -6, 'honest_roads',
 'UNION CREWS REPAVE MAIN STREET',
 'Paving crews hit Main Street at dawn under open city contracts.'),
(1012, 101, 'Give no-bid deal to cousin', 0, 0, -6, -30000, 18000, 15, 'corrupt_roads',
 'COUSIN WINS RUSHED ROAD DEAL',
 'Filings show the winning paving firm incorporated hours before getting paid.'),
(1013, 101, 'Patch worst lanes on budget', 0, 0, -2, 4000, 0, 0, NULL,
 'CREWS PATCH MAIN STREET CHEAP',
 'Public works filled the worst ruts while side streets wait for spring.'),
(1014, 101, 'Split paving bill with shops', 0, 15000, 5, -12000, 0, -2, 'honest_roads',
 'SHOPS SPLIT MAIN STREET PAVING',
 'Downtown merchants covered half the asphalt bill to keep customers coming.'),

-- Event 102: Press Club Briefing
(1021, 102, 'Open ledgers and hold briefings', 0, 0, 8, -10000, 0, -6, 'open_press',
 'MAYOR OPENS CITY CONTRACT BOOKS',
 'Reporters left breakfast with live invoice links and weekly Q-and-A sessions.'),
(1022, 102, 'Host private gala for owners', 0, 0, 3, -25000, 14000, 14, 'bought_press',
 'VIP DINNER COURTS MEDIA BOSSES',
 'Network owners praised the Mayor over steak while beat reporters waited outside.'),
(1023, 102, 'Send memo and skip breakfast', 0, 0, 1, 4000, 0, 0, NULL,
 'CITY HALL SENDS TERSE MEMO',
 'The Mayor skipped live cameras and handed press a two-page note.'),

-- Event 201: Paving Shell Company Exposed (Callback: corrupt_roads)
(2011, 201, 'Cancel deal and return funds', 0, 0, 6, -20000, -10000, -14, 'roads_cleaned',
 'MAYOR SCRAPS COUSIN''S ROAD DEAL',
 'City Hall killed the no-bid contract and opened new competitive bids.'),
(2012, 201, 'Hire fixer to block press', 0, 0, -5, -10000, 16000, 14, 'reporter_blocked',
 'CITY HALL STONEWALLS ROAD AUDIT',
 'A hired spin doctor blocked Chronicle records requests all week.'),
(2013, 201, 'Blame clerk and redact files', 0, 0, -2, 3500, 0, 4, NULL,
 'MAYOR BLAMES CLERK FOR FILES',
 'Aides handed out blacked-out sheets and promised better filing next quarter.'),

-- Event 202: Union Trades Partnership (Callback: honest_roads)
(2021, 202, 'Fund youth apprentice sidewalk drive', 0, 25000, 10, -25000, 0, -5, 'union_ally',
 'CITY LAUNCHES YOUTH TRADES CORPS',
 'Union masons will train Eastside teens while rebuilding broken ward sidewalks.'),
(2022, 202, 'Steer union subcontracts to donors', 0, 0, -4, 8000, 18000, 13, 'union_kickback',
 'DONORS WIN CHOICE TRADE ORDERS',
 'Rival builders cried foul after supply orders went to campaign bundlers.'),
(2023, 202, 'Bank surplus in city reserves', 0, 0, 2, 5000, 0, 0, NULL,
 'ROAD REPAIR ENDS UNDER BUDGET',
 'The Treasurer tucked leftover paving cash into the general fund.'),

-- Event 203: Eastside Heating Pipes
(2031, 203, 'Send city crews to fix', 0, 0, 10, -35000, 0, -5, 'eastside_heated',
 'CREWS RESTORE EASTSIDE TOWER HEAT',
 'City boilermakers worked through the freeze to replace burst steam lines.'),
(2032, 203, 'Fine landlords, pocket waiver fee', 0, 0, -8, 10000, 16000, 14, 'slumlord_bribe',
 'EASTSIDE SHIVERS AFTER SECRET WAIVER',
 'Tenants blasted City Hall after a backroom deal delayed boiler repairs.'),
(2033, 203, 'Open school gym warming shelters', 0, 0, 1, 4000, 0, 0, NULL,
 'SCHOOL GYMS OPEN FOR WARMTH',
 'Volunteers handed out cots and coffee while landlords traded blame.'),

-- Event 204: Municipal Bond Auction
(2041, 204, 'Pick low-fee credit union bid', 45, 0, 6, 18000, 0, -5, 'clean_bonds',
 'LOW-FEE BOND SALE SAVES CASH',
 'Analysts praised City Hall for picking a thin-margin local credit union.'),
(2042, 204, 'Take Wall Street bond kickback', 0, 0, -4, 5000, 21000, 15, 'corrupt_bonds',
 'STEEP FEES MAR BOND AUCTION',
 'Watchdogs questioned why City Hall paid Wall Street rates on routine debt.'),
(2043, 204, 'Roll over short-term notes', 0, 0, -1, 4000, 0, 0, NULL,
 'TREASURY RENEWS SHORT-TERM NOTES',
 'Finance clerks rolled over old debt to avoid fresh underwriting fees.'),

-- Event 301: Riverfront Dock Thefts
(3011, 301, 'Fund harbor police and floodlights', 0, 0, 9, -30000, 0, -6, 'harbor_secured',
 'HARBOR PATROLS CUT PIER THEFTS',
 'Night boats and new floodlights pushed dock thieves off the piers.'),
(3012, 301, 'Pull Pier Four patrols for cash', 0, 0, -6, 0, 21000, 16, 'dock_kickback',
 'NIGHT PATROLS VANISH AT PIER',
 'Dockworkers say police cruisers stopped rolling past Pier Four after midnight.'),
(3013, 301, 'Make shippers hire private guards', 0, 0, -2, 4000, 0, 0, NULL,
 'SHIPPERS BILLED FOR PIER GUARDS',
 'Warehouse owners must fund their own gate security under new port rules.'),

-- Event 302: Emergency Housing Writ (Callback: slumlord_bribe)
(3021, 302, 'Force landlords to fix boilers', 0, 0, 7, -20000, 0, -11, 'court_reformed',
 'JUDGE ORDERS LANDLORD BOILER FIX',
 'City Hall backed tenants in court, forcing owners to fund new heat.'),
(3022, 302, 'File city motions to stall', 0, 0, -6, -5000, 14000, 13, 'court_obstructed',
 'CITY LAWYERS STALL HEAT CASE',
 'Tenants walked out of court after city lawyers asked for another delay.'),
(3023, 302, 'Send dispute to closed mediation', 0, 0, -2, 3500, 0, 3, NULL,
 'HEAT FIGHT GOES TO MEDIATION',
 'The judge sent inspectors and landlords into closed talks while keeping fines.'),

-- Event 303: Riverside Park Rezoning
(3031, 303, 'Protect park and add trails', 0, 25000, 10, -25000, 0, -5, 'park_saved',
 'CHARTER PROTECTS RIVERSIDE PARK',
 'Families packed the riverfront path to try out new lights and benches.'),
(3032, 303, 'Rezone for casino and retainer', 0, 0, -9, 22000, 24000, 16, 'casino_approved',
 'PROTESTERS JEER CASINO PARK VOTE',
 'Pickets lined council chambers after a snap vote cleared riverfront oaks.'),
(3033, 303, 'Lease corner for weekend markets', 0, 0, -2, 5000, 0, 0, NULL,
 'FARMERS MARKET OPENS AT RIVERSIDE',
 'Saturday produce stalls now rent a paved corner for steady permit fees.'),
(3034, 303, 'Sell amphitheater naming rights', 50, 0, 5, 16000, 0, -2, 'park_saved',
 'DONORS REBUILD RIVERSIDE BANDSHELL',
 'Arts patrons funded stage repairs in exchange for brass donor plaques.'),

-- Event 401: Sunshine Law Subpoena (Callback: reporter_blocked)
(4011, 401, 'Obey subpoena and release files', 0, 0, 7, 0, 0, -12, 'subpoena_complied',
 'COURT FORCES PAVING FILE RELEASE',
 'The Chronicle printed full vendor invoices after City Hall obeyed the writ.'),
(4012, 401, 'Hire lawyers to fight order', 0, 0, -4, -20000, 0, 13, 'subpoena_fought',
 'TAX CASH FIGHTS RECORDS ORDER',
 'City Hall burned twenty grand on outside lawyers to keep receipts sealed.'),
(4013, 401, 'File summary affidavits under seal', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY FILES SEALED PAVING NOTES',
 'The judge held City Hall''s summaries while reporters pushed for raw receipts.'),

-- Event 402: Surplus Vehicle Depot (Callback: open_press, forbidden: reporter_blocked)
(4021, 402, 'Turn garage into trade school', 0, 25000, 10, -25000, 0, -6, 'trade_school',
 'OLD GARAGE BECOMES TRADE SCHOOL',
 'Neighborhood teens now weld and wire circuits inside the Fifth Street bays.'),
(4022, 402, 'Sell lot cheap to straw', 0, 0, -5, 10000, 18000, 14, 'depot_flip',
 'BARGAIN DEPOT SALE RAISES EYEBROWS',
 'Deed filings show an obscure shell firm bought prime city land cheap.'),
(4023, 402, 'Auction trucks and lease lot', 0, 0, 3, 18000, 0, -2, NULL,
 'FLEET AUCTION PADS CITY TREASURY',
 'Open bidding on retired dump trucks brought fresh cash into reserves.'),

-- Event 403: Reservoir Contamination
(4031, 403, 'Install filters and sue plant', 50, 35000, 12, -32000, 0, -7, 'clean_water',
 'CITY ADDS FILTERS, SUES PLANT',
 'Crews installed carbon scrubbers overnight while city lawyers served the mill.'),
(4032, 403, 'Seal lab report for donation', 0, 0, -8, 8000, 18000, 15, 'water_coverup',
 'RESIDENTS REPORT FOUL TAP WATER',
 'Families boiled brown tap water while City Hall locked up lab sheets.'),
(4033, 403, 'Issue boil notice, flush mains', 0, 0, 1, 4000, 0, 0, NULL,
 'BOIL NOTICE ISSUED AFTER RUNOFF',
 'Water crews opened hydrants all weekend to flush runoff from the mains.'),
(4034, 403, 'Sign closed plant cleanup deal', 0, 0, -4, 4000, 10000, 8, 'water_coverup',
 'BOARD SIGNS CLOSED WATER DEAL',
 'Utility bosses skipped public hearings and let the factory set its pace.'),

-- Event 404: Downtown Traffic Gridlock
(4041, 404, 'Install synchronized smart traffic lights', 0, 0, 8, -30000, 0, -4, 'smart_traffic',
 'SMART SIGNALS CLEAR DOWNTOWN TRAFFIC',
 'Commuters shaved ten minutes off the morning crawl down Fifth Avenue.'),
(4042, 404, 'Sell curb passes to cronies', 0, 0, -5, 10000, 18000, 13, 'curb_racket',
 'DRIVERS BLAST CURB PERMIT RACKET',
 'Truckers say connected fleets get yellow loading stickers while small shops wait.'),
(4043, 404, 'Add carpool lanes, stagger shifts', 0, 0, 1, 4000, 0, 0, NULL,
 'STAGGERED SHIFTS EASE RUSH HOUR',
 'City clerks shifted morning clock-in times to thin out bridge traffic.'),

-- Event 500: Clean Water Court Settlement & Bottling Plant (Callback: clean_water)
(5001, 500, 'Fund South Ward parks, pipes', 0, 0, 10, -15000, 0, -6, 'south_ward_parks',
 'PAYOUT BUYS SOUTH WARD PIPES',
 'Settlement checks paid to replace old lead mains and park drinking fountains.'),
(5002, 500, 'Sell bottler cheap aquifer rights', 0, 0, -5, 12000, 20000, 15, 'aquifer_sold',
 'BOTTLER WINS SWEETHEART WATER LEASE',
 'Watchdogs questioned cheap water rates right after taxpayers funded new filters.'),
(5003, 500, 'Deposit settlement in city reserves', 0, 0, 2, 18000, 0, -2, NULL,
 'FACTORY PAYOUT BOOSTS CITY RESERVES',
 'The Treasurer parked the reservoir settlement straight in the rainy-day fund.'),

-- Event 501: Sanitation Strike
(5011, 501, 'Fund safety lifts, end strike', 0, 0, 11, -35000, 0, -5, 'sanitation_settled',
 'TRASH CREWS WIN SAFETY UPGRADES',
 'Garbage trucks rolled off Broadway by dusk after City Hall funded lifts.'),
(5012, 501, 'Hire rogue haulers for kickback', 0, 0, -8, -20000, 20000, 15, 'mob_haulers',
 'ROGUE TRUCKS DUMP IN WETLANDS',
 'Unmarked haulers cleared Broadway, then dumped half their loads near county marshes.'),
(5013, 501, 'Offer cooling-off period and overtime', 0, 0, 1, 4000, 0, 0, NULL,
 'TRASH PICKUPS RESUME IN MEDIATION',
 'Drivers returned to their cabs for overtime while contract talks moved inside.'),
(5014, 501, 'Fund pact with commercial fee', 45, 0, 6, 8000, 0, -2, 'sanitation_settled',
 'BUSINESS FEE FUNDS TRASH ACCORD',
 'Office towers and restaurants covered new truck lifts through a hauling surcharge.'),

-- Event 502: Summer Harbor Festival
(5021, 502, 'Host free festival, local booths', 0, 0, 9, -25000, 0, -4, 'free_festival',
 'CROWDS PACK FREE HARBOR FAIR',
 'Local taco carts and brass bands drew huge crowds along the piers.'),
(5022, 502, 'Sell monopoly to one promoter', 0, 0, -6, 10000, 16000, 14, 'festival_graft',
 'FANS BALK AT TEN-DOLLAR WATER',
 'Local diners got shut out after one promoter bought exclusive food rights.'),
(5023, 502, 'Run modest parade on permits', 0, 0, -2, 6000, 0, 0, NULL,
 'HARBOR PARADE STAYS IN BLACK',
 'Booth permits covered police overtime and sweepers for a low-key Sunday.'),

-- Event 601: Federal Customs Inquiry at the Docks (Callback: dock_kickback)
(6011, 601, 'Join customs sweep, restore patrols', 0, 0, 4, -20000, 0, -14, 'customs_assisted',
 'POLICE JOIN FEDERAL PIER SWEEP',
 'Joint boats raided three waterfront sheds and put night cruisers back on.'),
(6012, 601, 'Tip off smugglers for payoff', 0, 0, -5, 0, 22000, 19, 'tipped_smugglers',
 'AGENTS RAID EMPTY PIER WAREHOUSES',
 'Customs cut padlocks at Pier Four and found swept floors and warm coffee.'),
(6013, 601, 'Move captain and blame paperwork', 0, 0, -2, 3500, 0, 4, NULL,
 'HARBOR CAPTAIN MOVED AFTER ROW',
 'Police brass shifted supervisors and blamed mixed radio schedules for the gap.'),

-- Event 602: Overdue Developer Taxes
(6021, 602, 'Slap liens, collect overdue taxes', 55, 0, 8, 32000, 0, -6, 'tax_enforced',
 'TREASURY COLLECTS MILLIONS IN TAXES',
 'Homeowners cheered as city marshals slapped liens on delinquent mall developers.'),
(6022, 602, 'Waive tax penalties for fee', 0, 0, -7, -15000, 24000, 16, 'tax_amnesty_bribe',
 'BUILDERS SCORE SECRET TAX WAIVERS',
 'Leaked rolls show City Hall erased steep penalties for three big developers.'),
(6023, 602, 'Put builders on payment plan', 0, 0, -1, 12000, 0, 0, NULL,
 'BUILDERS SIGN BACK-TAX PLAN',
 'Delinquent landlords started cutting monthly catch-up checks with standard interest.'),

-- Event 603: Summer Heatwave Power Grid
(6031, 603, 'Rent generators for senior housing', 0, 0, 10, -32000, 0, -4, 'grid_protected',
 'GENERATORS COOL SOUTH WARD CLINICS',
 'Crews rolled diesel generators onto clinic sidewalks before temperatures topped a hundred.'),
(6032, 603, 'Protect factory power for kickback', 0, 0, -10, 10000, 18000, 14, 'rolling_blackouts',
 'HOMES GO DARK WHILE FACTORIES HUM',
 'Families sweated on dark porches while industrial parks kept bright floodlights on.'),
(6033, 603, 'Cut power in office towers', 0, 0, -2, 4000, 0, 0, NULL,
 'OFFICE TOWERS DIM IN HEATWAVE',
 'Downtown skyscrapers dialed up thermostats to save neighborhood transformers.'),

-- Event 701: Reservoir Lawsuit Injunction (Callback: water_coverup)
(7011, 701, 'Unseal tests and fund clinics', 0, 0, 8, -30000, 0, -14, 'water_remediated',
 'CITY UNSEALS TESTS, OPENS CLINICS',
 'Parents got spring water data plus free screenings at two ward clinics.'),
(7012, 701, 'Hire lawyers to block discovery', 0, 0, -6, -15000, 0, 13, 'water_litigated',
 'TAX CASH FIGHTS PARENT LAWSUIT',
 'Spectators groaned as the Mayor''s hired gun tried to gag water chemists.'),
(7013, 701, 'Sign decree for quarterly tests', 0, 0, -2, 4000, 0, 3, NULL,
 'DECREE SETS QUARTERLY WATER CHECKS',
 'City lawyers accepted quarterly lab audits without admitting fault for spring runoff.'),

-- Event 702: Casino Offshore Deed Probe (Callback: casino_approved, forbidden: water_coverup)
(7021, 702, 'Freeze casino and audit deeds', 0, 0, 6, -20000, 0, -12, 'casino_frozen',
 'MAYOR HALTS CASINO FOR AUDIT',
 'Bulldozers idled after reporters tied a shell LLC to your campaign treasurer.'),
(7022, 702, 'Trade city ads to kill story', 0, 0, -4, -10000, 16000, 14, 'press_paid_off',
 'RIVAL PAPER PRINTS AD BRIBE',
 'Newsroom leaks exposed an offer to trade city ads for killing the story.'),
(7023, 702, 'Disavow shells and keep zoning', 0, 0, -2, 3500, 0, 4, NULL,
 'MAYOR DUCKS CASINO SHELL QUESTIONS',
 'Aides insisted zoning boards check concrete blueprints, not offshore mailing boxes.'),

-- Event 703: Police Overtime & Procurement Audit
(7031, 703, 'Open books to outside inspector', 50, 0, 9, 8000, 0, -10, 'police_audited',
 'INSPECTOR CLEANS UP POLICE OVERTIME',
 'Digital timecards wiped out phantom shift padding and returned unspent payroll.'),
(7032, 703, 'Pad gear bills, split surplus', 0, 0, -5, -20000, 20000, 15, 'precinct_skim',
 'AUDITORS SPOT PRICEY POLICE SUVS',
 'Logs show precincts paid double sticker price for unmarked SUVs.'),
(7033, 703, 'Run internal review, cap overtime', 0, 0, -1, 4000, 0, 0, NULL,
 'POLICE CAP MONTHLY OVERTIME HOURS',
 'Precinct captains tightened shift rosters to keep payroll on target.'),

-- Event 704: River Bridge Structural Retrofit
(7041, 704, 'Hire steel crews for overhaul', 0, 45000, 11, -42000, 0, -5, 'bridge_rebuilt',
 'CREWS REINFORCE MAIN RIVER BRIDGE',
 'Ironworkers replaced rusted truss pins before autumn freight hit the span.'),
(7042, 704, 'Patch concrete cheap, pocket rebate', 0, 0, -6, -20000, 21000, 15, 'shoddy_bridge',
 'INSPECTOR BLASTS CHEAP BRIDGE PATCH',
 'A whistleblower warned fresh mortar hid rotted steel under the river span.'),
(7043, 704, 'Add night tolls for freight', 0, 0, -2, 10000, 0, 0, NULL,
 'FREIGHT TRUCKS PAY BRIDGE TOLL',
 'Eighteen-wheelers now pay night crossing fees to slow bridge deck wear.'),
(7044, 704, 'Split steel costs with railroads', 50, 15000, 5, -10000, 0, -2, 'bridge_rebuilt',
 'RAIL LINES CO-FUND BRIDGE REPAIRS',
 'Freight lines paid half the girder bill for dedicated night crossing slots.'),

-- Event 801: Midnight Wetland Dumping Scandal (Callback: mob_haulers)
(8011, 801, 'Impound trucks, clean Pine Creek', 0, 0, 7, -30000, 0, -12, 'marsh_cleaned',
 'CITY SEIZES ROGUE TRASH FLEET',
 'Crews pulled soggy trash out of Pine Creek while police padlocked the yard.'),
(8012, 801, 'Blame drivers, settle in private', 0, 0, -6, -10000, 15000, 13, 'dumping_coverup',
 'PINE CREEK PROBE STALLS OUT',
 'Neighbors fumed after City Hall let connected hauling bosses off with a slap.'),
(8013, 801, 'Fine hauler for marsh cleanup', 0, 0, -2, 4000, 0, 3, NULL,
 'CITY FINES HAULER FOR DUMPING',
 'Code officers handed the hauler civil tickets and a cleanup deadline.'),

-- Event 802: Union Volunteer School Roof Repairs (Callback: sanitation_settled, forbidden: mob_haulers)
(8021, 802, 'Hire union roofers for schools', 0, 20000, 12, -20000, 0, -6, 'schools_fixed',
 'UNION CREWS SEAL SCHOOL ROOFS',
 'Teachers put away hallway buckets as union roofers tarred leaking classrooms.'),
(8022, 802, 'Rent crony trailers instead', 0, 0, -8, -20000, 18000, 15, 'portable_scandal',
 'PARENTS FUME AT SCHOOL TRAILERS',
 'PTA parents demanded answers after the board rented pricey tin trailers.'),
(8023, 802, 'Use volunteer crews, state grants', 0, 0, 3, 8000, 0, 0, NULL,
 'VOLUNTEERS AND GRANTS PATCH ROOFS',
 'Weekend carpenters teamed with district crews to seal leaky gym roofs.'),

-- Event 803: School Roof Repairs Rally (Unconditional except forbidden: sanitation_settled)
(8031, 803, 'Launch emergency school roof drive', 0, 0, 11, -35000, 0, -5, 'schools_fixed',
 'NEW ROOFS READY FOR FALL',
 'Contractors tore off rotted shingles across twelve schools before buses rolled.'),
(8032, 803, 'Lease overpriced trailers from crony', 0, 0, -7, -25000, 18000, 15, 'portable_scandal',
 'PRICEY TRAILERS ANGER SCHOOL PARENTS',
 'Filings show the board leased donor portables instead of hiring roofers.'),
(8033, 803, 'Merge annexes, use state grants', 0, 0, -2, 5000, 0, 0, NULL,
 'DISTRICT MERGES ANNEXES FOR ROOFS',
 'Principals doubled up homerooms so state grants could patch main buildings.'),

-- Event 804: Unannounced State Auditors
(8041, 804, 'Open all files, hold hearing', 0, 0, 7, 0, 0, -10, 'audit_welcomed',
 'AUDITORS PRAISE OPEN CITY BOOKS',
 'State examiners wrapped in two days after clerks handed over every box.'),
(8042, 804, 'Pay fixer to shred vouchers', 0, 0, -6, -15000, -5000, -10, 'files_shredded',
 'MYSTERY FLOOD PULPS AUDIT FILES',
 'Clerks blamed a burst pipe for pulping six receipt boxes before auditors arrived.'),
(8043, 804, 'Send summaries and seek extension', 0, 0, -2, 3500, 0, 3, NULL,
 'CITY SEEKS STATE AUDIT EXTENSION',
 'Treasury aides handed over balance sheets and asked for an extra month.'),

-- Event 901: Federal Wiretap & Receiver Motion (Callback: tipped_smugglers)
(9011, 901, 'Accept monitor and release logs', 0, 0, 2, -15000, 0, -15, 'monitor_accepted',
 'FEDERAL MONITOR ENTERS CITY HALL',
 'The Mayor turned over phone logs to dodge a full federal takeover.'),
(9012, 901, 'Spend city cash fighting wiretaps', 0, 0, -5, -25000, 0, 13, 'wiretap_fought',
 'MAYOR FIGHTS WIRETAPS ON TAXPAYERS',
 'Defense motions burned twenty-five grand trying to keep customs tapes sealed.'),
(9013, 901, 'Name internal counsel, stay mum', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY LAWYER TAPPED FOR PROBE',
 'A city attorney will handle grand jury talks while aides declined comment.'),

-- Event 902: Automated Freight Hub Lease
(9021, 902, 'Demand clean air, local jobs', 55, 0, 9, 20000, 0, -5, 'green_freight',
 'FREIGHT HUB PLEDGES LOCAL JOBS',
 'Developers signed off on electric yard trucks and neighborhood hiring quotas.'),
(9022, 902, 'Waive hearings for finder fee', 0, 0, -8, 20000, 26000, 16, 'freight_bribe',
 'SNAP WAIVER CLEARS DIESEL HUB',
 'Neighborhood groups sued after City Hall skipped air hearings at midnight.'),
(9023, 902, 'Lease lot for light storage', 0, 0, -2, 10000, 0, 0, NULL,
 'CITY LEASES LOT FOR WAREHOUSING',
 'City Hall took steady rent from storage sheds under normal noise rules.'),

-- Event 903: Flooded Subway Tunnels
(9031, 903, 'Buy heavy pumps, refund riders', 0, 0, 10, -35000, 0, -4, 'subway_pumped',
 'NEW PUMPS CLEAR FLOODED SUBWAY',
 'Heavy pumps drained the lower loop by dawn and riders got refunds.'),
(9032, 903, 'Bill new pumps, install scrap', 0, 0, -7, -20000, 20000, 15, 'salvage_pumps',
 'SUBWAY STALLS ON SCRAP PUMPS',
 'Mechanics scraped blue paint off new pumps and found junkyard serial numbers.'),
(9033, 903, 'Use fire pumpers, express buses', 0, 0, 1, 4000, 0, 0, NULL,
 'FIRE TRUCKS DRAIN SUBWAY TUNNELS',
 'Firefighters ran hoses down subway stairs while express buses ferried riders.'),

-- Event 1000: Shredded Vouchers Found in Basement Drain (Callback: files_shredded)
(10001, 1000, 'Rebuild ledgers, fire the fixer', 0, 0, 5, -20000, 0, -12, 'shredding_confessed',
 'CPAS REBUILD PULPED VOUCHER FILES',
 'Forensic accountants pieced together shredded slips after City Hall fired the fixer.'),
(10002, 1000, 'Bribe janitor to burn evidence', 0, 0, -5, -10000, 14000, 17, 'drain_evidence_burned',
 'GRAND JURY PROBES MISSING SCRAPS',
 'Prosecutors subpoenaed courthouse janitors after bagged paper strips vanished from storage.'),
(10003, 1000, 'Blame boiler, send bank statements', 0, 0, -2, 3500, 0, 5, NULL,
 'CITY BLAMES BOILER FOR RECEIPTS',
 'Clerks handed state examiners bank statements in place of soggy receipts.'),

-- Event 1001: Disgruntled Clerk Memos at News Desk
(10011, 1001, 'Print memos and protect clerk', 50, 0, 8, 0, 0, -10, 'whistleblower_protected',
 'MAYOR CREATES WHISTLEBLOWER OFFICE',
 'City Hall told the Chronicle to print the memos and protected the clerk.'),
(10012, 1001, 'Pay clerk silence with slush', 0, 0, -5, -20000, 15000, 14, 'clerk_hushed',
 'FINANCE CLERK DROPS CLAIM, QUITS',
 'The clerk who promised explosive memos left town after a dawn resignation.'),
(10013, 1001, 'Call memos drafts, show minutes', 0, 0, -2, 3500, 0, 4, NULL,
 'MAYOR CALLS MEMOS EARLY DRAFTS',
 'Aides stacked council minutes on the podium to wave off contract questions.'),

-- Event 1002: Final Pre-Election Fiscal Forecast
(10021, 1002, 'Fund ward clinics and parks', 0, 35000, 12, -35000, 0, -5, 'clinics_funded',
 'AUTUMN BUDGET FUNDS WARD CLINICS',
 'Working wards cheered evening clinic hours and fresh playground mulch.'),
(10022, 1002, 'Sell parking lots to shell', 0, 0, -8, 20000, 24000, 16, 'parking_selloff',
 'GARAGE FIRE-SALE STUNS DRIVERS',
 'Meter rates doubled by Monday after City Hall unloaded public lots.'),
(10023, 1002, 'Hold reserves and freeze hiring', 0, 0, -2, 8000, 0, 0, NULL,
 'TREASURY HOLDS LINE ON BUDGET',
 'Bond raters kept the city''s credit grade intact after a hiring freeze.'),

-- Event 1100: Salvage Subway Pumps Burn Out in Freeze (Callback: salvage_pumps)
(11001, 1100, 'Airlift real pumps, pay riders', 0, 0, 8, -32000, 0, -11, 'pumps_replaced',
 'AIRLIFTED PUMPS REOPEN SUBWAY',
 'Mechanics bolted factory turbines in by noon while riders collected fare vouchers.'),
(11002, 1100, 'Blame union, pocket insurance', 0, 0, -9, 5000, 16000, 16, 'transit_insurance_scam',
 'TRANSIT UNION THREATENS WALKOUT',
 'Furious mechanics held junkyard serial plates up to TV cameras at City Hall.'),
(11003, 1100, 'Close loop and run shuttles', 0, 0, -2, 3500, 0, 3, NULL,
 'RIDERS PACK BUSES AS LOOP SHUTS',
 'Shivering lines stretched two blocks while crews swapped burnt drainage motors.'),

-- Event 1101: Civic Square Protests
(11011, 1101, 'Speak from balcony to crowd', 60, 0, 10, 0, 0, -5, 'protest_calmed',
 'BALCONY SPEECH CALMS SQUARE CROWD',
 'Protesters lowered bullhorns after the Mayor pledged open utility rate hearings.'),
(11012, 1101, 'Order police sweep and curfew', 0, 0, -19, -15000, 0, 13, 'protest_crackdown',
 'RIOT POLICE CLEAR CIVIC SQUARE',
 'Baton lines shoved marchers off the plaza under floodlights, angering council.'),
(11013, 1101, 'Issue statement, wait crowd out', 0, 0, 1, 4000, 0, 0, NULL,
 'SQUARE RALLY THINS AT MIDNIGHT',
 'Aides promised a rate review while most marchers packed up and went home.'),
(11014, 1101, 'Pay off-duty guards to push', 0, 0, -9, -8000, 8000, 9, 'protest_crackdown',
 'UNBADGED GUARDS CLEAR PLAZA STEPS',
 'Reporters filmed plainclothes marshals shoving marchers into alleys without badges.'),

-- Event 1102: Grand Hotel Fundraising Gala
(11021, 1102, 'Host small-donor town hall', 0, 0, 10, -15000, 0, -7, 'clean_campaign',
 'SMALL DONORS PACK TOWN HALL',
 'Voters dropped five-dollar bills in coffee cans after the Mayor skipped donors.'),
(11022, 1102, 'Auction board seats to bidders', 0, 0, -6, 8000, 26000, 16, 'gala_payoffs',
 'LIMOS LINE MAYOR''S PENTHOUSE GALA',
 'Contractors sipped champagne upstairs while watchdogs demanded the guest list.'),
(11023, 1102, 'Give standard Chamber keynote', 0, 0, -2, 4000, 0, 0, NULL,
 'MAYOR PITCHES GROWTH AT CHAMBER',
 'Bankers and shop owners clapped through a safe twenty-minute speech.'),

-- Event 1201: Civil Rights Injunction (Callback: protest_crackdown)
(12011, 1201, 'Apologize, create police review board', 0, 0, 9, -15000, 0, -10, 'crackdown_atoned',
 'MAYOR CREATES POLICE REVIEW BOARD',
 'Judges dropped monitors after City Hall handed crowd rules to civilians.'),
(12012, 1201, 'Keep curfews near downtown polls', 0, 0, -7, 0, 15000, 14, 'curfew_enforced',
 'JUDGE SLAMS ELECTION-EVE CURFEWS',
 'Civil rights lawyers returned to court over barricades outside downtown polls.'),
(12013, 1201, 'Lift checkpoints, set later hearings', 0, 0, 1, 4000, 0, 0, NULL,
 'POLICE PULL BARRICADES BEFORE VOTE',
 'Cruisers hauled plaza sawhorses away before dawn while clerks set hearings.'),

-- Event 1202: Union Turnout Mobilization (Callback: clean_campaign, forbidden: protest_crackdown)
(12021, 1202, 'Run union shuttles, open monitors', 0, 0, 10, -15000, 0, -5, 'union_turnout',
 'UNION BUSES BOOST VOTER TURNOUT',
 'Trades halls fueled forty vans to haul shift workers to voting booths.'),
(12022, 1202, 'Have stewards pass street cash', 0, 0, -4, 0, 15000, 14, 'union_street_money',
 'MONITORS FLAG WARD CASH ENVELOPES',
 'Election clerks spotted ward stewards handing thick envelopes to canvassers.'),
(12023, 1202, 'Thank union, run normal buses', 0, 0, 3, 0, 0, 0, NULL,
 'TRADES COUNCIL BACKS MAYOR',
 'Union stewards urged families to hit the polls before morning shifts.'),

-- Event 1203: Televised Mayoral Debate
(12031, 1203, 'Cite audited record against critics', 55, 0, 10, 0, 0, -5, 'debate_won',
 'MAYOR PRESSES RECORD IN DEBATE',
 'Challengers stumbled on budget math while the incumbent ticked off paved miles.'),
(12032, 1203, 'Smear rivals with dark-money files', 0, 0, 4, -15000, 15000, 14, 'dirty_debate',
 'MUD FLYING DOMINATES FINAL DEBATE',
 'The Mayor waved unverified folders on live TV, sparking a shouting match.'),
(12033, 1203, 'Stick to safe continuity lines', 0, 0, 1, 4000, 0, 0, NULL,
 'CAUTIOUS DEBATE LEAVES RACE EVEN',
 'Both candidates dodged tough budget questions during a sleepy ninety-minute broadcast.'),

-- Event 1204: Election Eve Operations
(12041, 1204, 'Fund poll observers, free transit', 0, 20000, 9, -20000, 0, -6, 'fair_election',
 'FREE BUSES LIFT ELECTION TURNOUT',
 'Voters rode fare-free buses to polls watched by nonpartisan civic monitors.'),
(12042, 1204, 'Pay ward bosses street money', 0, 0, 6, -15000, 15000, 16, 'ward_machine',
 'MONITORS PROBE POLL STREET CASH',
 'Poll watchers filmed ward captains handing envelopes outside three precinct doors.'),
(12043, 1204, 'Keep normal hours, ballot escorts', 0, 0, 1, 4000, 0, 0, NULL,
 'BALLOTS ROLL IN WITHOUT INCIDENT',
 'Clerks reported smooth voting as police escorted sealed boxes to City Hall.'),
(12044, 1204, 'Host street fairs near polls', 45, 0, 4, -8000, 0, 0, 'fair_election',
 'CIDER STANDS DRAW LATE VOTERS',
 'Ward groups served hot cider outside school gyms to nudge evening commuters.'),

-- Event 205: Don Moretti's Waterfront Protection Offer (Month 2, Unconditional)
(2051, 205, 'Send state inspectors to yards', 0, 0, 7, -15000, 0, -6, 'mob_refused',
 'INSPECTORS RAID RIVERFRONT YARDS',
 'State racketeering agents marched past Moretti gates alongside city inspectors.'),
(2052, 205, 'Take envelope, exempt mob haulers', 0, 0, -6, 15000, 16000, 14, 'mob_pact',
 'MOB HAULERS SCORE FAST PERMITS',
 'Riverfront dump trucks cleared permits overnight without safety checks.'),
(2053, 205, 'Keep standard checks, skip meeting', 0, 0, 1, 4000, 0, 0, NULL,
 'CITY KEEPS STANDARD PIER CHECKS',
 'Building inspectors stayed on normal pier schedules with zero special exemptions.'),
(2054, 205, 'Split pier permits with cartel', 0, 0, -3, 8000, 11000, 9, 'mob_pact',
 'OUTSIDE BROKERS SPLIT PIER HAULING',
 'Local truckers grumbled after late-night fees handed half the docks away.'),

-- Event 604: Don Moretti Demands Port Warehouse Leases (Callback: mob_pact)
(6041, 604, 'Scrap deal and reopen bids', 0, 0, 6, -25000, -8000, -14, 'mob_broken',
 'MAYOR SCRAPS NO-BID PIER DEAL',
 'Port commissioners threw riverfront warehouse leases back onto open bidding.'),
(6042, 604, 'Give Pier Seven to Moretti', 0, 0, -8, 10000, 16000, 16, 'mob_warehouses',
 'MORETTI GROUP WINS PIER SEVEN',
 'Rival shippers cried foul after prime bays went to an unvetted outfit.'),
(6043, 604, 'Delay lease vote for review', 0, 0, -2, 3500, 0, 3, NULL,
 'PORT BOARD STALLS LEASE VOTE',
 'City lawyers called for a three-month review before signing pier papers.'),

-- Event 1003: Don Moretti Retaliatory Slowdown (Callback: mob_refused)
(10031, 1003, 'Use union haulers, police escorts', 0, 0, 8, -22000, 0, -5, 'mob_broken',
 'POLICE BREAK PAVING SUPPLY BLOCKADE',
 'Squad cars escorted union gravel trucks to finish street work on time.'),
(10032, 1003, 'Cut truce over night concrete', 0, 0, -6, 0, 16000, 14, 'mob_pact',
 'STALLED CONCRETE TRUCKS ROLL AGAIN',
 'Job-site breakdowns stopped overnight after City Hall reshuffled midnight subcontracts.'),
(10033, 1003, 'Reroute crews and save asphalt', 0, 0, -1, 4000, 0, 0, NULL,
 'CREWS STRETCH ASPHALT AMID DELAYS',
 'Engineers shifted patching crews onto bus routes while concrete lagged.'),

-- Event 304: Council Speaker Emergency Budget Deadlock (Month 3, Urgent)
(3041, 304, 'Back transit and clinic package', 0, 25000, 9, -25000, 0, -5, 'council_ally',
 'COUNCIL PASSES TRANSIT PACKAGE',
 'Buses and neighborhood clinics won fast funding after the Mayor broke the deadlock.'),
(3042, 304, 'Slip ward chairs a sweetener', 0, 0, -4, -10000, 16000, 12, 'council_bribed',
 'SNAP COUNCIL VOTE RAISES EYEBROWS',
 'Holdout council members flipped overnight after a closed-door hallway meeting.'),
(3043, 304, 'Table the vote, hold reserves', 0, 0, -1, 5000, 0, 0, NULL,
 'COUNCIL TABLES TRANSIT BUDGET BILL',
 'City Hall delayed new bus spending to keep spring reserves intact.'),

-- Event 605: Federal Prosecutor Council Subpoena (Callback: council_bribed, Urgent)
(6051, 605, 'Hand over council files today', 0, 0, 5, -15000, 0, -13, 'prosecutor_cooperated',
 'MAYOR HANDS RECORDS TO PROSECUTOR',
 'City Hall delivered unredacted ward memos before the federal deadline expired.'),
(6052, 605, 'Pay fixer to bury invoices', 0, 0, -6, -10000, 15000, 15, 'prosecutor_obstructed',
 'PROSECUTOR FLAGS MISSING WARD FILES',
 'Federal investigators demanded explanations after key council invoices vanished.'),
(6053, 605, 'Have city counsel seek delay', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY LAWYERS SEEK SUBPOENA DELAY',
 'Outside counsel filed procedural motions to slow the federal records review.'),

-- Event 805: Federal Prosecutor Grant Compliance Audit (Callback: sanitation_settled, Urgent)
(8051, 805, 'Sign full federal disclosure pledge', 0, 0, 7, 12000, 0, -8, 'federal_cleared',
 'CITY CLEARS FEDERAL GRANT AUDIT',
 'Clean union receipts unlocked twelve thousand in bonus federal transit aid.'),
(8052, 805, 'Skim consulting fee off grant', 0, 0, -6, 8000, 18000, 14, 'grant_skimmed',
 'WATCHDOGS QUESTION GRANT CONSULTING FEE',
 'Auditors spotted an unexplained broker payout wired off the federal transit check.'),
(8053, 805, 'Return disputed lines calmly', 0, 0, 1, 4000, 0, -2, NULL,
 'TREASURY SETTLES FEDERAL GRANT LINES',
 'Clerks trimmed disputed invoices and closed the federal review without drama.'),

-- Event 504: Civic Center Union Wage Showdown (Callback: union_ally)
(5041, 504, 'Defend union wages, cover gap', 0, 20000, 8, -20000, 0, -4, 'labor_champion',
 'MAYOR BACKS CIVIC CENTER CREWS',
 'City Hall covered overtime guarantees so union trades stayed on the Civic Center build.'),
(5042, 504, 'Cut wages for developer rebate', 0, 0, -7, 12000, 14000, 12, 'union_betrayed',
 'TRADES WALK OUT AFTER WAGE CUT',
 'Union halls picketed City Hall after builders won a quiet payroll rollback.'),
(5043, 504, 'Mediate phased bonus split', 0, 0, 2, 3000, 0, 0, NULL,
 'CITY BROKERS CIVIC CENTER TRUCE',
 'Contractors and trades signed a phased completion bonus with no extra tax burden.'),

-- Event 1103: Pier Seven Federal Container Seizure (Callback: mob_warehouses, Urgent)
(11031, 1103, 'Hand over Moretti pier ledgers', 0, 0, 5, -15000, -10000, -18, 'flipped_on_mob',
 'MAYOR COOPERATES IN PIER SEVEN PROBE',
 'City Hall turned over signed port manifests as federal marshals locked down Pier Seven.'),
(11032, 1103, 'Deny everything, shred dock copy', 0, 0, -8, -10000, 15000, 18, 'pier_obstructed',
 'FEDERAL AGENTS SUBPOENA PORT OFFICE',
 'Prosecutors widened the Pier Seven racketeering case after dock records went missing.'),
(11033, 1103, 'Blame port clerk, hold comment', 0, 0, -3, 3500, 0, 5, NULL,
 'CITY HALL BLAMES PIER PAPERWORK',
 'Aides pointed to clerical sign-offs while federal agents sealed two riverfront bays.');

-- ============================================================================
-- RUMORS (Hidden Corruption Heat Feedback Channel - Spec v2 Section 4.5 & 7)
-- Tiers: 20, 40, 60, 75
-- ============================================================================

INSERT INTO rumors (min_heat, headline, body) VALUES
(20, 'WHISPERS AT CITY HALL',
 'Clerks say a few city contracts cleared the desk faster than usual this month.'),
(40, 'WATCHDOGS DEMAND MAYOR''S FILES',
 'A civic group filed a records request for your meeting logs and vendor invoices.'),
(60, 'UNMARKED CARS AT FINANCE OFFICE',
 'Staffers saw federal agents carrying archive boxes out of the basement twice this week.'),
(75, 'GRAND JURY ISSUES SUBPOENAS',
 'Courthouse sources say prosecutors summoned two of your aides to testify behind closed doors.');

COMMIT;
