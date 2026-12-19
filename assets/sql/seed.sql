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
 'Welcome to the big chair, Mayor. Hate to start your morning with bills, but Main Street is chewed up with potholes and three paving crews are already waiting in the hall.',
 NULL, NULL, 0),
(102, 1, 2, 'Chronicle Editor', 'editor',
 'Morning, Mayor. The Press Club wants you at Monday''s breakfast. Tell me straight: are you opening the city''s contract books, or are we playing hide-and-seek all year?',
 NULL, NULL, 0),

-- MONTH 2 (Mutually Exclusive Chains from Month 1 + Core Events)
(201, 2, 1, 'Chronicle Editor', 'editor',
 'Cute trick on Main Street, Mayor. My copy boy pulled the papers on your cousin''s paving firm. It opened for business two hours before you wrote the check.',
 'corrupt_roads', NULL, 0),
(202, 2, 1, 'Labor Union Boss', 'union_boss',
 'My boys finished Main Street ahead of schedule and under budget, Mayor. Put that leftover money to work and let us train some Eastside kids on the trowels.',
 'honest_roads', NULL, 0),
(203, 2, 2, 'Community Activist', 'activist',
 'Mayor, heating pipes just blew in the Eastside towers! Mothers are boiling water on gas stoves to keep babies warm while the landlords hide behind their lawyers!',
 NULL, NULL, 1),
(204, 2, 3, 'City Treasurer', 'treasurer',
 'Our bond sale closes at four, Mayor. A Wall Street syndicate slipped me a note promising a fat side fee for you if we sign their overpriced paper.',
 NULL, NULL, 0),
(205, 2, 1, 'Don Moretti', 'mob_boss',
 'Lovely dinner you threw last month, Mayor. A man of taste appreciates smooth friends. Go easy on my riverfront trucks, and envelopes will find your desk.',
 'bought_press', 'honest_roads', 0),

-- MONTH 3 (Dock Thefts + Landlord Lawsuit / Council Budget Showdown + Casino Rezoning)
(301, 3, 1, 'Police Chief', 'police_chief',
 'Thieves hit four piers since Tuesday, Mayor. The dockers want extra squad cars on the night shift, and some wise guy already sent word he''d pay us to stay home.',
 NULL, NULL, 0),
(302, 3, 2, 'City Judge', 'judge',
 'Eastside tenants just put frozen pipes and your signed landlord waiver on my bench, Mayor. Either compel repairs today or explain why City Hall is stalling my court.',
 'slumlord_bribe', NULL, 0),
(304, 3, 2, 'Council Speaker', 'council_speaker',
 'We are deadlocked on the floor over emergency bus money, Mayor! The clerk calls the final roll in sixty seconds. Tell me which way to swing the gavel!',
 'eastside_heated', 'slumlord_bribe', 1),
(303, 3, 3, 'Victor Vance', 'developer',
 'Mayor, Riverside Park is wasted on squirrels and benches! Rezone it for my Grand River Casino, and my fattest retainer lands in your pocket before lunch.',
 NULL, NULL, 0),

-- MONTH 4 (Sunshine Subpoena vs Open-Press Audit + Reservoir + Traffic)
(401, 4, 1, 'City Judge', 'judge',
 'The Chronicle sued under the Sunshine Law for your sealed road vouchers, Mayor. My order is inked and waiting on your answer.',
 'reporter_blocked', NULL, 0),
(402, 4, 1, 'City Treasurer', 'treasurer',
 'Opening our ledgers paid off, Mayor. State examiners spotted an empty city garage on Fifth Street. We can rebuild it, sell the old trucks, or unload the land.',
 'open_press', 'reporter_blocked', 0),
(403, 4, 2, 'Community Activist', 'activist',
 'The chemical plant dumped runoff straight into our reservoir last night! People are running brown water out of kitchen taps right now, and the mill owner wants the lab sheets buried!',
 NULL, NULL, 1),
(404, 4, 3, 'Police Chief', 'police_chief',
 'Shopkeepers on Fifth Avenue are screaming at my beat cops over morning gridlock. We need new traffic lights, staggered shifts, or some kind of curb plan.',
 NULL, NULL, 0),

-- MONTH 5 (Clean Water / Union Wage Showdown + Sanitation Strike + Summer Harbor Festival)
(500, 5, 1, 'City Treasurer', 'treasurer',
 'Good news on the ledger, Mayor. That mill lawsuit settled for real money. Now a soda bottler wants cheap rights to South Ward water before the ink dries.',
 'clean_water', NULL, 0),
(504, 5, 1, 'Council Speaker', 'council_speaker',
 'Your youth trades program plays great in the wards, Mayor, but the big builders say they''ll walk off the Civic Center job unless we trim union wages. Watch your margins.',
 'union_ally', 'clean_water', 0),
(501, 5, 2, 'Labor Union Boss', 'union_boss',
 'My trash crews just parked thirty garbage trucks sideways across Broadway! Two men threw out their backs this week. Buy safe lifts right now or the whole street rots in the sun!',
 NULL, NULL, 1),
(502, 5, 3, 'Secretary', 'secretary',
 'Mayor, the waiting room is packed wall to wall! Caterers, brass bands, and a slick promoter are all fighting over the Summer Harbor Festival bids before five o''clock.',
 NULL, NULL, 0),

-- MONTH 6 (Harbor Customs / Prosecutor Council Probe + Developer Taxes + Heatwave)
(601, 6, 1, 'Police Chief', 'police_chief',
 'Ever since you pulled my cruisers off Pier Four, smuggling has tripled. Federal customs men are sitting in my precinct asking who signed that order.',
 'dock_kickback', NULL, 0),
(605, 6, 1, 'Federal Prosecutor', 'prosecutor',
 'A ward aide just flipped on your March budget payoff. Turn over every Council memo within the hour, or my marshals walk in with a warrant.',
 'council_bribed', NULL, 1),
(602, 6, 2, 'Victor Vance', 'developer',
 'Look, Mayor, three of my downtown towers fell a bit behind on city taxes. Scratch off the late penalties quietly, and I''ll keep my cranes swinging and your wallet happy.',
 NULL, NULL, 0),
(603, 6, 3, 'Community Activist', 'activist',
 'It''s a hundred degrees in the South Ward and the power grid is buckling! Elderly folks at the clinics are fainting while the factories down by the rail yard run full blast!',
 NULL, NULL, 1),
(604, 6, 1, 'Don Moretti', 'mob_boss',
 'You remember our handshake back in February, friend? The Port signs warehouse leases tonight. My boys expect Pier Seven without any noisy bidding.',
 'mob_pact', NULL, 0),

-- MONTH 7 (Reservoir Lawsuit vs Casino LLC Probe + Police Audit + River Bridge)
(701, 7, 1, 'City Judge', 'judge',
 'South Ward mothers filed a class-action suit over those sealed spring water tests, Mayor. Their chemists take the stand Monday unless you act.',
 'water_coverup', NULL, 0),
(702, 7, 1, 'Chronicle Editor', 'editor',
 'We traced two shell outfits behind that Riverside Casino straight to your treasurer''s post office box, Mayor. Presses roll at midnight. Got a quote?',
 'casino_approved', 'water_coverup', 0),
(703, 7, 2, 'Police Chief', 'police_chief',
 'An ethics board wants six months of precinct overtime slips and squad car receipts. Some of my captains are sweating. Do we open the cabinets?',
 NULL, NULL, 0),
(704, 7, 3, 'City Treasurer', 'treasurer',
 'Bad news from the engineers, Mayor. The main river bridge failed inspection. If we skip a real steel overhaul, autumn freight trucks could drop the whole span.',
 NULL, NULL, 0),

-- MONTH 8 (Mob Haulers Scandal vs Union School Roofs + Federal Grant Audit + State Auditors)
(801, 8, 1, 'Chronicle Editor', 'editor',
 'My photographer caught your mystery haulers dumping city garbage in Pine Creek marsh at two in the morning. Clear shots of the license plates, Mayor.',
 'mob_haulers', NULL, 0),
