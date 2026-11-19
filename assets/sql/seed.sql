BEGIN TRANSACTION;

-- ============================================================================
-- EVENTS (43 Events across 12 Months: 26 Core + 17 Chained Callback Arcs)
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
 NULL, NULL),

-- MONTH 4 (Sunshine Subpoena vs Open-Press Audit + Reservoir + Traffic)
(401, 4, 1, 'City Judge', 'judge',
 'The Chronicle Editor filed a Sunshine Law petition in my courtroom over your sealed road contract records. I have a disclosure subpoena ready on my bench.',
 'reporter_blocked', NULL),
(402, 4, 1, 'City Treasurer', 'treasurer',
 'Because you opened our ledgers to the press in January, civic auditors flagged an obsolete vehicle depot we can convert, auction, or sell.',
 'open_press', 'reporter_blocked'),
(403, 4, 2, 'Community Activist', 'activist',
 'Spring rains washed factory runoff into the reservoir. Filter upgrades are expensive, and the plant owner wants the lab reports sealed.',
 NULL, NULL),
(404, 4, 3, 'Police Chief', 'police_chief',
 'Downtown merchants are furious about gridlock. We can modernize traffic signals, sell commercial loading permits, or stagger municipal shift hours.',
 NULL, NULL),

-- MONTH 5 (Clean Water Settlement Callback + Sanitation Strike + Summer Harbor Festival)
(500, 5, 1, 'City Treasurer', 'treasurer',
 'Because you upgraded the reservoir filters and sued the upstream factory last month, the court awarded damages and a beverage bottler wants to build in the South Ward.',
 'clean_water', NULL),
(501, 5, 2, 'Labor Union Boss', 'union_boss',
 'Sanitation drivers have parked garbage trucks across Broadway demanding hazard pay and safer hydraulic lifts before the summer heat arrives.',
 NULL, NULL),
(502, 5, 3, 'Secretary', 'secretary',
 'It is time to award the Summer Harbor Festival vendor concessions. Every food and stage contractor in the city is lobbying our office.',
 NULL, NULL),

-- MONTH 6 (Harbor Customs Callback + Developer Taxes + Heatwave)
(601, 6, 1, 'Police Chief', 'police_chief',
 'Smugglers on the waterfront have escalated since our spring Pier Four arrangement. Federal customs agents are asking who cut the night patrols.',
 'dock_kickback', NULL),
(602, 6, 2, 'City Treasurer', 'treasurer',
 'Mid-year budget review, Mayor. Several suburban developers owe overdue commercial property taxes, and their lawyers are asking for quiet waivers.',
 NULL, NULL),
(603, 6, 3, 'Community Activist', 'activist',
 'A severe heatwave has overloaded the South Ward power grid. Nursing homes need mobile generators, while industrial plants want priority voltage.',
 NULL, NULL),
(604, 6, 1, 'Don Moretti', 'mob_boss',
 'We had an understanding in February, Mayor. Now the Port Authority is auctioning warehouse leases, and my family expects our no-bid paperwork stamped tonight.',
 'mob_pact', NULL),

-- MONTH 7 (Reservoir Lawsuit vs Casino LLC Probe + Police Audit + River Bridge)
(701, 7, 1, 'City Judge', 'judge',
 'Parents from the South Ward filed a class-action injunction over the sealed spring reservoir water tests. Expert witnesses allege elevated chemical levels.',
 'water_coverup', NULL),
(702, 7, 1, 'Chronicle Editor', 'editor',
 'Our business desk traced two offshore shell companies behind the Riverside Casino rezoning straight to your campaign treasurer''s postal box.',
 'casino_approved', 'water_coverup'),
(703, 7, 2, 'Police Chief', 'police_chief',
 'An independent ethics commission wants access to precinct overtime logs and police procurement contracts from the first half of the year.',
 NULL, NULL),
(704, 7, 3, 'City Treasurer', 'treasurer',
 'The main river bridge failed its structural inspection. Engineers want an immediate steel retrofit before autumn freight traffic peaks.',
 NULL, NULL),

-- MONTH 8 (Mob Haulers Scandal vs Union School Roof Volunteers + State Auditors)
(801, 8, 1, 'Chronicle Editor', 'editor',
 'Photographers caught the unlicensed haulers you hired in May dumping city refuse into Pine Creek wetlands. We have their license plates ready for print.',
 'mob_haulers', NULL),
(802, 8, 1, 'Labor Union Boss', 'union_boss',
 'Because you backed our sanitation crews in May, our carpenters and roofers are offering discounted union labor to repair every leaking school roof before fall.',
 'sanitation_settled', 'mob_haulers'),
(803, 8, 2, 'Community Activist', 'activist',
 'Teachers and parents are rallying on the steps of City Hall because school roofs are leaking weeks before the fall semester opens.',
 NULL, 'sanitation_settled'),
(804, 8, 3, 'Secretary', 'secretary',
 'State auditors have arrived unannounced to review municipal procurement vouchers. A consulting fixer offered to shred the questionable folders overnight.',
 NULL, NULL),

-- MONTH 9 (Deep Customs Wiretap Repercussion + Freight Hub + Flooded Subway)
(901, 9, 1, 'City Judge', 'judge',
 'Federal prosecutors presented wiretaps in my chambers linking City Hall phones to the Pier Four leak in June. They want a court-appointed monitor.',
 'tipped_smugglers', NULL),
(902, 9, 2, 'City Treasurer', 'treasurer',
 'A logistics giant wants to build an automated freight hub on city land. They will pay a massive site lease if we waive environmental hearings.',
 NULL, NULL),
(903, 9, 3, 'Police Chief', 'police_chief',
 'Autumn storm surges flooded the lower subway tunnels. Commuters are stranded and transit engineers need immediate pump replacements.',
 NULL, NULL),

-- MONTH 10 (Shredded Vouchers Grand Jury Callback + Whistleblower Clerk + Final Fiscal Forecast)
(1000, 10, 1, 'City Judge', 'judge',
 'Basement plumbers found half-pulped voucher ribbons from your August document shredding clogged in the courthouse drain. State prosecutors demand a contempt hearing.',
 'files_shredded', NULL),
(1001, 10, 2, 'Chronicle Editor', 'editor',
 'A disgruntled finance clerk walked into my newsroom with copied internal contract memos. I''m calling to give City Hall a chance to respond before Sunday.',
 NULL, NULL),
(1002, 10, 3, 'City Treasurer', 'treasurer',
 'With the election two months away, we must publish the final fiscal forecast. We can fund neighborhood clinics, freeze spending, or liquidate parking lots.',
 NULL, NULL),
(1003, 10, 2, 'Don Moretti', 'mob_boss',
 'Funny thing, Mayor -- concrete trucks keep breaking down near your campaign rallies ever since you turned down my February offer. Ready to talk business before November?',
 'mob_refused', NULL),

-- MONTH 11 (Salvage Subway Pumps Failure Callback + Civic Square Protests + Grand Hotel Gala)
(1100, 11, 1, 'Labor Union Boss', 'union_boss',
 'Those repainted scrap-yard subway pumps you installed in September just burned out during an early freeze, Mayor. Ten thousand commuters are trapped underground.',
 'salvage_pumps', NULL),
(1101, 11, 2, 'Police Chief', 'police_chief',
 'Thousands of demonstrators have filled Civic Square over utility hikes and rumors at City Hall. Television vans are broadcasting live.',
 NULL, NULL),
(1102, 11, 3, 'Secretary', 'secretary',
 'Major donors and power brokers are gathered at the Grand Hotel for the final pre-election gala. Everyone wants a private promise before ballots print.',
 NULL, NULL),

-- MONTH 12 (Crackdown Injunction vs Union Turnout Mobilization + Debate + Election Eve)
(1201, 12, 1, 'City Judge', 'judge',
 'Civil rights groups filed an emergency election-eve injunction over last month''s Civic Square police crackdown. My dawn ruling could upend polling.',
 'protest_crackdown', NULL),
(1202, 12, 1, 'Labor Union Boss', 'union_boss',
 'After you turned away corporate lobbyists at the Grand Hotel last month, union halls across every ward want to organize voter transit shuttles tomorrow.',
 'clean_campaign', 'protest_crackdown'),
(1203, 12, 2, 'Community Activist', 'activist',
 'The televised mayoral debate is tonight. Moderators plan to grill you on city finances, public trust, and rumors of backroom enrichment.',
 NULL, NULL),
(1204, 12, 3, 'Police Chief', 'police_chief',
 'It is Election Eve. Polling stations open at dawn, and party operatives are asking how we should handle ballot security and turnout buses.',
 NULL, NULL);

-- ============================================================================
-- CHOICES (3 to 4 choices per event = 137 choices across 43 events)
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

-- Event 401: Sunshine Law Subpoena (Callback: reporter_blocked)
(4011, 401, 'Comply with the judicial subpoena and release unredacted paving files', 0, 0, 7, 0, 0, -12, 'subpoena_complied',
 'MAYOR RELEASES FULL PAVING LEDGERS UNDER COURT ORDER',
 'The Chronicle published complete vendor invoices after City Hall complied with a Sunshine Law bench order.'),
(4012, 401, 'Hire outside appellate counsel to fight the disclosure order', 0, 0, -4, -20000, 0, 13, 'subpoena_fought',
 'TAXPAYERS FOOT BILL AS MAYOR APPEALS PUBLIC RECORDS RULING',
 'Legal observers criticized the administration''s costly effort to keep routine street contracts sealed.'),
(4013, 401, 'Submit summary affidavits to the judge under protective seal', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY FILES SEALED AFFIDAVITS IN RECORDS DISPUTE',
 'The municipal bench took City Hall''s partial contract affidavits under advisement pending further review.'),

-- Event 402: Surplus Vehicle Depot (Callback: open_press, forbidden: reporter_blocked)
(4021, 402, 'Convert the depot into a free youth trade school', 0, 25000, 10, -25000, 0, -6, 'trade_school',
 'SURPLUS CITY DEPOT REOPENS AS VOCATIONAL TRAINING CENTER',
 'Civic auditors and neighborhood groups praised the conversion of an idle garage into apprentice workshops.'),
(4022, 402, 'Sell the depot below market value to a straw buyer you control', 0, 0, -5, 10000, 18000, 14, 'depot_flip',
 'BARGAIN SALE OF MUNICIPAL DEPOT SPARKS VALUATION QUESTIONS',
 'Real estate records show a newly formed shell company bought prime city land at a steep discount.'),
(4023, 402, 'Auction the surplus trucks and lease the lot transparently', 0, 0, 3, 18000, 0, -2, NULL,
 'PUBLIC AUCTION OF IDLE FLEET BOOSTS CITY TREASURY',
 'Open bidding on surplus municipal equipment returned healthy proceeds to the general fund.'),

-- Event 403: Reservoir Contamination
(4031, 403, 'Install carbon filtration banks and prosecute the polluter', 50, 35000, 12, -32000, 0, -7, 'clean_water',
 'MAYOR ORDERS CARBON FILTRATION AND SUES UPSTREAM POLLUTER',
 'Public health officials declared city tap water the cleanest in the state following emergency upgrades.'),
(4032, 403, 'Seal the water test report in exchange for an industrial donation', 0, 0, -8, 8000, 18000, 15, 'water_coverup',
 'RESIDENTS COMPLAIN OF BITTER TAP WATER AS REPORTS DELAYED',
 'Environmental chemists questioned why monthly reservoir test results were abruptly classified.'),
(4033, 403, 'Issue a precautionary boil notice and flush the mains', 0, 0, 1, 4000, 0, 0, NULL,
 'PRECAUTIONARY BOIL NOTICE ISSUED AFTER SPRING RUNOFF',
 'Water utility crews flushed primary conduits over the weekend while advising residents to boil drinking water.'),