(802, 8, 1, 'Labor Union Boss', 'union_boss',
 'You stood by our sanitation boys in May, and we don''t forget a friend. My roofers will patch those leaking school roofs at cost if you give the word.',
 'sanitation_settled', 'mob_haulers', 0),
(805, 8, 2, 'Federal Prosecutor', 'prosecutor',
 'Federal grant examiners flagged your city union receipts. Sign full disclosure before five o''clock, or I freeze every dime of your transit aid.',
 'sanitation_settled', 'mob_haulers', 1),
(803, 8, 2, 'Community Activist', 'activist',
 'Parents and teachers are standing on the steps with buckets of brown rainwater from third-grade classrooms! School starts in three weeks and the roofs are rotting through!',
 NULL, 'sanitation_settled', 0),
(804, 8, 3, 'Secretary', 'secretary',
 'Mayor, state auditors just walked into the lobby without calling ahead! They''re heading for the voucher room right now, and some fixer on line two says he can shred the messy folders first!',
 NULL, NULL, 1),

-- MONTH 9 (Federal Wiretap Prosecutor + Freight Hub + Flooded Subway)
(901, 9, 1, 'Federal Prosecutor', 'prosecutor',
 'We have wiretaps tying City Hall extensions to that Pier Four leak. Accept a federal court monitor right now, or fight an indictment in open court.',
 'tipped_smugglers', NULL, 1),
(902, 9, 2, 'Victor Vance', 'developer',
 'My freight group wants that empty city rail lot for a giant trucking hub, Mayor. Skip the boring clean-air hearings, and I''ll wire top dollar tonight.',
 NULL, NULL, 0),
(903, 9, 3, 'Police Chief', 'police_chief',
 'Storm surge just flooded the subway tunnels at rush hour! Commuters are climbing onto station platforms in waist-deep water. We need heavy pumps on the tracks right now!',
 NULL, NULL, 1),

-- MONTH 10 (Shredded Vouchers Prosecutor + Whistleblower Clerk + Council Speaker Budget)
(1000, 10, 1, 'Federal Prosecutor', 'prosecutor',
 'City plumbers just pulled your shredded audit vouchers out of the basement drain. Answer this contempt order before noon.',
 'files_shredded', NULL, 1),
(1001, 10, 2, 'Chronicle Editor', 'editor',
 'An angry clerk from your finance office is sitting across my desk right now with photocopied contract memos. Typesetters lock the Sunday front page in ten minutes. Talk now or we print!',
 NULL, NULL, 1),
(1002, 10, 3, 'Council Speaker', 'council_speaker',
 'Two months till Election Day, Mayor. Ward bosses are watching this last budget close. Do we spend on clinics to win votes, freeze hiring, or cash out city lots?',
 NULL, NULL, 0),
(1003, 10, 2, 'Don Moretti', 'mob_boss',
 'Funny thing, Mayor. Every concrete mixer headed for your street projects keeps blowing a tire. Ready to have a polite chat about asphalt before November?',
 'mob_refused', NULL, 0),

-- MONTH 11 (Salvage Pumps / Pier Seven Federal Seizure + Civic Square Protests + Grand Hotel Gala)
(1100, 11, 1, 'Labor Union Boss', 'union_boss',
 'Those painted-over junkyard subway pumps you bought just blew their seals in the freeze! Ten thousand commuters are stuck underground in the dark. Fix this now!',
 'salvage_pumps', NULL, 1),
(1103, 11, 1, 'Federal Prosecutor', 'prosecutor',
 'Customs just cracked open a Moretti container at Pier Seven with your signature on the warehouse lease. Flip on him right now, or I name you in the indictment.',
 'mob_warehouses', 'salvage_pumps', 1),
(1101, 11, 2, 'Police Chief', 'police_chief',
 'Three thousand protesters just packed Civic Square and news cameras are rolling live! My line is holding for now, Mayor. Give me an order before somebody gets hurt!',
 NULL, NULL, 1),
(1102, 11, 3, 'Secretary', 'secretary',
 'The Grand Hotel ballroom is packed with big donors and ward captains, Mayor. Every single table asked me to pass you a private note before they open their checkbooks.',
 NULL, NULL, 0),

-- MONTH 12 (Crackdown Injunction vs Union Turnout Mobilization + Debate + Election Eve)
(1201, 12, 1, 'City Judge', 'judge',
 'Civil rights counsel filed an emergency injunction over last month''s Civic Square batons, Mayor. My ruling drops at sunrise.',
 'protest_crackdown', NULL, 0),
(1202, 12, 1, 'Labor Union Boss', 'union_boss',
 'Word got around that you told the Grand Hotel lobbyists to take a hike, Mayor. My union halls want to run free voter buses all day tomorrow.',
 'clean_campaign', 'protest_crackdown', 0),
(1203, 12, 2, 'Community Activist', 'activist',
 'The televised mayoral debate goes live in five minutes! The crowd outside is chanting about city bills and backroom favors. Tell me right now how you''re walking onto that stage!',
 NULL, NULL, 1),