(4034, 403, 'Co-sign a quiet consent cleanup schedule and keep test delays confidential', 0, 0, -4, 4000, 10000, 8, 'water_coverup',
 'UTILITY BOARD SETS PRIVATE TIMELINE FOR RESERVOIR FILTRATION WORK',
 'Plant managers avoided public hearings by pledging gradual filter retrofits behind closed doors.'),

-- Event 404: Downtown Traffic Gridlock
(4041, 404, 'Upgrade downtown intersections with synchronized smart signals', 0, 0, 8, -30000, 0, -4, 'smart_traffic',
 'SYNCHRONIZED TRAFFIC SIGNALS EASE DOWNTOWN COMMUTE',
 'Travel times through the financial district dropped noticeably after engineers activated new signal timing.'),
(4042, 404, 'Sell exclusive curb loading exemptions to politically connected fleets', 0, 0, -5, 10000, 18000, 13, 'curb_racket',
 'DELIVERY DRIVERS ALLEGE PAY-TO-PARK RACKET ON MAIN STREET',
 'Small shopkeepers claim only favored trucking firms receive downtown loading zone permits.'),
(4043, 404, 'Establish carpool lanes and stagger municipal shift hours', 0, 0, 1, 4000, 0, 0, NULL,
 'STAGGERED WORK HOURS OFFER MODEST RELIEF FOR RUSH HOUR',
 'City offices shifted morning clock-in times to spread commuter traffic across peak hours.'),

-- Event 500: Clean Water Court Settlement & Bottling Plant (Callback: clean_water)
(5001, 500, 'Dedicate the polluter settlement to South Ward parks and lead-pipe replacement', 0, 0, 10, -15000, 0, -6, 'south_ward_parks',
 'POLLUTER SETTLEMENT FUNDS SOUTH WARD WATER MAIN RENEWAL',
 'Neighborhood families celebrated as court damages paid for new copper service lines and playground fountains.'),
(5002, 500, 'Grant the beverage bottler tax-free aquifer rights for a private finder fee', 0, 0, -5, 12000, 20000, 15, 'aquifer_sold',
 'CRITICS QUESTION PRIVATE BOTTLING LEASE ON MUNICIPAL AQUIFER',
 'Watchdogs asked why a commercial bottling plant received discounted water rates right after public filtration upgrades.'),
(5003, 500, 'Deposit the court settlement directly into the municipal reserve fund', 0, 0, 2, 18000, 0, -2, NULL,
 'COURT DAMAGES FROM RESERVOIR SUIT BOLSTER CITY RESERVES',
 'The City Treasurer deposited environmental settlement proceeds directly into the municipal general fund.'),

-- Event 501: Sanitation Strike
(5011, 501, 'Meet union safety demands and retrofit the sanitation fleet', 0, 0, 11, -35000, 0, -5, 'sanitation_settled',
 'MAYOR AND SANITATION UNION REACH LANDMARK SAFETY ACCORD',
 'Crews cleared backlogged trash routes overnight after City Hall funded hydraulic lift replacements.'),
(5012, 501, 'Hire an unlicensed haulage firm that kicks back part of the fee', 0, 0, -8, -20000, 20000, 15, 'mob_haulers',
 'MIDNIGHT TRASH HAULERS DRAW ILLEGAL DUMPING COMPLAINTS',
 'Unmarked trucks cleared Broadway piles but residents found debris dumped near county wetlands.'),
(5013, 501, 'Negotiate a temporary cooling-off period with modest overtime', 0, 0, 1, 4000, 0, 0, NULL,
 'SANITATION CREWS RESUME PICKUPS DURING MEDIATION',
 'Both sides agreed to federal mediation while regular garbage collection resumed across the city.'),
(5014, 501, 'Sign an arbitrator split-shift pact backed by commercial waste surcharges', 45, 0, 6, 8000, 0, -2, 'sanitation_settled',
 'COMMERCIAL HAULING SURCHARGE FUNDS SANITATION ACCORD',
 'Restaurants and office towers covered fleet safety upgrades through a modest commercial pickup fee.'),

-- Event 502: Summer Harbor Festival
(5021, 502, 'Sponsor free admission and local neighborhood food booths', 0, 0, 9, -25000, 0, -4, 'free_festival',
 'RECORD CROWDS CELEBRATE FREE SUMMER HARBOR FESTIVAL',
 'Small family vendors reported brisk sales during three days of waterfront concerts and fireworks.'),
(5022, 502, 'Grant a monopoly concession to a promoter for a cash envelope', 0, 0, -6, 10000, 16000, 14, 'festival_graft',
 'FESTIVAL VISITORS BALK AT PRICE GOUGING BY SOLE VENDOR',
 'Local restaurants were shut out of the waterfront fair after an exclusive contract went to one promoter.'),
(5023, 502, 'Run a modest community parade funded by standard permit fees', 0, 0, -2, 6000, 0, 0, NULL,
 'ANNUAL HARBOR PARADE DRAWS CHEERFUL WEEKEND TURNOUT',
 'Standard vendor license fees covered sanitation and police overtime for the waterfront celebration.'),

-- Event 601: Federal Customs Inquiry at the Docks (Callback: dock_kickback)
(6011, 601, 'Cooperate fully with customs agents and restore harbor patrols', 0, 0, 4, -20000, 0, -14, 'customs_assisted',
 'CITY POLICE JOIN FEDERAL SWEEP OF WATERFRONT WAREHOUSES',
 'Joint harbor patrols seized contraband containers and restored round-the-clock dockside policing.'),
(6012, 601, 'Tip off the dock syndicate before the customs raid for a payoff', 0, 0, -5, 0, 22000, 19, 'tipped_smugglers',
 'FEDERAL AGENTS FIND EMPTY WAREHOUSES IN FRUSTRATED DOCK RAID',
 'Customs officials suspect an inside leak warned smugglers hours before inspection teams arrived.'),