(1204, 12, 3, 'Police Chief', 'police_chief',
 'Polls open at sunrise, Mayor. Precinct captains are ringing my desk off the hook about ballot guards and voter shuttles. What''s the call?',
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
(1011, 101, 'Hire union crews to pave it right!', 0, 40000, 10, -40000, 0, -6, 'honest_roads',
 'UNION CREWS REPAVE MAIN STREET',
 'Steamrollers hit Main Street before breakfast after City Hall signed an open union paving contract.'),
(1012, 101, 'Hand the job to my cousin!', 0, 0, -6, -30000, 18000, 15, 'corrupt_roads',
 'MAYOR''S COUSIN WINS RUSHED ROAD DEAL',
 'County filings show the winning paving company opened its doors two hours before picking up the city check.'),
(1013, 101, 'Just patch the worst holes cheap.', 0, 0, -2, 4000, 0, 0, NULL,
 'CREWS PATCH MAIN STREET ON THE CHEAP',
 'Road crews shoveled cold tar into the deepest ruts while side-street drivers rattled over loose brick.'),
(1014, 101, 'Split the asphalt bill with shops.', 0, 15000, 5, -12000, 0, -2, 'honest_roads',
 'MERCHANTS SPLIT MAIN STREET PAVING',
 'Downtown store owners chipped in half the paving bill to keep delivery trucks and shoppers rolling.'),

-- Event 102: Press Club Briefing
(1021, 102, 'Open the books and take questions!', 0, 0, 8, -10000, 0, -6, 'open_press',
 'MAYOR OPENS CITY CONTRACT BOOKS',
 'Reporters walked out of the Press Club with stacked invoice copies and a promise of weekly briefings.'),
(1022, 102, 'Wine and dine the paper owners instead.', 0, 0, 3, -25000, 14000, 14, 'bought_press',
 'STEAK DINNER CHARMS MEDIA OWNERS',
 'Publishers praised the Mayor over cigars at the Regency Club while beat reporters stood outside in the rain.'),
(1023, 102, 'Send a short memo and skip breakfast.', 0, 0, 1, 4000, 0, 0, NULL,
 'MAYOR SKIPS PRESS CLUB BREAKFAST',
 'Aides dropped a two-page statement on the Press Club lectern and hurried back to City Hall without taking questions.'),

-- Event 201: Paving Shell Company Exposed (Callback: corrupt_roads)
(2011, 201, 'Kill the deal and pay it back!', 0, 0, 6, -20000, -10000, -14, 'roads_cleaned',
 'MAYOR SCRAPS COUSIN''S ROAD DEAL',
 'City Hall tore up the no-bid paving contract at noon and posted fresh open bids on the clerk''s board.'),
(2012, 201, 'Hire a fixer to shut reporters down.', 0, 0, -5, -10000, 16000, 14, 'reporter_blocked',
 'CITY HALL LOCKS OUT CHRONICLE DESK',
 'A hired mouthpiece stonewalled every public records request at the clerk''s counter all week.'),
(2013, 201, 'Blame a clerk and black out the pages.', 0, 0, -2, 3500, 0, 4, NULL,
 'AIDES BLAME CLERK FOR BLACKED-OUT FILES',
 'City Hall handed reporters heavily inked copies and promised tighter filing rules next quarter.'),

-- Event 202: Union Trades Partnership (Callback: honest_roads)
(2021, 202, 'Back the Eastside youth trade crews!', 0, 25000, 10, -25000, 0, -5, 'union_ally',
 'UNION MASONS TRAIN EASTSIDE TEENS',
 'Local bricklayers signed on thirty neighborhood teenagers to rebuild cracked Eastside sidewalks this spring.'),
(2022, 202, 'Steer supply orders to my donors.', 0, 0, -4, 8000, 18000, 13, 'union_kickback',
 'CAMPAIGN DONORS WIN TRADE ORDERS',
 'Rival lumber yards cried foul after every city cement and timber order went to big campaign backers.'),
(2023, 202, 'Keep the leftover cash in the vault.', 0, 0, 2, 5000, 0, 0, NULL,
 'ROAD SAVINGS GO STRAIGHT TO VAULT',
 'The Treasurer parked leftover Main Street paving cash safely inside the city rainy-day fund.'),

-- Event 203: Eastside Heating Pipes
(2031, 203, 'Send city boiler crews right now!', 0, 0, 10, -35000, 0, -5, 'eastside_heated',
 'CREWS RESTORE EASTSIDE TOWER HEAT',
 'City pipefitters worked under floodlights through the freeze until radiators hissed back to life by dawn.'),
(2032, 203, 'Take the landlords'' quiet fee and wait.', 0, 0, -8, 10000, 16000, 14, 'slumlord_bribe',
 'EASTSIDE SHIVERS AFTER SECRET WAIVER',
 'Tenants packed the hallway outside City Hall after learning a closed-door waiver froze boiler fines.'),
(2033, 203, 'Open school gyms as warming shelters.', 0, 0, 1, 4000, 0, 0, NULL,
 'SCHOOL GYMS OPEN FOR FREEZING TENANTS',
 'Church volunteers poured hot coffee beside rows of canvas cots while landlords traded blame in the press.'),

-- Event 204: Municipal Bond Auction
(2041, 204, 'Go with the local credit union!', 45, 0, 6, 18000, 0, -5, 'clean_bonds',
 'LOCAL CREDIT UNION WINS BOND SALE',
 'City bankers applauded after the Mayor skipped Wall Street fees and signed a lean local bond rate.'),
(2042, 204, 'Take the Wall Street kickback.', 0, 0, -4, 5000, 21000, 15, 'corrupt_bonds',
 'HIGH FEES MAR CITY BOND SALE',
 'Civic accountants asked why City Hall paid luxury Wall Street commissions on routine municipal bonds.'),
(2043, 204, 'Extend the old city loans for now.', 0, 0, -1, 4000, 0, 0, NULL,
 'TREASURY EXTENDS SHORT-TERM LOANS',
 'Finance clerks renewed expiring city notes for another season to dodge fresh bank underwriting fees.'),

-- Event 301: Riverfront Dock Thefts
(3011, 301, 'Put patrol boats and floodlights on the piers!', 0, 0, 9, -30000, 0, -6, 'harbor_secured',
 'HARBOR PATROLS CLEAR PIER THIEVES',
 'New floodlights and midnight police launches drove cargo thieves off the riverfront within forty-eight hours.'),
(3012, 301, 'Pull Pier Four cops and take the cash.', 0, 0, -6, 0, 21000, 16, 'dock_kickback',
 'NIGHT CRUISERS VANISH FROM PIER FOUR',
 'Longshoremen say police patrols stopped rolling past Pier Four after midnight without a word from headquarters.'),
(3013, 301, 'Tell warehouse owners to hire guards.', 0, 0, -2, 4000, 0, 0, NULL,
 'SHIPPERS BILLED FOR PRIVATE PIER GUARDS',
 'Port rules now require warehouse owners to post their own watchmen at every riverfront gate.'),

-- Event 302: Emergency Housing Writ (Callback: slumlord_bribe)
(3021, 302, 'Back the tenants and force repairs!', 0, 0, 7, -20000, 0, -11, 'court_reformed',
 'JUDGE ORDERS LANDLORD BOILER FIX',
 'City Hall dropped its objections in court, forcing apartment owners to install new boilers by Friday.'),
(3022, 302, 'Have city lawyers stall the judge.', 0, 0, -6, -5000, 14000, 13, 'court_obstructed',
 'CITY LAWYERS STALL HEATING HEARING',
 'Eastside families walked out of the courtroom in disgust after city attorneys asked for another delay.'),
(3023, 302, 'Move the fight to closed talks.', 0, 0, -2, 3500, 0, 3, NULL,
 'BOILER DISPUTE SENT TO CLOSED TALKS',
 'The judge pushed landlords and housing inspectors behind closed doors while keeping daily fines active.'),

-- Event 303: Riverside Park Rezoning
(3031, 303, 'Keep the park and build walking paths!', 0, 25000, 10, -25000, 0, -5, 'park_saved',
 'CHARTER SAVES RIVERSIDE PARK',
 'Neighborhood families strolled along freshly lit oak paths after the Mayor locked the park against builders.'),
(3032, 303, 'Approve Vance''s casino and take my cut!', 0, 0, -9, 22000, 24000, 16, 'casino_approved',
 'CROWDS JEER RIVERSIDE CASINO VOTE',
 'Pickets rattled signs outside Council chambers after a snap vote cleared riverfront oaks for Vance''s casino.'),
(3033, 303, 'Rent one corner for weekend markets.', 0, 0, -2, 5000, 0, 0, NULL,
 'WEEKEND PRODUCE MARKET OPENS AT PARK',
 'Truck farmers set up canvas stalls on a paved park corner, bringing steady permit fees into City Hall.'),
(3034, 303, 'Let arts donors rebuild the bandshell.', 50, 0, 5, 16000, 0, -2, 'park_saved',
 'DONORS REBUILD RIVERSIDE BANDSHELL',
 'Local music patrons paid to restore the park stage in exchange for brass plaques along the steps.'),

-- Event 401: Sunshine Law Subpoena (Callback: reporter_blocked)
(4011, 401, 'Obey the judge and hand over files.', 0, 0, 7, 0, 0, -12, 'subpoena_complied',
 'COURT FORCES PAVING FILE RELEASE',
 'The Chronicle printed full vendor invoices on page two after City Hall complied with the Sunshine order.'),
(4012, 401, 'Pay private lawyers to fight the order!', 0, 0, -4, -20000, 0, 13, 'subpoena_fought',
 'TAX DOLLARS FIGHT RECORDS ORDER',
 'Taxpayers footed a twenty-thousand-dollar bill to outside attorneys trying to keep paving receipts locked up.'),
(4013, 401, 'Hand the judge brief notes in private.', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY HANDS JUDGE SEALED PAVING NOTES',
 'City attorneys turned in typed summaries under seal while reporters pressed for raw check stubs.'),

-- Event 402: Surplus Vehicle Depot (Callback: open_press, forbidden: reporter_blocked)
(4021, 402, 'Turn the old garage into a trade school!', 0, 25000, 10, -25000, 0, -6, 'trade_school',
 'FIFTH STREET GARAGE BECOMES TRADE SCHOOL',
 'Neighborhood teenagers are learning welding and shop wiring inside the sunlit bays of the old city depot.'),
(4022, 402, 'Sell the lot cheap to a friend''s firm.', 0, 0, -5, 10000, 18000, 14, 'depot_flip',
 'BARGAIN GARAGE SALE DRAWS SCRUTINY',
 'Deed clerks noticed an unknown holding company bought the prime Fifth Street depot for half its value.'),
(4023, 402, 'Auction the old trucks and lease the lot.', 0, 0, 3, 18000, 0, -2, NULL,
 'TRUCK AUCTION PADS CITY TREASURY',
 'Bidders packed the motor pool lot to buy retired dump trucks, bringing fresh cash into city reserves.'),

-- Event 403: Reservoir Contamination
(4031, 403, 'Install filters now and sue the plant!', 50, 35000, 12, -32000, 0, -7, 'clean_water',
 'CITY ADDS FILTERS AND SUES MILL',
 'Water crews bolted carbon scrubbers in place overnight while city lawyers slapped the chemical plant with a lawsuit.'),
(4032, 403, 'Bury the lab sheets for a payout.', 0, 0, -8, 8000, 18000, 15, 'water_coverup',
 'FAMILIES BOIL BROWN TAP WATER',
 'South Ward kitchens smelled of sulfur all morning while City Hall kept water lab reports under lock and key.'),
(4033, 403, 'Warn folks to boil water and flush mains.', 0, 0, 1, 4000, 0, 0, NULL,
 'BOIL NOTICE ISSUED AFTER MILL RUNOFF',
 'Water crews cranked open street hydrants all weekend to flush factory runoff out of the city mains.'),
(4034, 403, 'Cut a quiet cleanup deal with the mill.', 0, 0, -4, 4000, 10000, 8, 'water_coverup',
 'BOARD SIGNS CLOSED MILL CLEANUP PACT',
 'Utility commissioners skipped public hearings and let the factory write its own cleanup schedule.'),

-- Event 404: Downtown Traffic Gridlock
(4041, 404, 'Wire up timed downtown traffic lights!', 0, 0, 8, -30000, 0, -4, 'smart_traffic',
 'TIMED SIGNALS CLEAR FIFTH AVENUE',
 'Morning commuters shaved ten minutes off the crawl downtown after electricians synced every signal along Fifth.'),
(4042, 404, 'Sell special curb passes to friends.', 0, 0, -5, 10000, 18000, 13, 'curb_racket',
 'DRIVERS BLAST CURB STICKER RACKET',
 'Small grocers fumed after politically connected truck fleets grabbed every yellow loading zone downtown.'),
(4043, 404, 'Stagger city shifts to thin the rush.', 0, 0, 1, 4000, 0, 0, NULL,
 'STAGGERED HOURS EASE BRIDGE TRAFFIC',
 'City Hall shifted clerk arrival times by thirty minutes to keep morning buses moving across the river bridge.'),

-- Event 500: Clean Water Court Settlement & Bottling Plant (Callback: clean_water)
(5001, 500, 'Spend the payout on South Ward pipes!', 0, 0, 10, -15000, 0, -6, 'south_ward_parks',
 'MILL PAYOUT BUYS NEW SOUTH WARD PIPES',
 'Settlement checks from the factory lawsuit will replace lead water mains and cracked park fountains across the South Ward.'),
(5002, 500, 'Sell the bottler cheap water rights.', 0, 0, -5, 12000, 20000, 15, 'aquifer_sold',
 'BOTTLER WINS SWEETHEART WATER LEASE',
 'Council critics questioned why a soda bottler got discount reservoir water right after taxpayers paid for new filters.'),
(5003, 500, 'Bank the settlement in city reserves.', 0, 0, 2, 18000, 0, -2, NULL,
 'FACTORY PAYOUT BOOSTS CITY RESERVES',
 'The Treasurer deposited the entire reservoir settlement straight into the city emergency vault.'),

-- Event 501: Sanitation Strike
(5011, 501, 'Buy the safety lifts and clear Broadway!', 0, 0, 11, -35000, 0, -5, 'sanitation_settled',
 'TRASH CREWS WIN HYDRAULIC LIFTS',
 'Garbage trucks rolled off Broadway before supper after the Mayor signed orders for safe hydraulic lifts.'),
(5012, 501, 'Bring in non-union haulers for a cut.', 0, 0, -8, -20000, 20000, 15, 'mob_haulers',
 'UNMARKED TRUCKS DUMP NEAR MARSH',
 'Unlicensed haulers cleared Broadway at dawn, then dumped reeking loads along the edge of county wetlands.'),
(5013, 501, 'Offer overtime pay while we talk.', 0, 0, 1, 4000, 0, 0, NULL,
 'TRASH PICKUPS RESUME UNDER TRUCE',
 'Drivers climbed back into their cabs for emergency overtime while union leaders met with City Hall negotiators.'),
(5014, 501, 'Make downtown towers pay the lift fee.', 45, 0, 6, 8000, 0, -2, 'sanitation_settled',
 'COMMERCIAL FEE PAYS FOR TRUCK LIFTS',
 'Office towers and hotels will cover new sanitation lifts through a small commercial hauling surcharge.'),

-- Event 502: Summer Harbor Festival
(5021, 502, 'Keep it free with local food stands!', 0, 0, 9, -25000, 0, -4, 'free_festival',
 'CROWDS PACK FREE HARBOR FAIR',
 'Neighborhood hot-dog carts and brass bands drew record crowds along the sunlit piers all afternoon.'),
(5022, 502, 'Sell the whole pier to one promoter.', 0, 0, -6, 10000, 16000, 14, 'festival_graft',
 'FAMILIES BALK AT HIGH FAIR PRICES',
 'Local diners were locked out of the harbor after one out-of-town promoter bought exclusive food rights.'),
(5023, 502, 'Run a modest parade on booth fees.', 0, 0, -2, 6000, 0, 0, NULL,
 'HARBOR PARADE STAYS IN THE BLACK',
 'Modest vendor permits covered police overtime and street sweepers for a quiet Sunday march.'),

-- Event 601: Federal Customs Inquiry at the Docks (Callback: dock_kickback)
(6011, 601, 'Join the federal raid and restore patrols!', 0, 0, 4, -20000, 0, -14, 'customs_assisted',
 'POLICE JOIN FEDERAL PIER SWEEP',
 'City launches joined federal customs agents to raid three riverfront sheds and put night cruisers back on the docks.'),
(6012, 601, 'Tip off the smugglers for a payoff.', 0, 0, -5, 0, 22000, 19, 'tipped_smugglers',
 'AGENTS RAID EMPTY PIER WAREHOUSES',
 'Customs men cut padlocks at Pier Four at dawn and found nothing but swept concrete and warm coffee mugs.'),
(6013, 601, 'Transfer the captain and blame schedules.', 0, 0, -2, 3500, 0, 4, NULL,
 'HARBOR CAPTAIN MOVED AFTER PIER ROW',
 'Police brass reassigned the waterfront commander and blamed mixed radio logs for the missing patrols.'),

-- Event 602: Overdue Developer Taxes
(6021, 602, 'Lock his buildings and collect every dime!', 55, 0, 8, 32000, 0, -6, 'tax_enforced',
 'MARSHALS COLLECT OVERDUE TOWER TAXES',
 'Homeowners cheered as city marshals taped tax liens across the brass doors of three luxury downtown towers.'),
(6022, 602, 'Erase Vance''s penalties for a fee.', 0, 0, -7, -15000, 24000, 16, 'tax_amnesty_bribe',
 'VANCE SCORES SECRET TAX WAIVER',
 'Leaked tax rolls show City Hall wiped steep late fees off the books for three major downtown buildings.'),
(6023, 602, 'Put Vance on a standard payment plan.', 0, 0, -1, 12000, 0, 0, NULL,
 'BUILDERS SIGN BACK-TAX PAYMENT PLAN',
 'Delinquent tower owners began sending monthly catch-up checks with standard interest tacked on.'),

-- Event 603: Summer Heatwave Power Grid
(6031, 603, 'Rush generators to the clinics now!', 0, 0, 10, -32000, 0, -4, 'grid_protected',
 'GENERATORS COOL SOUTH WARD CLINICS',
 'Public works crews hauled diesel generators onto clinic sidewalks before afternoon heat topped a hundred degrees.'),
(6032, 603, 'Keep factory power on for a kickback.', 0, 0, -10, 10000, 18000, 14, 'rolling_blackouts',
 'HOMES GO DARK WHILE FACTORIES HUM',
 'South Ward families fanned themselves on dark porches while industrial plants blazed under bright floodlights.'),
(6033, 603, 'Cut air conditioning in office towers.', 0, 0, -2, 4000, 0, 0, NULL,
 'DOWNTOWN TOWERS DIM IN HEATWAVE',
 'City engineers ordered downtown office skyscrapers to raise thermostats and spare neighborhood transformers.'),

-- Event 701: Reservoir Lawsuit Injunction (Callback: water_coverup)
(7011, 701, 'Release the water tests and open clinics!', 0, 0, 8, -30000, 0, -14, 'water_remediated',
 'CITY UNSEALS TESTS, OPENS CLINICS',
 'South Ward parents received the spring lab reports along with free checkups at two neighborhood clinics.'),
(7012, 701, 'Hire tough lawyers to block the chemists.', 0, 0, -6, -15000, 0, 13, 'water_litigated',
 'TAX CASH FIGHTS SOUTH WARD PARENTS',
 'Courtroom benches groaned as outside city lawyers tried to keep water chemists off the witness stand.'),
(7013, 701, 'Agree to routine water checks instead.', 0, 0, -2, 4000, 0, 3, NULL,
 'CITY AGREES TO SEASONAL WATER CHECKS',
 'Lawyers signed off on quarterly reservoir testing without admitting blame for the spring spill.'),

-- Event 702: Casino Offshore Deed Probe (Callback: casino_approved, forbidden: water_coverup)
(7021, 702, 'Freeze the casino and audit the deeds!', 0, 0, 6, -20000, 0, -12, 'casino_frozen',
 'MAYOR HALTS CASINO FOR DEED AUDIT',
 'Bulldozers sat silent along the riverfront after reporters linked shell owners to the Mayor''s campaign box.'),
(7022, 702, 'Buy off the paper with city ad money.', 0, 0, -4, -10000, 16000, 14, 'press_paid_off',
 'RIVAL PAPER EXPOSES AD-MONEY OFFER',
 'Newsroom sources leaked an offer to steer city ad contracts in return for spiking the casino story.'),
(7023, 702, 'Claim ignorance and let builders roll.', 0, 0, -2, 3500, 0, 4, NULL,
 'MAYOR DODGES CASINO SHELL QUESTIONS',
 'City spokesmen told reporters the zoning board inspects blueprints, not post office boxes.'),

-- Event 703: Police Overtime & Procurement Audit
(7031, 703, 'Bring in an outside inspector!', 50, 0, 9, 8000, 0, -10, 'police_audited',
 'INSPECTOR CLEANS UP POLICE OVERTIME',
 'An independent auditor cut phantom overtime claims across three precincts and returned unused payroll to the vault.'),
(7032, 703, 'Pad the cruiser bills and split the cash.', 0, 0, -5, -20000, 20000, 15, 'precinct_skim',
 'AUDITORS SPOT OVERPRICED SQUAD CARS',
 'City receipts showed headquarters paid nearly double sticker price for a fleet of unmarked sedans.'),
(7033, 703, 'Cap precinct overtime quietly in-house.', 0, 0, -1, 4000, 0, 0, NULL,
 'POLICE CHIEFS CAP OVERTIME SHIFTS',
 'Precinct captains tightened weekly shift rosters to keep police payroll inside the summer budget.'),

-- Event 704: River Bridge Structural Retrofit
(7041, 704, 'Bring in ironworkers for new steel!', 0, 45000, 11, -42000, 0, -5, 'bridge_rebuilt',
 'IRONWORKERS REBUILD MAIN RIVER BRIDGE',
 'Steel crews riveted fresh girders beneath the main river span before heavy autumn freight rolled in.'),
(7042, 704, 'Slap on cheap mortar and pocket the rebate.', 0, 0, -6, -20000, 21000, 15, 'shoddy_bridge',
 'ENGINEER BLASTS CHEAP BRIDGE PATCH',
 'A city inspector warned that fresh concrete paint was hiding rusted bolts under the river bridge.'),
(7043, 704, 'Charge freight trucks a night bridge toll.', 0, 0, -2, 10000, 0, 0, NULL,
 'FREIGHT TRUCKS PAY NIGHT BRIDGE TOLL',
 'Heavy rigs now drop coins at midnight toll booths to slow deck wear and pad road funds.'),
(7044, 704, 'Make the railroads split the steel bill.', 50, 15000, 5, -10000, 0, -2, 'bridge_rebuilt',
 'RAILROADS SPLIT BRIDGE STEEL BILL',
 'Freight lines agreed to pay half the bridge overhaul in exchange for reserved midnight crossing windows.'),

-- Event 801: Midnight Wetland Dumping Scandal (Callback: mob_haulers)
(8011, 801, 'Seize their trucks and clean Pine Creek!', 0, 0, 7, -30000, 0, -12, 'marsh_cleaned',
 'POLICE SEIZE ROGUE GARBAGE FLEET',
 'City crews pulled soggy trash out of Pine Creek marsh while police padlocked the hauler''s garage.'),
(8012, 801, 'Blame the drivers and cut a quiet fine.', 0, 0, -6, -10000, 15000, 13, 'dumping_coverup',
 'PINE CREEK DUMPING PROBE FIZZLES',
 'Neighbors fumed after City Hall blamed hired drivers and let the hauling bosses off with a quiet fine.'),
(8013, 801, 'Hit the company with cleanup tickets.', 0, 0, -2, 4000, 0, 3, NULL,
 'CITY FINES HAULER OVER MARSH TRASH',
 'Code officers slapped the trucking firm with steep fines and a thirty-day cleanup order.'),

-- Event 802: Union Volunteer School Roof Repairs (Callback: sanitation_settled, forbidden: mob_haulers)
(8021, 802, 'Hire the union roofers right away!', 0, 20000, 12, -20000, 0, -6, 'schools_fixed',
 'UNION CREWS SEAL LEAKING SCHOOL ROOFS',
 'Teachers stacked away hallway rain buckets as union roofers laid hot tar over twelve neighborhood schools.'),
(8022, 802, 'Rent overpriced tin trailers from a pal.', 0, 0, -8, -20000, 18000, 15, 'portable_scandal',
 'PARENTS FUME AT TIN SCHOOL TRAILERS',
 'Angry mothers packed the school board meeting after officials rented drafty tin trailers instead of fixing roofs.'),
(8023, 802, 'Team up volunteers with state grant money.', 0, 0, 3, 8000, 0, 0, NULL,
 'VOLUNTEERS AND GRANTS PATCH SCHOOLS',
 'Weekend carpenters worked alongside district crews to seal leaky gym roofs before the first bell.'),

-- Event 803: School Roof Repairs Rally (Unconditional except forbidden: sanitation_settled)
(8031, 803, 'Fix every school roof before fall!', 0, 0, 11, -35000, 0, -5, 'schools_fixed',
 'FRESH SCHOOL ROOFS READY FOR FALL',
 'Contractors stripped rotted shingles off twelve schools just days before yellow buses rolled out.'),
(8032, 803, 'Lease pricey trailers from my buddy.', 0, 0, -7, -25000, 18000, 15, 'portable_scandal',
 'PRICEY TRAILERS ANGER SCHOOL PARENTS',
 'County records showed the board leased trailers from a campaign donor instead of hiring local roofers.'),
(8033, 803, 'Double up classrooms and use state grants.', 0, 0, -2, 5000, 0, 0, NULL,
 'SCHOOLS DOUBLE UP ROOMS FOR REPAIRS',
 'Principals combined homerooms so state grant money could patch the worst main-building leaks.'),

-- Event 804: Unannounced State Auditors
(8041, 804, 'Unlock every cabinet and welcome them!', 0, 0, 7, 0, 0, -10, 'audit_welcomed',
 'STATE AUDITORS PRAISE OPEN BOOKS',
 'State examiners wrapped their surprise check in two days after clerks wheeled out every ledger box.'),
(8042, 804, 'Tell the fixer to shred the messy folders!', 0, 0, -6, -15000, -5000, -10, 'files_shredded',
 'MYSTERY FLOOD RUINS AUDIT BOXES',
 'City clerks blamed a burst basement pipe for soaking six cartons of receipts hours before auditors arrived.'),
(8043, 804, 'Give them totals and ask for extra time.', 0, 0, -2, 3500, 0, 3, NULL,
 'CITY ASKS AUDITORS FOR EXTRA MONTH',
 'Treasury aides handed state inspectors summary sheets and requested thirty extra days to pull raw vouchers.'),

-- Event 901: Federal Wiretap & Receiver Motion (Callback: tipped_smugglers)
(9011, 901, 'Take the monitor and hand over phone logs.', 0, 0, 2, -15000, 0, -15, 'monitor_accepted',
 'FEDERAL MONITOR MOVES INTO CITY HALL',
 'The Mayor surrendered switchboard logs to a federal monitor in order to stop a full court takeover.'),
(9012, 901, 'Use city money to fight the wiretaps!', 0, 0, -5, -25000, 0, 13, 'wiretap_fought',
 'MAYOR FIGHTS WIRETAPS ON TAXPAYERS',
 'Defense lawyers burned twenty-five thousand in public cash trying to keep customs recordings out of court.'),
(9013, 901, 'Put city counsel in charge and say nothing.', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY ATTORNEY TAKES OVER PIER PROBE',
 'City Hall referred all grand jury questions to the law department while aides walked past reporters in silence.'),

-- Event 902: Automated Freight Hub Lease
(9021, 902, 'Demand clean trucks and local hires!', 55, 0, 9, 20000, 0, -5, 'green_freight',
 'FREIGHT HUB PLEDGES NEIGHBORHOOD JOBS',
 'Vance''s rail group signed a clean-air pact and guaranteed half the yard jobs to neighborhood workers.'),
(9022, 902, 'Skip the hearings and take Vance''s fee!', 0, 0, -8, 20000, 26000, 16, 'freight_bribe',
 'MIDNIGHT VOTE CLEARS DIESEL FREIGHT HUB',
 'South Ward homeowners filed suit after City Hall waived air-quality hearings behind closed doors.'),
(9023, 902, 'Rent the lot for quiet storage sheds.', 0, 0, -2, 10000, 0, 0, NULL,
 'CITY LEASES RAIL LOT FOR STORAGE',
 'City Hall collected steady rent from quiet warehouse sheds while keeping heavy diesel rigs off local streets.'),

-- Event 903: Flooded Subway Tunnels
(9031, 903, 'Buy heavy pumps and refund riders!', 0, 0, 10, -35000, 0, -4, 'subway_pumped',
 'HEAVY PUMPS CLEAR FLOODED SUBWAY',
 'Industrial pumps drained the downtown loop by sunrise and token booths handed stranded riders free passes.'),
(9032, 903, 'Bill for new pumps, drop in scrap ones!', 0, 0, -7, -20000, 20000, 15, 'salvage_pumps',
 'MECHANICS SPOT JUNK PUMPS IN SUBWAY',
 'Transit workers scraped fresh blue paint off newly delivered pumps and found scrapyard serial tags underneath.'),
(9033, 903, 'Send fire trucks and run shuttle buses.', 0, 0, 1, 4000, 0, 0, NULL,
 'FIRE PUMPERS DRAIN SUBWAY STAIRS',
 'Firefighters ran canvas hoses down subway entrances while extra city buses ferried damp commuters downtown.'),

-- Event 1000: Shredded Vouchers Found in Basement Drain (Callback: files_shredded)
(10001, 1000, 'Fire the fixer and rebuild the books!', 0, 0, 5, -20000, 0, -12, 'shredding_confessed',
 'ACCOUNTANTS REBUILD PULPED VOUCHERS',
 'Outside accountants spent the week piecing wet paper strips back together after City Hall fired its fixer.'),
(10002, 1000, 'Pay the janitor to burn those bags!', 0, 0, -5, -10000, 14000, 17, 'drain_evidence_burned',
 'GRAND JURY PROBES VANISHED PAPER BAGS',
 'Federal prosecutors summoned City Hall janitors after bagged voucher scraps disappeared from basement storage.'),
(10003, 1000, 'Blame the boiler and send bank slips.', 0, 0, -2, 3500, 0, 5, NULL,
 'CITY BLAMES OLD BOILER FOR RECEIPTS',
 'Clerks delivered bank statements to state examiners in place of ruined basement receipt boxes.'),

-- Event 1001: Disgruntled Clerk Memos at News Desk
(10011, 1001, 'Print them all and protect the clerk!', 50, 0, 8, 0, 0, -10, 'whistleblower_protected',
 'MAYOR BACKS WHISTLEBLOWER CLERK',
 'City Hall urged the Chronicle to publish the leaked memos and created an office to shield honest clerks.'),
(10012, 1001, 'Pay the clerk off to stay quiet!', 0, 0, -5, -20000, 15000, 14, 'clerk_hushed',
 'FINANCE CLERK QUITS AND LEAVES TOWN',
 'The finance clerk who brought contract memos to the Chronicle resigned at dawn and vanished without comment.'),
(10013, 1001, 'Call them rough drafts and show minutes.', 0, 0, -2, 3500, 0, 4, NULL,
 'MAYOR CALLS LEAKED MEMOS ROUGH DRAFTS',
 'Aides stacked approved Council minutes on the press table to wave away questions about leaked notes.'),

-- Event 1002: Final Pre-Election Fiscal Forecast
(10021, 1002, 'Fund ward clinics and neighborhood parks!', 0, 35000, 12, -35000, 0, -5, 'clinics_funded',
 'FALL BUDGET OPENS EVENING WARD CLINICS',
 'Working neighborhoods cheered late clinic hours and fresh playground swings just weeks before Election Day.'),
(10022, 1002, 'Sell city parking lots to my backers.', 0, 0, -8, 20000, 24000, 16, 'parking_selloff',
 'PARKING LOT FIRE-SALE STUNS DRIVERS',
 'Downtown meter rates doubled Monday morning after City Hall sold public garages to a private holding firm.'),
(10023, 1002, 'Freeze hiring and protect the vault.', 0, 0, -2, 8000, 0, 0, NULL,
 'TREASURY HOLDS LINE WITH HIRING FREEZE',
 'Bond raters kept the city''s credit grade intact after the Mayor froze new office hires through December.'),

-- Event 1100: Salvage Subway Pumps Burn Out in Freeze (Callback: salvage_pumps)
(11001, 1100, 'Fly in real pumps and pay riders back!', 0, 0, 8, -32000, 0, -11, 'pumps_replaced',
 'AIRLIFTED PUMPS REOPEN FROZEN SUBWAY',
 'Crews bolted factory-built pumps onto the loop by noon while clerks handed stranded commuters fare refunds.'),
(11002, 1100, 'Blame the union and pocket insurance!', 0, 0, -9, 5000, 16000, 16, 'transit_insurance_scam',
 'TRANSIT UNION THREATENS CITY WALKOUT',
 'Furious mechanics held junkyard pump plates up to news cameras on the steps of City Hall.'),
(11003, 1100, 'Shut the loop and run shuttle buses.', 0, 0, -2, 3500, 0, 3, NULL,
 'SHIVERING COMMUTERS PACK SHUTTLE BUSES',
 'Lines stretched two blocks in the cold while transit crews swapped out burnt drainage motors underground.'),

-- Event 1101: Civic Square Protests
(11011, 1101, 'Walk out on the balcony and talk!', 60, 0, 10, 0, 0, -5, 'protest_calmed',
 'BALCONY SPEECH CALMS CIVIC SQUARE',
 'Marchers lowered their bullhorns after the Mayor stepped outside and promised open utility hearings next week.'),
(11012, 1101, 'Send in riot police and lock the square!', 0, 0, -19, -15000, 0, 13, 'protest_crackdown',
 'RIOT POLICE CLEAR CIVIC SQUARE',
 'Baton lines shoved protesters off the plaza under bright floodlights, drawing sharp anger from Council members.'),
(11013, 1101, 'Release a calm note and wait them out.', 0, 0, 1, 4000, 0, 0, NULL,
 'CIVIC SQUARE RALLY THINS AT MIDNIGHT',
 'Most marchers folded their signs and headed home after aides promised a public rate review.'),
(11014, 1101, 'Hire off-duty muscle to push them out.', 0, 0, -9, -8000, 8000, 9, 'protest_crackdown',
 'UNBADGED GUARDS SHOVE PLAZA MARCHERS',
 'News cameras caught plainclothes guards forcing protesters down side alleys without badges or warnings.'),

-- Event 1102: Grand Hotel Fundraising Gala
(11021, 1102, 'Skip the gala and hold a town hall!', 0, 0, 10, -15000, 0, -7, 'clean_campaign',
 'SMALL DONORS PACK NEIGHBORHOOD HALL',
 'Voters dropped five-dollar bills into coffee cans after the Mayor walked out on high-roller hotel tables.'),
(11022, 1102, 'Trade city board seats for big checks!', 0, 0, -6, 8000, 26000, 16, 'gala_payoffs',
 'LIMOS LINE MAYOR''S PENTHOUSE GALA',
 'Contractors clinked champagne glasses upstairs while reporters demanded to see the private guest ledger.'),
(11023, 1102, 'Give a safe speech and shake hands.', 0, 0, -2, 4000, 0, 0, NULL,
 'MAYOR PITCHES GROWTH AT HOTEL DINNER',
 'Bankers and shopkeepers applauded politely through a safe twenty-minute speech on downtown commerce.'),

-- Event 1201: Civil Rights Injunction (Callback: protest_crackdown)
(12011, 1201, 'Apologize and set up a civilian board!', 0, 0, 9, -15000, 0, -10, 'crackdown_atoned',
 'MAYOR CREATES POLICE REVIEW BOARD',
 'The judge dropped court monitors after City Hall handed crowd-control oversight to a citizen board.'),
(12012, 1201, 'Keep police curfews near downtown polls.', 0, 0, -7, 0, 15000, 14, 'curfew_enforced',
 'JUDGE SLAMS ELECTION-EVE CURFEWS',
 'Civil rights attorneys rushed back to court after police barricades stayed up outside downtown polling halls.'),
(12013, 1201, 'Pull the barricades and hold hearings later.', 0, 0, 1, 4000, 0, 0, NULL,
 'POLICE PULL BARRICADES BEFORE DAWN',
 'Squad cars hauled wooden sawhorses off the plaza overnight while clerks scheduled winter review hearings.'),

-- Event 1202: Union Turnout Mobilization (Callback: clean_campaign, forbidden: protest_crackdown)
(12021, 1202, 'Run the union shuttles with open monitors!', 0, 0, 10, -15000, 0, -5, 'union_turnout',
 'UNION SHUTTLES LIFT VOTER TURNOUT',
 'Trade halls fueled forty vans before sunrise to carry factory and dock workers straight to polling booths.'),
(12022, 1202, 'Have ward bosses pass street cash.', 0, 0, -4, 0, 15000, 14, 'union_street_money',
 'CLERKS SPOT WARD CASH ENVELOPES',
 'Election monitors flagged ward stewards handing thick brown envelopes to canvassers outside three gyms.'),
(12023, 1202, 'Thank the union and keep regular buses.', 0, 0, 3, 0, 0, 0, NULL,
 'TRADES COUNCIL BACKS MAYOR AT POLLS',
 'Shop stewards handed out sample ballots at factory gates and urged families to vote before the noon whistle.'),

-- Event 1203: Televised Mayoral Debate
(12031, 1203, 'Run on my clean audited record!', 55, 0, 10, 0, 0, -5, 'debate_won',
 'MAYOR PRESSES RECORD IN LIVE DEBATE',
 'Challengers stumbled over city budget numbers while the incumbent rattled off paved streets and balanced books.'),
(12032, 1203, 'Hit my rivals with dirty dossiers!', 0, 0, 4, -15000, 15000, 14, 'dirty_debate',
 'SHOUTING MATCH MARS FINAL DEBATE',
 'The Mayor waved unverified folders under bright studio lights, turning the broadcast into a bitter brawl.'),
(12033, 1203, 'Play it safe and dodge the traps.', 0, 0, 1, 4000, 0, 0, NULL,
 'CAUTIOUS DEBATE LEAVES RACE TIGHT',
 'Both candidates sidestepped tough tax questions during a quiet ninety-minute television broadcast.'),

-- Event 1204: Election Eve Operations
(12041, 1204, 'Run free buses and open poll monitors!', 0, 20000, 9, -20000, 0, -6, 'fair_election',
 'FREE BUSES BOOST ELECTION TURNOUT',
 'Voters rode fare-free city buses to polling schools watched by citizen volunteers from every ward.'),
(12042, 1204, 'Pay ward captains to haul out votes!', 0, 0, 6, -15000, 15000, 16, 'ward_machine',
 'MONITORS PROBE POLL STREET MONEY',
 'Poll watchers caught ward captains handing cash envelopes outside three precinct doorways before noon.'),
(12043, 1204, 'Keep regular hours and ballot escorts.', 0, 0, 1, 4000, 0, 0, NULL,
 'BALLOTS ROLL IN WITHOUT INCIDENT',
 'Precinct clerks reported calm lines as uniformed officers escorted sealed steel ballot boxes to City Hall.'),
(12044, 1204, 'Set up hot cider stands outside polls.', 45, 0, 4, -8000, 0, 0, 'fair_election',
 'CIDER STANDS DRAW EVENING VOTERS',
 'Neighborhood volunteers poured hot apple cider outside school gyms to welcome commuters after work.'),

-- Event 205: Don Moretti's Waterfront Protection Offer (Month 2)
(2051, 205, 'No deal, Moretti. Send inspectors!', 0, 0, 7, -15000, 0, -6, 'mob_refused',
 'INSPECTORS RAID RIVERFRONT YARDS',
 'State racketeering agents marched past Moretti''s gates at dawn beside city building inspectors.'),
(2052, 205, 'Take the envelope and clear his trucks.', 0, 0, -6, 15000, 16000, 14, 'mob_pact',
 'MORETTI TRUCKS CLEAR FAST PERMITS',
 'Riverfront haulers picked up overnight city permits without a single safety inspection on the books.'),
(2053, 205, 'Keep normal checks and hang up.', 0, 0, 1, 4000, 0, 0, NULL,
 'CITY KEEPS STANDARD PIER CHECKS',
 'Building inspectors stuck to routine waterfront schedules and turned down all requests for special waivers.'),
(2054, 205, 'Split the pier permits with his brokers.', 0, 0, -3, 8000, 11000, 9, 'mob_pact',
 'OUTSIDE BROKERS SPLIT PIER HAULING',
 'Independent local truckers grumbled after late-night permit swaps handed half the riverfront to outside brokers.'),

-- Event 604: Don Moretti Demands Port Warehouse Leases (Callback: mob_pact)
(6041, 604, 'Tear up the deal and open the bids!', 0, 0, 6, -25000, -8000, -14, 'mob_broken',
 'MAYOR SCRAPS NO-BID PIER DEAL',
 'Port commissioners threw every riverfront warehouse lease back onto open public bidding before nightfall.'),
(6042, 604, 'Hand Pier Seven over to Moretti.', 0, 0, -8, 10000, 16000, 16, 'mob_warehouses',
 'MORETTI GROUP WINS PIER SEVEN',
 'Rival shipping lines cried foul after prime riverfront bays went to an unvetted outfit without a hearing.'),
(6043, 604, 'Delay the lease vote for a review.', 0, 0, -2, 3500, 0, 3, NULL,
 'PORT BOARD STALLS PIER LEASE VOTE',
 'City attorneys ordered a ninety-day legal review before letting anyone sign the new pier leases.'),

-- Event 1003: Don Moretti Retaliatory Slowdown (Callback: mob_refused)
(10031, 1003, 'Put cops on union gravel trucks!', 0, 0, 8, -22000, 0, -5, 'mob_broken',
 'POLICE BREAK CONCRETE BLOCKADE',
 'Squad cars escorted union gravel trucks across town so autumn street repairs finished right on time.'),
(10032, 1003, 'Cut a truce on night concrete runs.', 0, 0, -6, 0, 16000, 14, 'mob_pact',
 'STALLED CONCRETE TRUCKS ROLL AGAIN',
 'Mystery flat tires stopped overnight after City Hall quietly reshuffled midnight concrete subcontracts.'),
(10033, 1003, 'Shift crews and stretch our asphalt.', 0, 0, -1, 4000, 0, 0, NULL,
 'CREWS STRETCH ASPHALT AMID DELAYS',
 'Street engineers moved patching crews onto main bus routes while concrete deliveries lagged behind.'),

-- Event 304: Council Speaker Emergency Budget Deadlock (Month 3, Urgent)
(3041, 304, 'Pass the bus and clinic package!', 0, 25000, 9, -25000, 0, -5, 'council_ally',
 'COUNCIL PASSES BUS AND CLINIC BILL',
 'Buses and neighborhood clinics won fast funding after the Mayor stepped in to break the floor deadlock.'),
(3042, 304, 'Slip the holdout chairmen a favor.', 0, 0, -4, -10000, 16000, 12, 'council_bribed',
 'SNAP COUNCIL VOTE STUNS GALLERY',
 'Three stubborn ward chairmen flipped their votes minutes after a whispered meeting in the side hall.'),
(3043, 304, 'Shelve the bill and guard the vault.', 0, 0, -1, 5000, 0, 0, NULL,
 'COUNCIL SHELVES EMERGENCY BUS BILL',
 'City Hall postponed new transit spending until summer to keep spring bank balances intact.'),

-- Event 605: Federal Prosecutor Council Subpoena (Callback: council_bribed, Urgent)
(6051, 605, 'Send the prosecutor every file today!', 0, 0, 5, -15000, 0, -13, 'prosecutor_cooperated',
 'MAYOR HANDS FILES TO PROSECUTOR',
 'Messengers delivered untouched Council memos to the federal courthouse before the prosecutor''s clock ran out.'),
(6052, 605, 'Pay a fixer to lose those invoices!', 0, 0, -6, -10000, 15000, 15, 'prosecutor_obstructed',
 'PROSECUTOR FLAGS MISSING WARD FILES',
 'Federal investigators demanded sworn answers after three months of Council expense slips vanished.'),
(6053, 605, 'Have city lawyers ask for more time.', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY LAWYERS SEEK SUBPOENA DELAY',
 'Outside counsel filed emergency paperwork to slow down the federal records review.'),

-- Event 805: Federal Prosecutor Grant Compliance Audit (Callback: sanitation_settled, Urgent)
(8051, 805, 'Sign full disclosure and collect the aid!', 0, 0, 7, 12000, 0, -8, 'federal_cleared',
 'CITY CLEARS FEDERAL GRANT AUDIT',
 'Spotless union payroll sheets unlocked twelve thousand dollars in bonus federal transit money.'),
(8052, 805, 'Skim a consulting fee off the grant!', 0, 0, -6, 8000, 18000, 14, 'grant_skimmed',
 'AUDITORS FLAG GRANT BROKER PAYOUT',
 'Federal examiners questioned an unexplained consulting check wired straight out of the city''s transit grant.'),
(8053, 805, 'Return the disputed lines and close it.', 0, 0, 1, 4000, 0, -2, NULL,
 'TREASURY SETTLES FEDERAL GRANT AUDIT',
 'City clerks trimmed a handful of disputed receipts and closed the federal review without a fight.'),

-- Event 504: Civic Center Union Wage Showdown (Callback: union_ally)
(5041, 504, 'Hold union pay and cover the gap!', 0, 20000, 8, -20000, 0, -4, 'labor_champion',
 'MAYOR BACKS CIVIC CENTER CREWS',
 'City Hall stepped in to guarantee union pay so carpenters and masons stayed on the Civic Center build.'),
(5042, 504, 'Cut crew pay for a builder kickback.', 0, 0, -7, 12000, 14000, 12, 'union_betrayed',
 'TRADES WALK OFF CIVIC CENTER SITE',
 'Union pickets ringed City Hall after big contractors won a quiet wage rollback on the civic project.'),
(5043, 504, 'Split a finish bonus between both sides.', 0, 0, 2, 3000, 0, 0, NULL,
 'CITY BROKERS CIVIC CENTER TRUCE',
 'Contractors and trade halls shook hands on an on-time completion bonus without raising city costs.'),

-- Event 1103: Pier Seven Federal Container Seizure (Callback: mob_warehouses, Urgent)
(11031, 1103, 'Turn over Moretti''s dock ledgers now!', 0, 0, 5, -15000, -10000, -18, 'flipped_on_mob',
 'MAYOR FLIPS IN PIER SEVEN PROBE',
 'City Hall delivered signed port manifests to federal prosecutors as marshals chained the gates of Pier Seven.'),
(11032, 1103, 'Deny everything and shred my copy!', 0, 0, -8, -10000, 15000, 18, 'pier_obstructed',
 'FEDERAL AGENTS RAID PORT OFFICE',
 'Prosecutors widened the Pier Seven racketeering case after signed lease copies vanished from City Hall.'),
(11033, 1103, 'Blame the port clerk and stay quiet.', 0, 0, -3, 3500, 0, 5, NULL,
 'CITY HALL BLAMES PIER PAPERWORK',
 'Aides pointed fingers at port clerks while federal marshals taped shut two riverfront warehouse bays.');

-- ============================================================================
-- RUMORS (Hidden Corruption Heat Feedback Channel - Tiers: 20, 40, 60, 75)
-- ============================================================================

INSERT INTO rumors (min_heat, headline, body) VALUES
(20, 'WHISPERS IN THE SECOND-FLOOR HALL',
 'Clerks down in records say a few city contracts cleared the Mayor''s desk without a second look this month. Nobody will talk on the record yet, though tongues are wagging at lunch.'),
(40, 'CHRONICLE REPORTERS DIG INTO CITY LEDGERS',
 'Two Chronicle beat reporters spent the afternoon pulling city invoices and vendor filings at the county clerk''s counter. They say the numbers on recent deals do not add up.'),
(60, 'FEDERAL AGENTS HAUL BOXES FROM BASEMENT',
 'Men in dark suits parked unmarked sedans behind City Hall and carried six cartons of finance folders out to the curb. The U.S. Attorney''s office declined to comment.'),
(75, 'GRAND JURY MEETS AS FEDS WATCH AIRPORT',
 'Two of your own aides went before a federal grand jury behind closed doors this morning. Airfield sources say customs officers now check every private charter leaving town.');

COMMIT;