(6013, 601, 'Transfer the precinct captain and blame administrative miscommunication', 0, 0, -2, 3500, 0, 4, NULL,
 'HARBOR PRECINCT SHAKEUP FOLLOWS WATERFRONT JURISDICTION ROW',
 'City Hall reassigned dockside supervisors while promising smoother coordination with federal inspectors.'),

-- Event 602: Overdue Developer Taxes
(6021, 602, 'Enforce strict tax liens and collect every overdue dollar', 55, 0, 8, 32000, 0, -6, 'tax_enforced',
 'CITY TREASURY RECOVERS MILLIONS IN DELINQUENT COMMERCIAL TAXES',
 'Homeowners cheered as City Hall forced major commercial landlords to pay long-overdue assessments.'),
(6022, 602, 'Forgive the tax penalties in return for a personal consulting fee', 0, 0, -7, -15000, 24000, 16, 'tax_amnesty_bribe',
 'QUIET TAX WAIVERS FOR LUXURY DEVELOPERS SPARK COUNCIL FURY',
 'Leaked assessment rolls revealed steep penalty reductions for three commercial real estate syndicates.'),
(6023, 602, 'Set up an automated installment plan with standard interest', 0, 0, -1, 12000, 0, 0, NULL,
 'TREASURER ESTABLISHES INSTALLMENT COLLECTION FOR BACK TAXES',
 'Commercial property owners began paying down arrears under a structured municipal payment schedule.'),

-- Event 603: Summer Heatwave Power Grid
(6031, 603, 'Lease emergency mobile generators for clinics and senior housing', 0, 0, 10, -32000, 0, -4, 'grid_protected',
 'EMERGENCY GENERATORS KEEP SENIOR CENTERS COOL IN RECORD HEAT',
 'Medical directors credited rapid municipal action for preventing heatstroke hospitalizations.'),
(6032, 603, 'Sell priority industrial power routing to factories for a kickback', 0, 0, -10, 10000, 18000, 14, 'rolling_blackouts',
 'RESIDENTIAL WARDS SUFFER ROLLING BLACKOUTS WHILE FACTORIES HUM',
 'Angry residents sweated through dark evenings as industrial parks retained uninterrupted voltage.'),
(6033, 603, 'Institute rotating conservation hours across all commercial buildings', 0, 0, -2, 4000, 0, 0, NULL,
 'DOWNTOWN TOWERS DIM LIGHTS TO STABILIZE SUMMER POWER GRID',
 'Mandatory air-conditioning setbacks in office towers prevented a citywide transformer failure.'),

-- Event 701: Reservoir Lawsuit Injunction (Callback: water_coverup)
(7011, 701, 'Unseal the water lab tests and fund free neighborhood health screening', 0, 0, 8, -30000, 0, -14, 'water_remediated',
 'JUDGE UNSEALS WATER REPORT AS CITY FUNDS WARD HEALTH CLINICS',
 'Families welcomed full disclosure of reservoir records and rapid municipal filtration repairs.'),
(7012, 701, 'Retain an outside corporate defense firm to block courtroom discovery', 0, 0, -6, -15000, 0, 13, 'water_litigated',
 'OUTRAGE AS CITY HALL SPENDS PUBLIC FUNDS FIGHTING PARENT SUIT',
 'Court watchers criticized the Mayor''s outside legal team for seeking gag orders on environmental tests.'),
(7013, 701, 'Sign a standard consent decree for quarterly public water testing', 0, 0, -2, 4000, 0, 3, NULL,
 'CONSENT DECREE SETS NEW MONITORING FOR CITY RESERVOIR',
 'Both parties accepted routine federal testing oversight without admitting prior administrative fault.'),

-- Event 702: Casino Offshore Deed Probe (Callback: casino_approved, forbidden: water_coverup)
(7021, 702, 'Freeze the casino building permit and order a forensic deed audit', 0, 0, 6, -20000, 0, -12, 'casino_frozen',
 'MAYOR HALTS RIVERSIDE CASINO CONSTRUCTION PENDING DEED AUDIT',
 'City Hall suspended commercial ground-breaking after reporters uncovered undisclosed offshore shell owners.'),
(7022, 702, 'Trade exclusive city advertising contracts to spike the investigation', 0, 0, -4, -10000, 16000, 14, 'press_paid_off',
 'RIVAL PAPERS EXPOSE CASINO SHELL LINKS AFTER AD DEAL',
 'Newsroom leaks revealed City Hall used municipal advertising pressure to kill an investigative series.'),
(7023, 702, 'Disavow the shell corporations and let zoning approvals stand', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY HALL DISTANCES ITSELF FROM CASINO INVESTOR SHELL ENTITIES',
 'Officials insisted municipal zoning boards only review land blueprints, not private partnership filings.'),

-- Event 703: Police Overtime & Procurement Audit
(7031, 703, 'Publish every precinct voucher and appoint an independent inspector', 50, 0, 9, 8000, 0, -10, 'police_audited',
 'INDEPENDENT INSPECTOR PRAISES CLEANUP OF PRECINCT VOUCHERS',
 'New digital timecards eliminated phantom overtime and returned surplus funds to the city budget.'),
(7032, 703, 'Approve inflated equipment invoices and split the surplus with suppliers', 0, 0, -5, -20000, 20000, 15, 'precinct_skim',
 'AUDITORS QUESTION LUXURY COMMAND VEHICLES IN POLICE BUDGET',
 'Procurement records show the city paid double market price for no-bid patrol accessories.'),
(7033, 703, 'Conduct an internal review and cap future overtime hours', 0, 0, -1, 4000, 0, 0, NULL,
 'POLICE DEPARTMENT CAPS MONTHLY OVERTIME AFTER BUDGET REVIEW',
 'Precinct commanders introduced stricter shift scheduling to keep payroll within quarterly targets.'),

-- Event 704: River Bridge Structural Retrofit
(7041, 704, 'Hire certified structural steel crews for a complete truss overhaul', 0, 45000, 11, -42000, 0, -5, 'bridge_rebuilt',
 'ENGINEERS CERTIFY MAIN RIVER BRIDGE AFTER MAJOR STEEL OVERHAUL',
 'Commuters welcomed wider lanes and reinforced girders ahead of the busy autumn shipping season.'),
(7042, 704, 'Use cheap cosmetic concrete patching and pocket the contractor rebate', 0, 0, -6, -20000, 21000, 15, 'shoddy_bridge',
 'WHISTLEBLOWER CLAIMS BRIDGE REPAIRS USED SUBSTANDARD CONCRETE',
 'Inspectors warned that recent river crossing work masked rust damage without fixing load beams.'),
(7043, 704, 'Restrict heavy freight trucks to off-peak hours and charge toll fees', 0, 0, -2, 10000, 0, 0, NULL,
 'FREIGHT TOLLS AND WEIGHT LIMITS IMPOSED ON MAIN RIVER BRIDGE',
 'Heavy haulers will pay maintenance tolls while engineers monitor bridge vibration sensors.'),
(7044, 704, 'Partner with rail-freight operators for partial girder shoring and toll sharing', 50, 15000, 5, -10000, 0, -2, 'bridge_rebuilt',
 'RAIL CONSORTIUM SHARES RIVER BRIDGE RETROFIT EXPENSES',
 'Regional freight lines co-financed structural beam repairs in return for dedicated night crossing slots.'),

-- Event 801: Midnight Wetland Dumping Scandal (Callback: mob_haulers)
(8011, 801, 'Impound the haulers'' trucks and fund full Pine Creek marsh cleanup', 0, 0, 7, -30000, 0, -12, 'marsh_cleaned',
 'CITY IMPOUNDS ROGUE TRASH FLEET AND CLEANS PINE CREEK',
 'Environmental crews restored the marshlands within days after City Hall terminated the emergency haulers.'),
(8012, 801, 'Blame rogue subcontractors and slip the haulers a quiet settlement', 0, 0, -6, -10000, 15000, 13, 'dumping_coverup',
 'PINE CREEK RESIDENTS FUME AS DUMPING PROBE STALLS',
 'Wetland neighbors accused City Hall of shielding politically connected trash haulers from prosecution.'),
(8013, 801, 'Levy administrative cleanup fines on the haulage contractor', 0, 0, -2, 4000, 0, 3, NULL,
 'CITY FINES HAULAGE VENDOR OVER PINE CREEK DUMPING',
 'Environmental enforcement officers issued civil citations while ordering the private hauler to clear wetlands.'),

-- Event 802: Union Volunteer School Roof Repairs (Callback: sanitation_settled, forbidden: mob_haulers)
(8021, 802, 'Partner with union roofers for complete ward-wide school repairs', 0, 20000, 12, -20000, 0, -6, 'schools_fixed',
 'UNION VOLUNTEERS AND CITY FINISH SCHOOL ROOFS AHEAD OF FALL',
 'Parents and teachers cheered as discounted union trades rebuilt leaking classrooms across every ward.'),
(8022, 802, 'Bypass the union offer and lease modular trailers from a crony''s firm', 0, 0, -8, -20000, 18000, 15, 'portable_scandal',
 'PARENTS FURIOUS OVER CRAMPED LEASED TRAILERS IN SCHOOLYARDS',
 'Records reveal the school board leased overpriced portable units despite discounted repair offers.'),
(8023, 802, 'Accept volunteer weekend patching paired with state matching grants', 0, 0, 3, 8000, 0, 0, NULL,
 'STATE GRANTS AND VOLUNTEER CREWS SEAL LEAKING SCHOOL ROOFS',
 'Community carpenters teamed up with district crews to weatherproof classrooms without new borrowing.'),

-- Event 803: School Roof Repairs Rally (Unconditional except forbidden: sanitation_settled)
(8031, 803, 'Launch an emergency summer school renovation program across all wards', 0, 0, 11, -35000, 0, -5, 'schools_fixed',
 'NEW ROOFS AND BRIGHT CLASSROOMS GREET STUDENTS FOR FALL TERM',
 'Parents and teachers applauded the fastest summer school repair campaign in two decades.'),
(8032, 803, 'Lease modular classrooms from a crony''s firm at triple cost', 0, 0, -7, -25000, 18000, 15, 'portable_scandal',
 'PARENTS FURIOUS OVER CRAMPED LEASED TRAILERS IN SCHOOLYARDS',
 'Records reveal the school board leased overpriced portable units instead of fixing permanent roofs.'),
(8033, 803, 'Combine under-enrolled annexes and use state maintenance grants', 0, 0, -2, 5000, 0, 0, NULL,
 'DISTRICT CONSOLIDATES ANNEX BUILDINGS AHEAD OF OPENING',
 'State matching grants covered basic roof patching after the district merged adjacent classrooms.'),

-- Event 804: Unannounced State Auditors
(8041, 804, 'Give state auditors full access and host a public hearing', 0, 0, 7, 0, 0, -10, 'audit_welcomed',
 'STATE AUDITORS COMMEND COOPERATION FROM MAYOR''S OFFICE',
 'Examiners noted prompt access to municipal ledgers during their annual compliance review.'),
(8042, 804, 'Pay the fixer to shred suspect vouchers and doctor the ledger backup', 0, 0, -6, -15000, -5000, -10, 'files_shredded',
 'MYSTERIOUS WATER LEAK DAMAGES ARCHIVE BOXES BEFORE STATE AUDIT',
 'Clerks reported that several boxes of procurement vouchers were pulped just before examiners arrived.'),
(8043, 804, 'Provide standard quarterly summaries and request an extension', 0, 0, -2, 3500, 0, 3, NULL,
 'CITY HALL FILES QUARTERLY SUMMARIES AS AUDIT EXTENDED',
 'State examiners granted a routine administrative extension for detailed departmental schedules.'),

-- Event 901: Federal Wiretap & Receiver Motion (Callback: tipped_smugglers)
(9011, 901, 'Accept a federal compliance monitor and turn over phone logs', 0, 0, 2, -15000, 0, -15, 'monitor_accepted',
 'CITY HALL AGREES TO FEDERAL MONITOR AFTER PIER FOUR PROBE',
 'The Mayor accepted an independent compliance overseer in federal court to restore harbor integrity.'),
(9012, 901, 'Challenge the wiretaps in court using emergency municipal retainers', 0, 0, -5, -25000, 0, 13, 'wiretap_fought',
 'MAYOR FIGHTS FEDERAL WIRETAP EVIDENCE IN HIGH-STAKES HEARING',
 'Legal analysts warned City Hall''s aggressive defense against customs subpoenas deepened federal scrutiny.'),
(9013, 901, 'Assign an internal ethics counsel while refusing public comment', 0, 0, -2, 3500, 0, 4, NULL,
 'INTERNAL ETHICS COUNSEL APPOINTED AMID CUSTOMS INQUIRY',
 'A city attorney will liaise with federal magistrates as grand jury inquiries continue behind closed doors.'),

-- Event 902: Automated Freight Hub Lease
(9021, 902, 'Require full environmental safeguards and local hiring quotas', 55, 0, 9, 20000, 0, -5, 'green_freight',
 'FREIGHT GIANT AGREES TO GREEN BUFFER AND LOCAL JOB QUOTAS',
 'Tough negotiation by City Hall secured hundreds of union warehouse jobs alongside clean-air rules.'),
(9022, 902, 'Fast-track the zoning waiver for an undisclosed offshore finder''s fee', 0, 0, -8, 20000, 26000, 16, 'freight_bribe',
 'MIDNIGHT ZONING WAIVER CLEARS WAY FOR DIESEL FREIGHT DEPOT',
 'Neighborhood associations vowed legal action after environmental hearings were abruptly waived.'),
(9023, 902, 'Lease the parcel for standard light-industrial storage', 0, 0, -2, 10000, 0, 0, NULL,
 'INDUSTRIAL PARK LEASE ADDS STEADY REVENUE TO CITY COFFERS',
 'The logistics terminal will operate under existing municipal noise and traffic ordinances.'),

-- Event 903: Flooded Subway Tunnels
(9031, 903, 'Purchase high-volume storm pumps and refund stranded commuters', 0, 0, 10, -35000, 0, -4, 'subway_pumped',
 'HIGH-CAPACITY PUMPS RESTORE SUBWAY SERVICE AHEAD OF SCHEDULE',
 'Transit riders praised free shuttle buses and rapid drainage after autumn gale flooding.'),
(9032, 903, 'Bill the city for premium pumps while installing salvaged units', 0, 0, -7, -20000, 20000, 15, 'salvage_pumps',
 'SUBWAY DELAYS LINGER DESPITE EXPENSIVE EMERGENCY PUMP CONTRACT',
 'Transit mechanics say newly delivered drainage pumps bear painted-over serial numbers from scrap yards.'),
(9033, 903, 'Deploy fire department pumpers and run express surface buses', 0, 0, 1, 4000, 0, 0, NULL,
 'FIRE PUMPER TRUCKS CLEAR SUBWAY TUNNELS AFTER AUTUMN STORM',
 'Inter-agency cooperation got commuter trains rolling again without emergency capital borrowing.'),

-- Event 1000: Shredded Vouchers Found in Basement Drain (Callback: files_shredded)
(10001, 1000, 'Reconstruct the pulped ledgers with forensic accountants and fire the fixer', 0, 0, 5, -20000, 0, -12, 'shredding_confessed',
 'MAYOR ORDERS FORENSIC RECONSTRUCTION OF DAMAGED VOUCHER ARCHIVES',
 'Independent CPAs restored most procurement records after City Hall dismissed a controversial records consultant.'),
(10002, 1000, 'Bribe the courthouse custodian to incinerate the remaining drain evidence', 0, 0, -5, -10000, 14000, 17, 'drain_evidence_burned',
 'GRAND JURY PROBES MISSING COURTHOUSE BASEMENT EVIDENCE BAGS',
 'State investigators subpoenaed building staff after recovered voucher fragments vanished from a storage locker.'),
(10003, 1000, 'Blame an old basement boiler overflow and submit duplicate bank statements', 0, 0, -2, 3500, 0, 5, NULL,
 'CITY HALL CITES BOILER FLOOD IN MISSING VOUCHER INQUIRY',
 'Treasury clerks delivered bank clearing summaries to state examiners in place of water-damaged paper receipts.'),

-- Event 1001: Disgruntled Clerk Memos at News Desk
(10011, 1001, 'Invite the Chronicle to print all memos and protect whistleblowers', 50, 0, 8, 0, 0, -10, 'whistleblower_protected',
 'MAYOR ESTABLISHES WHISTLEBLOWER OMBUDSMAN AT CITY HALL',
 'Transparency advocates hailed the publication of internal procurement memos.'),
(10012, 1001, 'Buy the clerk''s silence using discretionary campaign slush funds', 0, 0, -5, -20000, 15000, 14, 'clerk_hushed',
 'FORMER CITY CLERK ABRUPTLY WITHDRAWS ETHICS COMPLAINT',
 'Reporters noted the sudden departure of a finance clerk who had promised explosive testimony.'),
(10013, 1001, 'Dismiss the memos as draft notes and release official minutes', 0, 0, -2, 3500, 0, 4, NULL,
 'CITY HALL DISMISSES LEAKED MEMOS AS PRELIMINARY STAFF DRAFTS',
 'Spokespersons released bound council minutes to counter rumors of backroom contract disputes.'),

-- Event 1002: Final Pre-Election Fiscal Forecast
(10021, 1002, 'Invest budget surplus into neighborhood health clinics and parks', 0, 35000, 12, -35000, 0, -5, 'clinics_funded',
 'NEW NEIGHBORHOOD CLINICS TOP MAYOR''S AUTUMN BUDGET REPORT',
 'Voters across working-class wards welcomed walk-in health centers and evening pediatric hours.'),
(10022, 1002, 'Liquidate municipal parking lots to a shell corporation you co-own', 0, 0, -8, 20000, 24000, 16, 'parking_selloff',
 'FIRE-SALE OF CITY PARKING LOTS SPARKS PRE-ELECTION UPROAR',
 'Drivers faced immediate meter hikes after municipal garages were privatized in a closed session.'),
(10023, 1002, 'Maintain a balanced reserve cushion and freeze non-essential hiring', 0, 0, -2, 8000, 0, 0, NULL,
 'TREASURER REPORTS SOLVENT RESERVES IN AUTUMN FISCAL UPDATE',
 'Bond rating agencies reaffirmed the city''s credit outlook following disciplined autumn spending.'),

-- Event 1100: Salvage Subway Pumps Burn Out in Freeze (Callback: salvage_pumps)
(11001, 1100, 'Air-freight genuine industrial pumps and pay commuter restitution', 0, 0, 8, -32000, 0, -11, 'pumps_replaced',
 'EMERGENCY AIRLIFT OF INDUSTRIAL PUMPS REOPENS FLOODED SUBWAY',
 'Transit crews worked around the clock installing factory-new turbines after September''s faulty units failed.'),
(11002, 1100, 'Blame the transit union for maintenance neglect and pocket insurance claims', 0, 0, -9, 5000, 16000, 16, 'transit_insurance_scam',
 'TRANSIT UNION WALKOUT THREATENED AS MAYOR BLAMES MECHANICS FOR PUMP FAILURE',
 'Subway mechanics displayed scrap-yard serial plates to television cameras after City Hall blamed union crews.'),
(11003, 1100, 'Close the lower subway loop for a week and charter surface shuttle buses', 0, 0, -2, 3500, 0, 3, NULL,
 'COMMUTERS PACK SHUTTLE BUSES AS LOWER SUBWAY LOOP SHUTS DOWN',
 ' frigid queues formed outside downtown stations while mechanics repaired burnt-out tunnel drainage motors.'),

-- Event 1101: Civic Square Protests
(11011, 1101, 'Give a live public address from the balcony to calm the crowd', 60, 0, 10, 0, 0, -5, 'protest_calmed',
 'MAYOR''S CANDID SPEECH DEFUSES MASSIVE DOWNTOWN RALLY',
 'Addressing demonstrators directly from the City Hall balcony, the Mayor pledged open budget hearings and restored calm.'),
(11012, 1101, 'Order aggressive police dispersal and emergency curfews', 0, 0, -19, -15000, 0, 13, 'protest_crackdown',
 'CHAOS IN CIVIC SQUARE AS POLICE DISPERSE DEMONSTRATORS',
 'Riot units cleared downtown streets late last night, sparking outrage among civic groups and national press.'),
(11013, 1101, 'Release a written statement and wait for the rally to thin out', 0, 0, 1, 4000, 0, 0, NULL,
 'MAYOR ISSUES STATEMENT AS CROWDS THIN OUT AT MIDNIGHT',
 'City Hall promised a bipartisan review of utility rates; most protesters went home peacefully.'),
(11014, 1101, 'Hire off-duty marshals to quietly push crowds onto side avenues', 0, 0, -9, -8000, 8000, 9, 'protest_crackdown',
 'PERIMETER PUSH CLEARS CIVIC SQUARE AMID SHOUTING',
 'Side-street bottlenecks drew sharp criticism from reporters after unbadged contractors cleared plaza steps.'),

-- Event 1102: Grand Hotel Fundraising Gala
(11021, 1102, 'Refuse corporate checks and host a small-donor town hall instead', 0, 0, 10, -15000, 0, -7, 'clean_campaign',
 'SMALL-DONOR TOWN HALL PACKS AUDITORIUM AHEAD OF ELECTION',
 'Hundreds of residents contributed modest sums after the Mayor rejected corporate gala sponsorships.'),
(11022, 1102, 'Auction unwritten second-term board seats to the highest bidders', 0, 0, -6, 8000, 26000, 16, 'gala_payoffs',
 'LUXURY LIMOUSINES LINE GRAND HOTEL FOR CLOSED MAYORAL GALA',
 'Watchdogs demanded donor disclosures after wealthy contractors attended a private penthouse reception.'),
(11023, 1102, 'Give a standard keynote speech to the Chamber of Commerce', 0, 0, -2, 4000, 0, 0, NULL,
 'MAYOR TOUTS ECONOMIC STABILITY AT CHAMBER OF COMMERCE DINNER',
 'Business and civic leaders heard a conventional pitch for steady municipal growth.'),

-- Event 1201: Civil Rights Injunction (Callback: protest_crackdown)
(12011, 1201, 'Apologize publicly and establish an independent police review board', 0, 0, 9, -15000, 0, -10, 'crackdown_atoned',
 'MAYOR ESTABLISHES CIVILIAN POLICE REVIEW BOARD ON ELECTION EVE',
 'Federal judges lifted emergency monitors after City Hall pledged binding reforms to crowd-control rules.'),
(12012, 1201, 'Maintain strict curfews around downtown polling stations', 0, 0, -7, 0, 15000, 14, 'curfew_enforced',
 'JUDGE CONDEMNS ELECTION-EVE CURFEWS NEAR CIVIC SQUARE',
 'Civil liberties attorneys filed contempt motions after police barricades remained outside downtown precincts.'),
(12013, 1201, 'Promise post-election hearings and lift perimeter checkpoints', 0, 0, 1, 4000, 0, 0, NULL,
 'BARRICADES CLEARED AHEAD OF DAWN VOTING AS HEARINGS SET',
 'Municipal authorities withdrew riot patrols while scheduling formal council testimony after Election Day.'),

-- Event 1202: Union Turnout Mobilization (Callback: clean_campaign, forbidden: protest_crackdown)
(12021, 1202, 'Coordinate free union transit shuttles and open poll-watching', 0, 0, 10, -15000, 0, -5, 'union_turnout',
 'UNION SHUTTLES AND CIVIC MONITORS BOOST ELECTION-EVE ENERGY',
 'Working-class wards reported high enthusiasm as labor halls organized free transit to neighborhood polling sites.'),
(12022, 1202, 'Ask ward stewards to quietly distribute walk-around cash', 0, 0, -4, 0, 15000, 14, 'union_street_money',
 'MONITORS QUESTION UNREPORTED WALK-AROUND FUNDS IN LABOR WARDS',
 'Election clerks flagged envelopes handed to precinct canvassers late on Election Eve.'),
(12023, 1202, 'Thank the Trades Council and keep standard municipal bus schedules', 0, 0, 3, 0, 0, 0, NULL,
 'TRADES COUNCIL ENDORSES MAYOR ON EVE OF GENERAL ELECTION',
 'Labor leaders urged members to turn out at dawn following a grassroots autumn campaign.'),

-- Event 1203: Televised Mayoral Debate
(12031, 1203, 'Present audited achievements and challenge critics with hard facts', 55, 0, 10, 0, 0, -5, 'debate_won',
 'MAYOR COMMANDS TELEVISED DEBATE WITH DETAILED POLICY RECORD',
 'Snap polls showed undecided voters swinging toward the incumbent after a confident performance.'),
(12032, 1203, 'Use leaked opposition dossiers bought with dark money to smear rivals', 0, 0, 4, -15000, 15000, 14, 'dirty_debate',
 'BITTER PERSONAL ATTACKS DOMINATE FINAL MAYORAL DEBATE',
 'The live broadcast turned fiery as the Mayor unveiled unverified financial allegations against challengers.'),
(12033, 1203, 'Stick to safe talking points and emphasize continuity', 0, 0, 1, 4000, 0, 0, NULL,
 'CAUTIOUS DEBATE LEAVES MAYORAL RACE HEADED FOR PHOTO FINISH',
 'Neither candidate landed a knockout blow during a measured ninety-minute broadcast.'),

-- Event 1204: Election Eve Operations
(12041, 1204, 'Fund nonpartisan poll observers and free public transit to voting booths', 0, 20000, 9, -20000, 0, -6, 'fair_election',
 'HIGH TURNOUT AND SMOOTH VOTING REPORTED ACROSS ALL WARDS',
 'Free election-day bus fares and independent observers earned praise from civic monitors.'),
(12042, 1204, 'Pay ward bosses for walk-around cash and selective poll delays', 0, 0, 6, -15000, 15000, 16, 'ward_machine',
 'ELECTION MONITORS PROBE LONG LINES AND STREET MONEY REPORTS',
 'Opposition poll watchers alleged organized patronage crews operated outside key precinct doors.'),
(12043, 1204, 'Keep standard polling hours and deploy routine police escorts for ballot boxes', 0, 0, 1, 4000, 0, 0, NULL,
 'POLLS CLOSE QUIETLY AS BALLOT COUNTING BEGINS AT CITY HALL',
 'Election clerks reported normal turnout as sealed ballot boxes arrived at the central tabulating hall.'),
(12044, 1204, 'Sponsor civic street fairs beside polling hubs and double overtime ballots', 45, 0, 4, -8000, 0, 0, 'fair_election',
 'NEIGHBORHOOD CIVIC FAIRS LIFT LATE-AFTERNOON VOTER TURNOUT',
 'Voters braved brisk evening air after ward committees organized hot cider stands outside schools.'),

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
 'Rival trucking firms grumbled after backroom brokerage fees reshuffled midnight dock schedules.'),

-- Event 604: Don Moretti Demands Port Warehouse Leases (Callback: mob_pact)
(6041, 604, 'Tear up the February deal and reopen competitive warehouse bidding', 0, 0, 6, -25000, -8000, -14, 'mob_broken',
 'MAYOR CANCELS NO-BID PORT WAREHOUSE PLAN AMID TENDER REFORM',
 'Port Authority commissioners abruptly opened waterfront warehouse leases to public bidding.'),
(6042, 604, 'Hand Pier Seven warehouses directly to Moretti associates for a payoff', 0, 0, -8, 10000, 16000, 16, 'mob_warehouses',
 'POLITICALLY CONNECTED FIRMS WIN EXCLUSIVE PORT WAREHOUSE LEASES',
 'Shipping rivals protested after choice riverfront storage bays went to an unvetted holding group.'),
(6043, 604, 'Delay lease awards until next quarter under an internal legal review', 0, 0, -2, 3500, 0, 3, NULL,
 'PORT AUTHORITY DELAYS WAREHOUSE TENDER PENDING LEGAL REVIEW',
 'Municipal lawyers requested an extra quarterly audit before signing long-term pier leases.'),

-- Event 1003: Don Moretti Retaliatory Slowdown (Callback: mob_refused)
(10031, 1003, 'Hire outside union haulers and assign police escorts to finish civic projects', 0, 0, 8, -22000, 0, -5, 'mob_broken',
 'POLICE ESCORTS CLEAR SUPPLY BLOCKADE AT DOWNTOWN PAVING SITES',
 'City crews and union drivers completed key street projects despite mysterious supplier slowdowns.'),
(10032, 1003, 'Cut a quiet truce with Moretti over late-night concrete subcontracts', 0, 0, -6, 0, 16000, 14, 'mob_pact',
 'DELAYED CONCRETE DELIVERIES SUDDENLY RESUME ACROSS WARDS',
 'Supply bottlenecks vanished overnight following an unpublicized change in municipal subcontract lists.'),
(10033, 1003, 'Reroute city maintenance crews and conserve municipal asphalt stocks', 0, 0, -1, 4000, 0, 0, NULL,
 'PUBLIC WORKS ADAPTS SCHEDULES TO WEATHER SUPPLY DELAYS',
 'Engineers shifted minor repair crews onto priority avenues while contract disputes played out.');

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
