// The game screen code in one file: window setup and the 60 FPS loop, the gameplay
// actions (starting a term, answering calls, ending a month, triggering an ending),
// input routing, and every screen drawing routine (menu, desk, phone call, newspaper,
// ending and archives). This file is getting long, which is the next thing to fix.
#include "Game.hpp"
#include "Layout.hpp"

#include <algorithm>
#include <cmath>
#include <sstream>

using namespace std;
using namespace UIWidgets;

// Sets up the window, initializes the database, preloads fonts/textures, and creates all buttons.
Game::Game()
    : db_(Constants::DB_PATH) {

    createWindow(false);

    if (!db_.initialize(Constants::SCHEMA_PATH, Constants::SEED_PATH)) {
        statusBanner_ = "Database warning: " + db_.lastError();
    }

    // Preload fonts and desk textures so the first frame does not stutter.
    assets_.getSerifFont();
    assets_.getSerifBoldFont();
    assets_.getSerifItalicFont();
    assets_.getTexture("office_bg");
    assets_.getTexture("phone_idle");
    assets_.getTexture("newspaper_idle");
    assets_.getTexture("mayor");

    applyWindowIcon();

    if (assets_.hasAnyFallback() && statusBanner_.empty()) {
        statusBanner_ = "Note: One or more fallback assets active (check stderr log).";
    }

    for (size_t i = 0; i < 3; ++i) {
        slotCardBounds_[i] = sf::FloatRect(
            {Layout::SLOT_CARD_START_X + static_cast<float>(i) * Layout::SLOT_CARD_STEP_X, Layout::SLOT_CARD_Y},
            {Layout::SLOT_CARD_W, Layout::SLOT_CARD_H}
        );
    }
    refreshSlotSummaries();

    btnNewTerm_         = UIWidgets::Button(Layout::BTN_NEW_TERM, "BEGIN NEW TERM (SLOT 1)");
    btnContinue_        = UIWidgets::Button(Layout::BTN_CONTINUE, "RESUME SAVED TERM (SLOT 1)", slotSummaries_[0].occupied);
    btnHowToPlay_       = UIWidgets::Button(Layout::BTN_HOW_TO_PLAY, "HOW TO PLAY");
    btnTogglePreview_   = UIWidgets::Button(Layout::BTN_TOGGLE_PREVIEW, "EFFECTS: ON");
    btnArchives_        = UIWidgets::Button(Layout::BTN_ARCHIVES, "PAST TERMS");
    btnExit_            = UIWidgets::Button(Layout::BTN_EXIT, "EXIT GAME");
    btnDialoguePreview_ = UIWidgets::Button(Layout::BTN_DIALOGUE_PREVIEW, "EFFECTS: SHOWN", true, false, true);

    phoneHotspot_ = UIWidgets::Hotspot(
        sf::FloatRect({Constants::PHONE_HOTSPOT_X, Constants::PHONE_HOTSPOT_Y},
                      {Constants::PHONE_HOTSPOT_W, Constants::PHONE_HOTSPOT_H}),
        "phone_idle", "TELEPHONE"
    );
    newsHotspot_ = UIWidgets::Hotspot(
        sf::FloatRect({Constants::NEWS_HOTSPOT_X, Constants::NEWS_HOTSPOT_Y},
                      {Constants::NEWS_HOTSPOT_W, Constants::NEWS_HOTSPOT_H}),
        "newspaper_idle", "NEWSPAPER"
    );

    btnAdvanceMonth_   = UIWidgets::Button(Layout::BTN_ADVANCE_MONTH, "ANSWER CALLS TO END MONTH", false);
    btnFlee_           = UIWidgets::Button(
        Layout::BTN_FLEE,
        "FLEE COUNTRY (Needs " + UIWidgets::formatCurrency(Constants::FLEE_MIN_BALANCE) + " Personal)",
        false, true
    );
    btnBond_           = UIWidgets::Button(
        Layout::BTN_BOND,
        "EMERGENCY BOND (" + UIWidgets::formatCurrency(Constants::BOND_CASH_INJECTION, true) + ")",
        false, true
    );
    btnHubHelp_        = UIWidgets::Button(Layout::BTN_HUB_HELP, "?");
    btnHubMenu_        = UIWidgets::Button(Layout::BTN_HUB_MENU, "SAVE & MENU");
    btnCloseStatement_ = UIWidgets::Button(Layout::BTN_CLOSE_STATEMENT, "CONTINUE TO NEXT MONTH", true, false, true);
    btnCloseTutorial_  = UIWidgets::Button(Layout::BTN_CLOSE_TUTORIAL, "GOT IT -- START TERM", true, false, true);

    for (size_t i = 0; i < Constants::NUM_TAX_RATES; ++i) {
        taxNotchBounds_[i] = sf::FloatRect(
            {Layout::TAX_NOTCH_START_X + static_cast<float>(i) * Layout::TAX_NOTCH_STEP_X, Layout::TAX_NOTCH_Y},
            {Layout::TAX_NOTCH_W, Layout::TAX_NOTCH_H}
        );
    }

    btnNewsPrev_       = UIWidgets::Button(Layout::BTN_NEWS_PREV, "< NEWER PAGE", true, false, true);
    btnCloseNewspaper_ = UIWidgets::Button(Layout::BTN_NEWS_CLOSE, "CLOSE PAPER (ESC)", true, false, true);
    btnNewsNext_       = UIWidgets::Button(Layout::BTN_NEWS_NEXT, "OLDER PAGE >", true, false, true);

    btnEndingMenu_     = UIWidgets::Button(Layout::BTN_ENDING_MENU, "RETURN TO MAIN MENU", true, false, true);
    btnEndingArchives_ = UIWidgets::Button(Layout::BTN_ENDING_ARCHIVES, "VIEW PAST TERMS", true, false, true);

    btnArchivesPrev_   = UIWidgets::Button(Layout::BTN_ARCHIVES_PREV, "< NEWER PAGE", true, false, true);
    btnArchivesClear_  = UIWidgets::Button(Layout::BTN_ARCHIVES_CLEAR, "CLEAR ALL HISTORY", true, true, false);
    btnArchivesBack_   = UIWidgets::Button(Layout::BTN_ARCHIVES_BACK, "BACK TO MENU (ESC)", true, false, true);
    btnArchivesNext_   = UIWidgets::Button(Layout::BTN_ARCHIVES_NEXT, "OLDER PAGE >", true, false, true);

    audio_.playMusic("menu_theme.ogg");
}

// Loads the 3 save slot previews shown on the Main Menu.
void Game::refreshSlotSummaries() {
    for (int i = 0; i < 3; ++i) {
        slotSummaries_[static_cast<size_t>(i)] = db_.getSaveSlotSummary(i + 1);
    }
}

// Opens (or recreates) the SFML window in windowed or fullscreen mode and applies the 16:9 view.
void Game::createWindow(bool fullscreen) {
    isFullscreen_ = fullscreen;
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 4;

    if (fullscreen) {
        const sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
        window_.create(desktop, Constants::WINDOW_TITLE, sf::State::Fullscreen, settings);
    } else {
        window_.create(
            sf::VideoMode({Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT}),
            Constants::WINDOW_TITLE,
            sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize,
            sf::State::Windowed,
            settings
        );
    }

    window_.setFramerateLimit(Constants::FRAME_RATE);
    const sf::Vector2u actualSize = window_.getSize();
    applyLetterboxView(actualSize.x, actualSize.y);
}

// Uses the City Hall seal as the taskbar/titlebar icon when the PNG is available.
void Game::applyWindowIcon() {
    if (assets_.hasTextureFile("city_hall_seal")) {
        const sf::Image sealImg = assets_.getTexture("city_hall_seal").copyToImage();
        const sf::Vector2u sz = sealImg.getSize();
        if (sz.x > 0 && sz.y > 0) {
            window_.setIcon(sz, sealImg.getPixelsPtr());
        }
    }
}

// Switches between windowed and fullscreen mode and updates the mouse position.
void Game::toggleFullscreen() {
    createWindow(!isFullscreen_);
    applyWindowIcon();
    mouseWorldPos_ = window_.mapPixelToCoords(sf::Mouse::getPosition(window_));
}

// Keeps the game fixed at 16:9 by shrinking the SFML viewport and adding black bars
// on wider or taller windows so sprites and buttons never stretch.
void Game::applyLetterboxView(unsigned int windowWidth, unsigned int windowHeight) {
    lastWindowSize_ = {windowWidth, windowHeight};
    sf::View view(sf::FloatRect(
        {0.0f, 0.0f},
        {static_cast<float>(Constants::WINDOW_WIDTH), static_cast<float>(Constants::WINDOW_HEIGHT)}
    ));

    if (windowWidth > 0 && windowHeight > 0) {
        const float windowRatio = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);
        const float targetRatio = static_cast<float>(Constants::WINDOW_WIDTH) / static_cast<float>(Constants::WINDOW_HEIGHT);

        float sizeX = 1.0f;
        float sizeY = 1.0f;
        float posX  = 0.0f;
        float posY  = 0.0f;

        if (windowRatio > targetRatio) {
            // Window is wider than 16:9: shrink viewport width and center horizontally.
            sizeX = targetRatio / windowRatio;
            posX  = (1.0f - sizeX) * 0.5f;
        } else if (windowRatio < targetRatio) {
            // Window is taller than 16:9: shrink viewport height and center vertically.
            sizeY = windowRatio / targetRatio;
            posY  = (1.0f - sizeY) * 0.5f;
        }
        view.setViewport(sf::FloatRect({posX, posY}, {sizeX, sizeY}));
    }

    window_.setView(view);
}

// Main 60 FPS loop: read input -> update state/animations -> draw frame.
void Game::run() {
    sf::Clock frameClock;
    while (window_.isOpen()) {
        const float dt = frameClock.restart().asSeconds();
        handleEvents();
        update(dt);
        render();
    }
}

// Runs once every frame to advance animations/music fades and refresh button text and hover states.
void Game::update(float dt) {
    elapsedSeconds_ = animClock_.getElapsedTime().asSeconds();
    audio_.update(dt);

    switch (screen_) {
        case ScreenState::MAIN_MENU:
            updateMainMenu();
            break;
        case ScreenState::OFFICE_HUB:
            updateOfficeHub();
            break;
        case ScreenState::EVENT_DIALOGUE:
            for (UIWidgets::ChoiceCard& card : choiceCards_) {
                card.hovered = card.enabled && card.contains(mouseWorldPos_);
            }
            btnDialoguePreview_.label = hideChoiceEffects_ ? "EFFECTS: HIDDEN" : "EFFECTS: SHOWN";
            btnDialoguePreview_.updateHover(mouseWorldPos_);
            break;
        case ScreenState::NEWSPAPER_VIEW: {
            const int maxPage = maxNewspaperPage();
            newspaperPage_ = clamp(newspaperPage_, 0, maxPage);
            btnNewsPrev_.enabled = (newspaperPage_ > 0);
            btnNewsNext_.enabled = (newspaperPage_ < maxPage);
            btnNewsPrev_.updateHover(mouseWorldPos_);
            btnNewsNext_.updateHover(mouseWorldPos_);
            btnCloseNewspaper_.updateHover(mouseWorldPos_);
            break;
        }
        case ScreenState::ENDING_SCREEN:
            btnEndingMenu_.updateHover(mouseWorldPos_);
            btnEndingArchives_.updateHover(mouseWorldPos_);
            break;
        case ScreenState::ARCHIVES_VIEW:
            updateArchives();
            break;
    }
}

// Updates main menu button labels based on which save slot (1-3) is selected.
void Game::updateMainMenu() {
    if (audio_.currentMusic() != "menu_theme.ogg") {
        audio_.playMusic("menu_theme.ogg");
    }

    const SaveSlotSummary& sel = slotSummaries_[static_cast<size_t>(selectedSlotId_ - 1)];
    btnNewTerm_.isReadyAction = !sel.occupied;
    btnNewTerm_.label = sel.occupied
        ? ("OVERWRITE & NEW TERM (SLOT " + to_string(selectedSlotId_) + ")")
        : ("BEGIN NEW TERM (SLOT " + to_string(selectedSlotId_) + ")");
    btnContinue_.enabled = sel.occupied;
    btnContinue_.isReadyAction = sel.occupied;
    btnContinue_.label = sel.occupied
        ? ("RESUME TERM (SLOT " + to_string(selectedSlotId_) + " -- MONTH " + to_string(sel.currentMonth) + ")")
        : ("NO SAVED TERM IN SLOT " + to_string(selectedSlotId_));
    btnTogglePreview_.label = hideChoiceEffects_
        ? "EFFECTS: OFF (BLIND)"
        : "EFFECTS: ON";

    if (showTutorial_) {
        btnNewTerm_.hovered = btnContinue_.hovered = btnHowToPlay_.hovered = false;
        btnTogglePreview_.hovered = btnArchives_.hovered = btnExit_.hovered = false;
        btnCloseTutorial_.label = "GOT IT -- CLOSE";
        btnCloseTutorial_.updateHover(mouseWorldPos_);
        return;
    }

    btnNewTerm_.updateHover(mouseWorldPos_);
    btnContinue_.updateHover(mouseWorldPos_);
    btnHowToPlay_.updateHover(mouseWorldPos_);
    btnTogglePreview_.updateHover(mouseWorldPos_);
    btnArchives_.updateHover(mouseWorldPos_);
    btnExit_.updateHover(mouseWorldPos_);
}

// Updates desk badges (ringing phone, new newspaper) and bottom action buttons (End Month, Bond, Flee).
void Game::updateOfficeHub() {
    if (showTutorial_ || statementModal_) {
        // When a modal popup is open, disable hover on everything behind it.
        phoneHotspot_.hovered    = false;
        newsHotspot_.hovered     = false;
        btnAdvanceMonth_.hovered = false;
        btnFlee_.hovered         = false;
        btnBond_.hovered         = false;
        btnHubHelp_.hovered      = false;
        btnHubMenu_.hovered      = false;
        if (showTutorial_) {
            btnCloseTutorial_.label = "GOT IT -- START TERM";
            btnCloseTutorial_.updateHover(mouseWorldPos_);
        } else {
            btnCloseStatement_.updateHover(mouseWorldPos_);
        }
        return;
    }

    const int totalCalls = targetEventsForCurrentQueue();
    const int remainingCalls = max(0, totalCalls - city_.eventsCompletedInMonth);
    const bool hasCallsLeft = (remainingCalls > 0);

    phoneHotspot_.glowing     = hasCallsLeft;
    phoneHotspot_.showBadge   = hasCallsLeft;
    phoneHotspot_.urgentBadge = hasCallsLeft;
    phoneHotspot_.badgeText   = hasCallsLeft ? ("RINGING (" + to_string(remainingCalls) + ")") : "";
    phoneHotspot_.caption     = hasCallsLeft ? "TELEPHONE [P]" : "CALLS DONE";
    phoneHotspot_.hovered     = hasCallsLeft && phoneHotspot_.contains(mouseWorldPos_);

    newsHotspot_.glowing      = newsBadge_;
    newsHotspot_.showBadge    = newsBadge_;
    newsHotspot_.urgentBadge  = breakingNewsBadge_;
    newsHotspot_.badgeText    = breakingNewsBadge_ ? "BREAKING!" : (newsBadge_ ? "NEW ISSUE" : "");
    newsHotspot_.caption      = "NEWSPAPER [N]";
    newsHotspot_.hovered      = newsHotspot_.contains(mouseWorldPos_);

    btnAdvanceMonth_.enabled       = !hasCallsLeft;
    btnAdvanceMonth_.isReadyAction = !hasCallsLeft;
    if (btnAdvanceMonth_.enabled) {
        btnAdvanceMonth_.label = (city_.currentMonth >= Constants::MAX_MONTHS)
            ? "GO TO ELECTION NIGHT >>"
            : ("END " + UIWidgets::toUpperAscii(UIWidgets::monthName(city_.currentMonth)) + " >>");
    } else {
        btnAdvanceMonth_.label = "ANSWER CALLS FIRST ("
            + to_string(city_.eventsCompletedInMonth) + " OF " + to_string(totalCalls) + " DONE)";
    }
    btnAdvanceMonth_.updateHover(mouseWorldPos_);

    btnFlee_.enabled = city_.canFlee();
    btnFlee_.label = btnFlee_.enabled
        ? ("FLEE COUNTRY NOW (" + UIWidgets::formatCurrency(city_.personalBalance) + ")")
        : ("FLEE COUNTRY [Needs " + UIWidgets::formatCurrency(Constants::FLEE_MIN_BALANCE) + " Personal]");
    btnFlee_.updateHover(mouseWorldPos_);

    btnBond_.enabled = city_.canIssueEmergencyBond();
    if (city_.bondIssued) {
        btnBond_.label = "EMERGENCY BOND ALREADY USED";
    } else if (btnBond_.enabled) {
        btnBond_.label = "EMERGENCY BOND (+$"
            + to_string(Constants::BOND_CASH_INJECTION / 1000) + "k / "
            + to_string(Constants::BOND_POPULARITY_PENALTY) + "% App / +$"
            + to_string(Constants::BOND_EXTRA_UPKEEP / 1000) + "k/mo)";
    } else {
        btnBond_.label = "EMERGENCY BOND [Unlocks < "
            + UIWidgets::formatCurrency(Constants::BOND_TRIGGER_THRESHOLD) + "]";
    }
    btnBond_.updateHover(mouseWorldPos_);
    btnHubHelp_.updateHover(mouseWorldPos_);
    btnHubMenu_.updateHover(mouseWorldPos_);
}

// Updates page buttons and per-row Delete buttons on the Past Terms Archive screen.
void Game::updateArchives() {
    const int maxPage = maxArchivesPage();
    if (archivesPage_ > maxPage) {
        archivesPage_ = maxPage;
        rebuildArchivesDeleteButtons();
    }

    btnArchivesPrev_.enabled  = (archivesPage_ > 0);
    btnArchivesNext_.enabled  = (archivesPage_ < maxPage);
    btnArchivesClear_.enabled = !pastRunsCache_.empty();

    btnArchivesPrev_.updateHover(mouseWorldPos_);
    btnArchivesNext_.updateHover(mouseWorldPos_);
    btnArchivesClear_.updateHover(mouseWorldPos_);
    btnArchivesBack_.updateHover(mouseWorldPos_);

    for (auto& [runId, btn] : archiveDeleteButtons_) {
        btn.updateHover(mouseWorldPos_);
    }
}

// Creates one Delete button per visible row on the current page of the Past Terms Archive.
void Game::rebuildArchivesDeleteButtons() {
    archiveDeleteButtons_.clear();
    const int totalRuns = static_cast<int>(pastRunsCache_.size());
    archivesPage_ = clamp(archivesPage_, 0, maxArchivesPage());

    const int startIdx = archivesPage_ * RUNS_PER_PAGE;
    const int endIdx = min(totalRuns, startIdx + RUNS_PER_PAGE);

    float curY = Layout::ARCHIVES_ROW_START_Y;
    for (int i = startIdx; i < endIdx; ++i) {
        const RunRecord& r = pastRunsCache_[static_cast<size_t>(i)];
        UIWidgets::Button delBtn(
            sf::FloatRect({Layout::ARCHIVES_DEL_BTN_X, curY + 8.0f},
                          {Layout::ARCHIVES_DEL_BTN_W, Layout::ARCHIVES_DEL_BTN_H}),
            "DELETE",
            true,
            true,
            false
        );
        archiveDeleteButtons_.emplace_back(r.runId, move(delBtn));
        curY += Layout::ARCHIVES_ROW_STEP_Y;
    }
}

int Game::targetEventsForCurrentQueue() const {
    const int available = static_cast<int>(city_.monthQueue.size());
    return min(Constants::EVENTS_PER_MONTH, available);
}

bool Game::hasPendingCalls() const {
    return city_.eventsCompletedInMonth < targetEventsForCurrentQueue();
}

int Game::maxNewspaperPage() const {
    return max(0, (static_cast<int>(newsCache_.size()) - 1) / NEWS_PER_PAGE);
}

int Game::maxArchivesPage() const {
    return max(0, (static_cast<int>(pastRunsCache_.size()) - 1) / RUNS_PER_PAGE);
}

// Loads all news stories for this slot and opens the Newspaper overlay.
void Game::openNewspaper() {
    audio_.stopAllSfx();
    audio_.playSfx("page_flip");
    newsCache_ = db_.getAllNews(city_.slotId);
    newsBadge_ = false;
    breakingNewsBadge_ = false;
    newspaperPage_ = 0;
    screen_ = ScreenState::NEWSPAPER_VIEW;
}

// Loads all finished runs from SQLite and opens the Past Terms Archive overlay.
void Game::openArchives() {
    audio_.stopAllSfx();
    audio_.playSfx("page_flip");
    pastRunsCache_ = db_.getPastRuns();
    archivesPage_ = 0;
    rebuildArchivesDeleteButtons();
    screen_ = ScreenState::ARCHIVES_VIEW;
}

// Refreshes save slot previews and switches back to the Main Menu.
void Game::returnToMainMenu() {
    audio_.stopAllSfx();
    showTutorial_ = false;
    refreshSlotSummaries();
    audio_.playMusic("menu_theme.ogg");
    screen_ = ScreenState::MAIN_MENU;
}

// Switches background music as the year progresses, or plays crisis music when heat/month is high.
void Game::updateMusicForState() {
    if (city_.currentMonth >= Constants::CRISIS_MUSIC_MONTH ||
        city_.corruptionHeat >= Constants::HEAT_CRISIS_MUSIC_THRESHOLD) {
        audio_.playMusic("crisis_theme.ogg");
    } else if (city_.currentMonth >= 7) {
        audio_.playMusic("office_theme3.ogg");
    } else if (city_.currentMonth >= 4) {
        audio_.playMusic("office_theme2.ogg");
    } else {
        audio_.playMusic("office_theme.ogg");
    }
}

// Locks this month's calls into city_.monthQueue once so reloading cannot change them.
void Game::buildMonthQueueIfNeeded() {
    if (!city_.monthQueue.empty()) {
        return;
    }

    const vector<EventData> monthEvents = db_.getEventsForMonth(city_.currentMonth, city_.flags);
    for (const EventData& ev : monthEvents) {
        if (static_cast<int>(city_.monthQueue.size()) >= Constants::EVENTS_PER_MONTH) {
            break;
        }
        city_.monthQueue.push_back(ev.eventId);
    }
}

// Starts a brand-new 12-month term in the selected save slot, clearing any old save there.
void Game::startNewTerm() {
    db_.deleteSaveSlot(selectedSlotId_);

    const string sanitized = UIWidgets::sanitizeMayorName(mayorNameInput_);
    mayorNameInput_ = sanitized.empty() ? "Adam" : sanitized;
    city_.resetNewTerm(mayorNameInput_, selectedSlotId_);
    buildMonthQueueIfNeeded();
    db_.saveGame(city_);
    db_.recordHistoryPoint(city_.slotId, 0, city_.popularity, city_.cityReserves, city_.personalBalance);

    newsCache_.clear();
    historyCache_.clear();
    statementModal_.reset();
    newsBadge_ = false;
    breakingNewsBadge_ = false;
    currentEvent_.reset();
    ending_ = EndingType::NONE;
    statusBanner_.clear();

    refreshSlotSummaries();
    updateMusicForState();
    showTutorial_ = true;
    screen_ = ScreenState::OFFICE_HUB;
}

// Loads a saved term from SQLite and resumes at the office desk.
void Game::continueTerm() {
    if (!db_.loadGame(city_, selectedSlotId_)) {
        statusBanner_ = "Could not load saved game in Slot " + to_string(selectedSlotId_) + ".";
        return;
    }

    city_.mayorName = UIWidgets::sanitizeMayorName(city_.mayorName);
    if (city_.mayorName.empty()) {
        city_.mayorName = "Adam";
    }
    mayorNameInput_ = city_.mayorName;

    if (city_.monthQueue.empty()) {
        buildMonthQueueIfNeeded();
        db_.saveGame(city_);
    }

    // Backfill an initial point if resuming an older save created before run_history existed.
    if (db_.getRunHistory(city_.slotId).empty()) {
        db_.recordHistoryPoint(city_.slotId, max(0, city_.currentMonth - 1),
                               city_.popularity, city_.cityReserves, city_.personalBalance);
    }

    newsCache_ = db_.getAllNews(city_.slotId);
    statementModal_.reset();
    showTutorial_ = false;
    newsBadge_ = !newsCache_.empty();
    breakingNewsBadge_ = false;
    currentEvent_.reset();
    ending_ = EndingType::NONE;
    statusBanner_.clear();

    updateMusicForState();
    if (hasPendingCalls()) {
        audio_.playSfx("phone_ring");
    }
    screen_ = ScreenState::OFFICE_HUB;
}

// Opens the next queued phone call for this month and builds its clickable choice cards.
void Game::openNextTelephoneEvent() {
    if (!hasPendingCalls()) {
        return;
    }

    const int nextEventId = city_.monthQueue[static_cast<size_t>(city_.eventsCompletedInMonth)];
    currentEvent_ = db_.getEventById(nextEventId);
    if (!currentEvent_) {
        statusBanner_ = "Failed to load event ID " + to_string(nextEventId);
        return;
    }

    audio_.stopAllSfx();

    choiceCards_.clear();
    // Cap at 4 visible cards; shrink card height when all 4 are shown so they fit in the panel.
    const size_t numChoices = min<size_t>(currentEvent_->choices.size(), 4);
    const bool fourChoices = (numChoices >= 4);
    const float startY = fourChoices ? Layout::CHOICE_START_Y_4 : Layout::CHOICE_START_Y_3;
    const float cardH  = fourChoices ? Layout::CHOICE_HEIGHT_4  : Layout::CHOICE_HEIGHT_3;
    const float gapY   = fourChoices ? Layout::CHOICE_GAP_4     : Layout::CHOICE_GAP_3;

    for (size_t i = 0; i < numChoices; ++i) {
        const ChoiceData& c = currentEvent_->choices[i];
        const bool selectable = city_.meetsRequirements(c);
        const float y = startY + static_cast<float>(i) * (cardH + gapY);

        choiceCards_.emplace_back(
            sf::FloatRect({Layout::CHOICE_CARD_X, y}, {Layout::CHOICE_CARD_W, cardH}),
            static_cast<int>(i + 1),
            c,
            selectable
        );
    }

    screen_ = ScreenState::EVENT_DIALOGUE;
}

// Logs a one-time rumor article whenever hidden heat crosses a rumor threshold.
void Game::checkAndLogHeatRumors() {
    for (int i = 0; i < Constants::NUM_RUMOR_TIERS; ++i) {
        const int tier = Constants::RUMOR_TIERS[i];
        if (city_.corruptionHeat >= tier) {
            const string flag = "rumor_" + to_string(tier);
            if (!city_.hasFlag(flag)) {
                city_.addFlag(flag);
                if (optional<RumorData> rumor = db_.getRumorForTier(tier)) {
                    db_.logRumorToNews(city_.slotId, city_.currentMonth, *rumor);
                    breakingNewsBadge_ = true;
                }
            }
        }
    }
}

// Applies the player's choice, logs the newspaper story, saves, and checks for early game-over.
void Game::onChoiceSelected(const ChoiceData& choice) {
    if (!currentEvent_) {
        return;
    }

    audio_.playSfx("stamp_thud");

    city_.applyChoice(choice);
    db_.logDecision(city_.slotId, city_.currentMonth, currentEvent_->eventId, choice);
    checkAndLogHeatRumors();
    db_.saveGame(city_);

    newsCache_ = db_.getAllNews(city_.slotId);
    newsBadge_ = true;
    currentEvent_.reset();

    updateMusicForState();

    const EndingType immediate = city_.evaluateImmediateEnding();
    if (immediate != EndingType::NONE) {
        db_.recordHistoryPoint(city_.slotId, city_.currentMonth,
                               city_.popularity, city_.cityReserves, city_.personalBalance);
        triggerEnding(immediate, city_.currentMonth);
        return;
    }

    screen_ = ScreenState::OFFICE_HUB;
}

// Runs end-of-month taxes and upkeep, checks for bankruptcy/election, and shows the summary popup.
void Game::onAdvanceMonthClicked() {
    const int completedMonth = city_.currentMonth;
    const MonthlyStatement stmt = city_.advanceMonth();

    // Record the chart point before checking endings so the graph includes the final month.
    db_.recordHistoryPoint(city_.slotId, completedMonth,
                           city_.popularity, city_.cityReserves, city_.personalBalance);

    const EndingType upkeepEnding = city_.evaluateImmediateEnding();
    if (upkeepEnding != EndingType::NONE) {
        triggerEnding(upkeepEnding, completedMonth);
        return;
    }

    if (city_.currentMonth > Constants::MAX_MONTHS) {
        const EndingType electionEnding = city_.evaluateElectionEnding();
        triggerEnding(electionEnding, Constants::MAX_MONTHS);
        return;
    }

    buildMonthQueueIfNeeded();
    db_.saveGame(city_);

    updateMusicForState();
    statementModal_ = stmt;
    audio_.playSfx("page_flip");
}

// Issues the one-time emergency bond, prints a news article about it, and checks for recall.
void Game::onEmergencyBondClicked() {
    if (!city_.issueEmergencyBond()) {
        return;
    }

    ChoiceData bondLog;
    bondLog.deltaPopularity = Constants::BOND_POPULARITY_PENALTY;
    bondLog.deltaReserves   = Constants::BOND_CASH_INJECTION;
    bondLog.deltaPersonal   = 0;
    bondLog.newsHeadline    = "CITY HALL ISSUES EMERGENCY MUNICIPAL BAILOUT BOND";
    bondLog.newsBody        = "Faced with an acute cash crunch, the Mayor floated an emergency municipal debt note "
                              "adding immediate liquidity at the cost of higher monthly debt service.";

    db_.saveGame(city_);
    db_.logDecision(city_.slotId, city_.currentMonth, Constants::BOND_LOG_EVENT_ID, bondLog);
    newsCache_ = db_.getAllNews(city_.slotId);
    newsBadge_ = true;

    const EndingType immediate = city_.evaluateImmediateEnding();
    if (immediate != EndingType::NONE) {
        db_.recordHistoryPoint(city_.slotId, city_.currentMonth,
                               city_.popularity, city_.cityReserves, city_.personalBalance);
        triggerEnding(immediate, city_.currentMonth);
    }
}

// Records the final chart point and triggers either escape or airport arrest.
void Game::onFleeClicked() {
    if (!city_.canFlee()) {
        return;
    }
    db_.recordHistoryPoint(city_.slotId, city_.currentMonth,
                           city_.popularity, city_.cityReserves, city_.personalBalance);
    const EndingType flightEnding = city_.evaluateFlightEnding();
    triggerEnding(flightEnding, city_.currentMonth);
}

// Ends the run, saves it to the past-terms archive, deletes the active save slot, and plays ending audio.
void Game::triggerEnding(EndingType ending, int monthsSurvived) {
    ending_ = ending;
    endingMonthsSurvived_ = monthsSurvived;

    // Load news and chart history before deleting the save slot, because ON DELETE CASCADE wipes them.
    newsCache_    = db_.getAllNews(city_.slotId);
    historyCache_ = db_.getRunHistory(city_.slotId);
    db_.recordPastRun(city_, ending_, endingMonthsSurvived_);
    db_.deleteSaveSlot(city_.slotId);
    refreshSlotSummaries();

    audio_.stopAllSfx();
    switch (ending) {
        case EndingType::HOUSE_RAID:
        case EndingType::CAUGHT_FLEEING:
            audio_.playSfx("siren");
            break;
        case EndingType::HONEST_REELECTION:
        case EndingType::CORRUPT_REELECTION:
            audio_.playSfx("cheering");
            break;
        case EndingType::AIRPORT_ESCAPE:
            audio_.playSfx("jet_escape");
            break;
        case EndingType::BANKRUPTCY:
        case EndingType::VOTED_OUT_EARLY:
        case EndingType::VOTED_OUT_ELECTION:
        case EndingType::NONE:
        default:
            audio_.playSfx("gavel");
            break;
    }

    if (ending == EndingType::HONEST_REELECTION || ending == EndingType::AIRPORT_ESCAPE) {
        audio_.playMusic("menu_theme.ogg");
    } else {
        audio_.playMusic("crisis_theme.ogg");
    }

    screen_ = ScreenState::ENDING_SCREEN;
}

// Polls SFML 3 window events and routes input to the active screen.
// In SFML 3, pollEvent() returns std::optional<sf::Event>; we check its type with
// event->is<...>() or extract its data pointer with event->getIf<...>().
// Mouse clicks go through mapPixelToCoords so coordinates stay in 1280x720 even when resized.
void Game::handleEvents() {
    while (const optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
            return;
        }

        if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            applyLetterboxView(resized->size.x, resized->size.y);
            mouseWorldPos_ = window_.mapPixelToCoords(sf::Mouse::getPosition(window_));
        }

        if (const auto* moved = event->getIf<sf::Event::MouseMoved>()) {
            mouseWorldPos_ = window_.mapPixelToCoords(moved->position);
        }

        if (const auto* entered = event->getIf<sf::Event::TextEntered>()) {
            if (screen_ == ScreenState::MAIN_MENU) {
                handleMainMenuTextEntered(entered->unicode);
            }
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::F11 ||
                (keyPressed->code == sf::Keyboard::Key::Enter && keyPressed->alt)) {
                toggleFullscreen();
                return; // Recreating the window invalidates leftover events in this frame
            }
            handleKeyPressed(*keyPressed);
        }

        if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseBtn->button == sf::Mouse::Button::Left) {
                const sf::Vector2f clickPos = window_.mapPixelToCoords(mouseBtn->position);
                mouseWorldPos_ = clickPos;

                switch (screen_) {
                    case ScreenState::MAIN_MENU:      handleMainMenuClick(clickPos); break;
                    case ScreenState::OFFICE_HUB:     handleOfficeHubClick(clickPos); break;
                    case ScreenState::EVENT_DIALOGUE: handleDialogueClick(clickPos); break;
                    case ScreenState::NEWSPAPER_VIEW: handleNewspaperClick(clickPos); break;
                    case ScreenState::ENDING_SCREEN:  handleEndingClick(clickPos); break;
                    case ScreenState::ARCHIVES_VIEW:  handleArchivesClick(clickPos); break;
                }
            }
        }
    }
}

// Routes keyboard presses to whichever screen is currently open.
void Game::handleKeyPressed(const sf::Event::KeyPressed& keyEvent) {
    const sf::Keyboard::Key key = keyEvent.code;

    // Ignore 'M' on the main menu so the player can type it in the mayor's name.
    if (key == sf::Keyboard::Key::M && screen_ != ScreenState::MAIN_MENU) {
        audio_.toggleMute();
        return;
    }

    if (showTutorial_) {
        if (key == sf::Keyboard::Key::Escape ||
            key == sf::Keyboard::Key::Space ||
            key == sf::Keyboard::Key::Enter) {
            dismissTutorial();
        }
        return;
    }

    switch (screen_) {
        case ScreenState::EVENT_DIALOGUE:
            handleDialogueKeyPress(key);
            break;
        case ScreenState::OFFICE_HUB:
            handleOfficeHubKey(key);
            break;
        case ScreenState::NEWSPAPER_VIEW:
            if (key == sf::Keyboard::Key::Escape) {
                audio_.playSfx("page_flip");
                screen_ = ScreenState::OFFICE_HUB;
            } else if (key == sf::Keyboard::Key::Left && newspaperPage_ > 0) {
                audio_.playSfx("page_flip");
                --newspaperPage_;
            } else if (key == sf::Keyboard::Key::Right && newspaperPage_ < maxNewspaperPage()) {
                audio_.playSfx("page_flip");
                ++newspaperPage_;
            }
            break;
        case ScreenState::ENDING_SCREEN:
            if (key == sf::Keyboard::Key::Escape) {
                returnToMainMenu();
            }
            break;
        case ScreenState::ARCHIVES_VIEW:
            if (key == sf::Keyboard::Key::Escape) {
                returnToMainMenu();
            } else if (key == sf::Keyboard::Key::Left && archivesPage_ > 0) {
                audio_.playSfx("page_flip");
                --archivesPage_;
                rebuildArchivesDeleteButtons();
            } else if (key == sf::Keyboard::Key::Right && archivesPage_ < maxArchivesPage()) {
                audio_.playSfx("page_flip");
                ++archivesPage_;
                rebuildArchivesDeleteButtons();
            }
            break;
        case ScreenState::MAIN_MENU:
            break;
    }
}

// Closes the end-of-month popup and rings the phone if the new month has calls waiting.
void Game::dismissStatementModal() {
    statementModal_.reset();
    if (hasPendingCalls()) {
        audio_.playSfx("phone_ring");
    }
}

// Closes the 1-page How to Play overlay and rings the phone if starting a term with calls waiting.
void Game::dismissTutorial() {
    showTutorial_ = false;
    audio_.playSfx("page_flip");
    if (screen_ == ScreenState::OFFICE_HUB && !statementModal_ && hasPendingCalls()) {
        audio_.playSfx("phone_ring");
    }
}

// Changes the tax slider level if valid, saves the change, and plays a page-flip sound.
void Game::changeTaxRate(int newIndex) {
    if (newIndex < 0 || newIndex >= Constants::NUM_TAX_RATES || newIndex == city_.taxRateIndex) {
        return;
    }
    city_.setTaxRate(newIndex);
    db_.saveGame(city_);
    audio_.playSfx("page_flip");
}

// Keyboard shortcuts on the office desk:
// P/C = answer phone, N = open newspaper, Space/Enter = end month, Left/Right = change tax rate.
void Game::handleOfficeHubKey(sf::Keyboard::Key key) {
    if (statementModal_) {
        if (key == sf::Keyboard::Key::Space ||
            key == sf::Keyboard::Key::Enter ||
            key == sf::Keyboard::Key::Escape) {
            dismissStatementModal();
        }
        return;
    }

    if (key == sf::Keyboard::Key::P || key == sf::Keyboard::Key::C) {
        if (hasPendingCalls()) {
            openNextTelephoneEvent();
        }
    } else if (key == sf::Keyboard::Key::N) {
        openNewspaper();
    } else if (key == sf::Keyboard::Key::Space || key == sf::Keyboard::Key::Enter) {
        if (!hasPendingCalls()) {
            audio_.playSfx("stamp_thud");
            onAdvanceMonthClicked();
        }
    } else if (key == sf::Keyboard::Key::Left || key == sf::Keyboard::Key::LBracket) {
        changeTaxRate(city_.taxRateIndex - 1);
    } else if (key == sf::Keyboard::Key::Right || key == sf::Keyboard::Key::RBracket) {
        changeTaxRate(city_.taxRateIndex + 1);
    } else if (key == sf::Keyboard::Key::F1 || key == sf::Keyboard::Key::Slash) {
        audio_.playSfx("page_flip");
        showTutorial_ = true;
    }
}

// Handles typing the mayor's name on the Main Menu (Backspace deletes, max 18 ASCII chars).
void Game::handleMainMenuTextEntered(char32_t unicode) {
    if (showTutorial_) {
        return;
    }
    if (unicode == 8) {
        if (!mayorNameInput_.empty()) {
            mayorNameInput_.pop_back();
        }
    } else if (unicode >= 32 && unicode < 127) {
        if (mayorNameInput_.size() < 18) {
            mayorNameInput_.push_back(static_cast<char>(unicode));
        }
    }
}

// Handles clicks on the 3 save slot cards and the Main Menu buttons.
void Game::handleMainMenuClick(sf::Vector2f mousePos) {
    if (showTutorial_) {
        if (btnCloseTutorial_.contains(mousePos)) {
            dismissTutorial();
        }
        return;
    }

    for (int i = 0; i < 3; ++i) {
        const size_t idx = static_cast<size_t>(i);
        if (slotCardBounds_[idx].contains(mousePos)) {
            if (selectedSlotId_ != i + 1) {
                selectedSlotId_ = i + 1;
                audio_.playSfx("page_flip");
                const SaveSlotSummary& sum = slotSummaries_[idx];
                if (sum.occupied && !sum.mayorName.empty()) {
                    mayorNameInput_ = UIWidgets::sanitizeMayorName(sum.mayorName);
                }
            }
            return;
        }
    }

    if (btnNewTerm_.contains(mousePos)) {
        audio_.playSfx("stamp_thud");
        startNewTerm();
    } else if (btnContinue_.enabled && btnContinue_.contains(mousePos)) {
        audio_.playSfx("stamp_thud");
        continueTerm();
    } else if (btnHowToPlay_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        showTutorial_ = true;
    } else if (btnTogglePreview_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        hideChoiceEffects_ = !hideChoiceEffects_;
    } else if (btnArchives_.contains(mousePos)) {
        openArchives();
    } else if (btnExit_.contains(mousePos)) {
        window_.close();
    }
}

// Handles clicks on the office desk: tax slider, telephone, newspaper, and bottom action buttons.
void Game::handleOfficeHubClick(sf::Vector2f mousePos) {
    if (showTutorial_) {
        if (btnCloseTutorial_.contains(mousePos)) {
            dismissTutorial();
        }
        return;
    }

    if (statementModal_) {
        if (btnCloseStatement_.contains(mousePos)) {
            dismissStatementModal();
        }
        return;
    }

    if (btnHubHelp_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        showTutorial_ = true;
        return;
    }

    if (btnHubMenu_.contains(mousePos)) {
        db_.saveGame(city_);
        returnToMainMenu();
        return;
    }

    for (int i = 0; i < Constants::NUM_TAX_RATES; ++i) {
        if (taxNotchBounds_[static_cast<size_t>(i)].contains(mousePos)) {
            changeTaxRate(i);
            return;
        }
    }

    if (phoneHotspot_.contains(mousePos)) {
        if (hasPendingCalls()) {
            openNextTelephoneEvent();
        }
        return;
    }

    if (newsHotspot_.contains(mousePos)) {
        openNewspaper();
        return;
    }

    if (!hasPendingCalls() && btnAdvanceMonth_.contains(mousePos)) {
        audio_.playSfx("stamp_thud");
        onAdvanceMonthClicked();
        return;
    }

    if (city_.canIssueEmergencyBond() && btnBond_.contains(mousePos)) {
        audio_.playSfx("stamp_thud");
        onEmergencyBondClicked();
        return;
    }

    if (city_.canFlee() && btnFlee_.contains(mousePos)) {
        audio_.playSfx("stamp_thud");
        onFleeClicked();
        return;
    }
}

// Handles clicks during a phone call: Blind Mode toggle or one of the enabled choice cards.
void Game::handleDialogueClick(sf::Vector2f mousePos) {
    if (!currentEvent_) {
        screen_ = ScreenState::OFFICE_HUB;
        return;
    }

    if (btnDialoguePreview_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        hideChoiceEffects_ = !hideChoiceEffects_;
        return;
    }

    for (size_t i = 0; i < choiceCards_.size() && i < currentEvent_->choices.size(); ++i) {
        if (choiceCards_[i].enabled && choiceCards_[i].contains(mousePos)) {
            onChoiceSelected(currentEvent_->choices[i]);
            return;
        }
    }
}

// Keyboard shortcuts during a phone call: 1-4 picks a choice, H toggles Blind Mode.
void Game::handleDialogueKeyPress(sf::Keyboard::Key key) {
    if (!currentEvent_) {
        return;
    }
    if (key == sf::Keyboard::Key::H) {
        audio_.playSfx("page_flip");
        hideChoiceEffects_ = !hideChoiceEffects_;
        return;
    }

    int idx = -1;
    if (key == sf::Keyboard::Key::Num1 || key == sf::Keyboard::Key::Numpad1) idx = 0;
    if (key == sf::Keyboard::Key::Num2 || key == sf::Keyboard::Key::Numpad2) idx = 1;
    if (key == sf::Keyboard::Key::Num3 || key == sf::Keyboard::Key::Numpad3) idx = 2;
    if (key == sf::Keyboard::Key::Num4 || key == sf::Keyboard::Key::Numpad4) idx = 3;

    if (idx >= 0 && static_cast<size_t>(idx) < choiceCards_.size()) {
        const size_t choiceIdx = static_cast<size_t>(idx);
        if (choiceCards_[choiceIdx].enabled) {
            onChoiceSelected(currentEvent_->choices[choiceIdx]);
        }
    }
}

// Handles page flipping and closing on the Newspaper screen.
void Game::handleNewspaperClick(sf::Vector2f mousePos) {
    if (btnCloseNewspaper_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        screen_ = ScreenState::OFFICE_HUB;
        return;
    }
    if (newspaperPage_ > 0 && btnNewsPrev_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        --newspaperPage_;
        return;
    }
    if (newspaperPage_ < maxNewspaperPage() && btnNewsNext_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        ++newspaperPage_;
        return;
    }
}

// Handles Return to Menu and View Past Terms buttons on the Ending screen.
void Game::handleEndingClick(sf::Vector2f mousePos) {
    if (btnEndingMenu_.contains(mousePos)) {
        returnToMainMenu();
        return;
    }
    if (btnEndingArchives_.contains(mousePos)) {
        openArchives();
        return;
    }
}

// Handles pagination, Clear All History, and per-row Delete buttons on the Archives screen.
void Game::handleArchivesClick(sf::Vector2f mousePos) {
    if (btnArchivesBack_.contains(mousePos)) {
        returnToMainMenu();
        return;
    }
    if (!pastRunsCache_.empty() && btnArchivesClear_.contains(mousePos)) {
        audio_.playSfx("stamp_thud");
        db_.clearAllPastRuns();
        pastRunsCache_.clear();
        archivesPage_ = 0;
        rebuildArchivesDeleteButtons();
        return;
    }
    if (archivesPage_ > 0 && btnArchivesPrev_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        --archivesPage_;
        rebuildArchivesDeleteButtons();
        return;
    }
    if (archivesPage_ < maxArchivesPage() && btnArchivesNext_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        ++archivesPage_;
        rebuildArchivesDeleteButtons();
        return;
    }

    for (const auto& [runId, btn] : archiveDeleteButtons_) {
        if (btn.contains(mousePos)) {
            audio_.playSfx("stamp_thud");
            db_.deletePastRun(runId);
            pastRunsCache_ = db_.getPastRuns();
            rebuildArchivesDeleteButtons();
            return;
        }
    }
}

void Game::drawBackdropDim(uint8_t alpha) {
    sf::RectangleShape overlay({static_cast<float>(Constants::WINDOW_WIDTH),
                                static_cast<float>(Constants::WINDOW_HEIGHT)});
    overlay.setFillColor(sf::Color(10, 8, 6, alpha));
    window_.draw(overlay);
}

void Game::drawDoubleFrame(sf::FloatRect outer, sf::Color fill, sf::Color outerCol,
                           sf::Color innerCol, float outerThickness, float inset) {
    drawPanel(window_, outer, fill, outerCol, outerThickness);
    const sf::FloatRect inner(
        {outer.position.x + inset, outer.position.y + inset},
        {outer.size.x - inset * 2.0f, outer.size.y - inset * 2.0f}
    );
    drawPanel(window_, inner, sf::Color::Transparent, innerCol, 1.0f);
}

// Draws the background image, the active screen, and any status/mute banners, then flips the frame.
void Game::render() {
    // Re-sync the 16:9 viewport if the OS resized the window without sending an event.
    const sf::Vector2u currentSize = window_.getSize();
    if (currentSize != lastWindowSize_ && currentSize.x > 0 && currentSize.y > 0) {
        applyLetterboxView(currentSize.x, currentSize.y);
        mouseWorldPos_ = window_.mapPixelToCoords(sf::Mouse::getPosition(window_));
    }

    window_.clear(sf::Color(14, 12, 10));

    // Scale office_bg to fill the 1280x720 virtual screen
    const sf::Texture& bgTex = assets_.getTexture("office_bg");
    sf::Sprite bgSprite(bgTex);
    const sf::Vector2u bgSize = bgTex.getSize();
    if (bgSize.x > 0 && bgSize.y > 0) {
        bgSprite.setScale({
            static_cast<float>(Constants::WINDOW_WIDTH) / static_cast<float>(bgSize.x),
            static_cast<float>(Constants::WINDOW_HEIGHT) / static_cast<float>(bgSize.y)
        });
    }
    window_.draw(bgSprite);

    switch (screen_) {
        case ScreenState::MAIN_MENU:      renderMainMenu(); break;
        case ScreenState::OFFICE_HUB:     renderOfficeHub(); break;
        case ScreenState::EVENT_DIALOGUE: renderOfficeHub(); renderEventDialogue(); break;
        case ScreenState::NEWSPAPER_VIEW: renderOfficeHub(); renderNewspaperView(); break;
        case ScreenState::ENDING_SCREEN:  renderEndingScreen(); break;
        case ScreenState::ARCHIVES_VIEW:  renderArchivesView(); break;
    }

    if (showTutorial_) {
        renderTutorialModal();
    }

    renderStatusBanner();
    window_.display();
}

// Draws the title screen with 3 save slot cards, mayor name box, and menu buttons.
void Game::renderMainMenu() {
    const sf::Font& font   = assets_.getSerifFont();
    const sf::Font& bold   = assets_.getSerifBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();

    drawBackdropDim(185);
    drawDoubleFrame(Layout::MENU_PANEL, sf::Color(26, 20, 16, 248), sf::Color(188, 152, 84), sf::Color(112, 90, 54));

    // Top seal + mayor portrait (centers the portrait if the seal image is missing)
    const sf::FloatRect portraitBox = assets_.hasTextureFile("city_hall_seal")
        ? Layout::MENU_PORTRAIT_RIGHT : Layout::MENU_PORTRAIT_CENTER;
    if (assets_.hasTextureFile("city_hall_seal")) {
        drawFittedSprite(window_, assets_.getTexture("city_hall_seal"), Layout::MENU_SEAL_BOX, 0.0f);
    }
    drawPanel(window_, portraitBox, sf::Color(35, 52, 78), sf::Color(198, 162, 88), 2.0f);
    drawFittedSprite(window_, assets_.getTexture("mayor"), portraitBox, 4.0f);

    drawCenteredText(window_, "THE MAYOR'S OFFICE", bold, 32, sf::Color(244, 224, 164), 640.0f, 156.0f);
    drawCenteredText(window_, "Survive 12 months as Mayor -- balance approval, city funds, and secret deals",
                     italic, 15, sf::Color(210, 198, 176), 640.0f, 194.0f);
    drawRule(window_, 266.0f, 218.0f, 748.0f, 1.0f, COLOR_BRONZE);

    // 3 clickable save slot cards
    for (int i = 0; i < 3; ++i) {
        const size_t idx = static_cast<size_t>(i);
        const sf::FloatRect& card = slotCardBounds_[idx];
        const SaveSlotSummary& sum = slotSummaries_[idx];
        const bool selected = (selectedSlotId_ == i + 1);
        const bool hovered  = !showTutorial_ && card.contains(mouseWorldPos_);

        const sf::Color fill = selected ? COLOR_PAPER : (hovered ? sf::Color(46, 36, 28, 248) : COLOR_WOOD_BOX);
        const sf::Color edge = selected ? sf::Color(168, 36, 30) : (hovered ? sf::Color(224, 186, 98) : sf::Color(126, 104, 64));
        const sf::Color head = selected ? COLOR_RED : COLOR_GOLD_TEXT;
        const sf::Color body = selected ? COLOR_INK : COLOR_LIGHT_TEXT;
        const sf::Color sub  = selected ? COLOR_INK_MUTED : sf::Color(168, 158, 142);

        drawPanel(window_, card, fill, edge, selected ? 2.5f : 1.5f);
        drawText(window_, "SLOT " + to_string(i + 1) + (selected ? "  [SELECTED]" : ""),
                 bold, 13, head, card.position.x + 12.0f, card.position.y + 8.0f);

        if (sum.occupied) {
            drawRightText(window_, "Mo " + to_string(sum.currentMonth) + "/" + to_string(Constants::MAX_MONTHS),
                          bold, 12, selected ? COLOR_GREEN : COLOR_HUD_GREEN,
                          card.position.x + card.size.x - 12.0f, card.position.y + 9.0f);
            drawText(window_, formatMayorTitle(sum.mayorName), bold, 14, body,
                     card.position.x + 12.0f, card.position.y + 29.0f, card.size.x - 24.0f);
            drawText(window_, "App: " + to_string(sum.popularity) + "%  |  " + formatCurrency(sum.cityReserves),
                     font, 12, sub, card.position.x + 12.0f, card.position.y + 50.0f, card.size.x - 24.0f);
        } else {
            drawText(window_, "EMPTY SLOT", bold, 14, body, card.position.x + 12.0f, card.position.y + 30.0f);
            drawText(window_, selected ? "Ready for a new term" : "Click to select",
                     italic, 12, sub, card.position.x + 12.0f, card.position.y + 50.0f);
        }
    }

    // Mayor name input box with blinking cursor
    drawPanel(window_, Layout::MENU_NAME_BOX, COLOR_PAPER, sf::Color(92, 74, 52), 1.5f);
    const bool showCursor = !showTutorial_ && (static_cast<int>(elapsedSeconds_ * 2.0f) % 2 == 0);
    drawText(window_, "Mayor Name:  " + mayorNameInput_ + (showCursor ? "_" : ""),
             bold, 16, COLOR_INK, Layout::MENU_NAME_BOX.position.x + 16.0f, Layout::MENU_NAME_BOX.position.y + 12.0f, 300.0f);
    drawRightText(window_, "Type to edit", italic, 12, COLOR_INK_MUTED,
                  Layout::MENU_NAME_BOX.position.x + Layout::MENU_NAME_BOX.size.x - 14.0f,
                  Layout::MENU_NAME_BOX.position.y + 15.0f);

    btnNewTerm_.draw(window_, bold, 15);
    btnContinue_.draw(window_, bold, 15);
    drawRule(window_, 440.0f, 488.0f, 400.0f, 1.0f, COLOR_BRONZE);
    btnHowToPlay_.draw(window_, bold, 14);
    btnTogglePreview_.draw(window_, bold, 13);
    btnArchives_.draw(window_, bold, 14);
    btnExit_.draw(window_, bold, 14);
}

// Draws the top stats bar: mayor name/month, approval bar, treasury + net/mo, personal cash, and menu button.
void Game::renderHud() {
    const sf::Font& font = assets_.getSerifFont();
    const sf::Font& bold = assets_.getSerifBoldFont();
    const sf::Color labelCol(198, 176, 126);

    drawPanel(window_, Layout::HUD_BAR, COLOR_WOOD_DARK, COLOR_GOLD_EDGE, 2.0f);

    // 1. Mayor name and month
    drawPanel(window_, Layout::HUD_MAYOR_BOX, COLOR_WOOD_BOX, COLOR_BRONZE, 1.0f);
    drawText(window_, formatMayorTitle(city_.mayorName), bold, 14, COLOR_GOLD_TEXT, 32.0f, 21.0f, 210.0f);
    drawRightText(window_, "SLOT " + to_string(city_.slotId), bold, 11, sf::Color(186, 164, 114), 296.0f, 22.0f);
    const string calText = string(monthName(city_.currentMonth))
                         + "  --  Month " + to_string(min(city_.currentMonth, Constants::MAX_MONTHS))
                         + " of " + to_string(Constants::MAX_MONTHS);
    drawText(window_, calText, font, 14, COLOR_LIGHT_TEXT, 32.0f, 43.0f, 264.0f);

    // 2. Public approval bar
    drawPanel(window_, Layout::HUD_APPROVAL_BOX, COLOR_WOOD_BOX, COLOR_BRONZE, 1.0f);
    drawText(window_, "PUBLIC APPROVAL", bold, 12, labelCol, 328.0f, 21.0f);
    const sf::Color appCol = city_.popularity >= Constants::POPULARITY_REELECTION_MIN ? COLOR_HUD_GREEN
                           : (city_.popularity >= 30 ? COLOR_HUD_AMBER : COLOR_HUD_RED);
    drawRightText(window_, to_string(city_.popularity) + "%", bold, 14, appCol, 564.0f, 19.0f);
    StatBar(Layout::HUD_APPROVAL_BAR, "", city_.popularity, Constants::MAX_POPULARITY).draw(window_, font);

    // 3. City treasury and monthly net forecast
    drawPanel(window_, Layout::HUD_TREASURY_BOX, COLOR_WOOD_BOX, COLOR_BRONZE, 1.0f);
    drawText(window_, "CITY TREASURY", bold, 12, labelCol, 596.0f, 21.0f);
    const int netMo = city_.getMonthlyNetBudget();
    drawRightText(window_, "Net " + formatCurrency(netMo, true) + "/mo", font, 12,
                  netMo >= 0 ? COLOR_HUD_GREEN : COLOR_HUD_RED, 862.0f, 21.0f);
    drawText(window_, formatCurrency(city_.cityReserves), bold, 19,
             city_.cityReserves > 35000 ? sf::Color(238, 232, 214) : COLOR_HUD_RED, 596.0f, 39.0f);

    // 4. Personal cash
    drawPanel(window_, Layout::HUD_PERSONAL_BOX, COLOR_WOOD_BOX, COLOR_BRONZE, 1.0f);
    drawText(window_, "PERSONAL CASH", bold, 12, labelCol, 894.0f, 21.0f);
    drawRightText(window_,
                  city_.canFlee() ? "FLIGHT READY" : ("Flight: $" + to_string(Constants::FLEE_MIN_BALANCE / 1000) + "k"),
                  font, 12, city_.canFlee() ? sf::Color(245, 208, 98) : sf::Color(198, 188, 168), 1090.0f, 21.0f);
    drawText(window_, formatCurrency(city_.personalBalance), bold, 19,
             city_.canFlee() ? sf::Color(248, 214, 104) : sf::Color(238, 232, 214), 894.0f, 39.0f);

    btnHubHelp_.draw(window_, bold, 18);
    btnHubMenu_.draw(window_, bold, 12);
}

// Draws the main office desk: HUD, clickable phone & newspaper, task card + tax picker, and action bar.
void Game::renderOfficeHub() {
    const sf::Font& font = assets_.getSerifFont();
    const sf::Font& bold = assets_.getSerifBoldFont();

    renderHud();
    phoneHotspot_.draw(window_, assets_, elapsedSeconds_);
    newsHotspot_.draw(window_, assets_, elapsedSeconds_);

    const int totalCalls = targetEventsForCurrentQueue();
    const int remainingCalls = max(0, totalCalls - city_.eventsCompletedInMonth);
    const bool readyToAdvance = (remainingCalls == 0);

    // Center task card on the desk
    drawPanel(window_, Layout::DESK_BLOTTER, COLOR_PAPER,
              readyToAdvance ? sf::Color(38, 116, 56) : sf::Color(86, 68, 48), readyToAdvance ? 2.5f : 1.5f);

    const string monthUpper = toUpperAscii(monthName(city_.currentMonth));
    const string heading = readyToAdvance
        ? ("ALL " + monthUpper + " CALLS DONE -- READY TO END MONTH")
        : ("MONTHLY TASKS  --  " + monthUpper + " CALL "
           + to_string(city_.eventsCompletedInMonth + 1) + "/" + to_string(totalCalls));
    drawText(window_, heading, bold, 13, readyToAdvance ? COLOR_GREEN : COLOR_RED, 436.0f, 493.0f, 408.0f);
    drawRule(window_, 434.0f, 513.0f, 412.0f, 1.0f, sf::Color(168, 152, 124));

    string statusMsg;
    if (!readyToAdvance) {
        statusMsg = "You have " + to_string(remainingCalls) + " call" + (remainingCalls > 1 ? "s" : "")
                  + " waiting. Click the ringing Telephone (or press P) to answer.";
    } else if (city_.currentMonth < Constants::MAX_MONTHS) {
        statusMsg = "All " + to_string(totalCalls) + " calls done for " + string(monthName(city_.currentMonth))
                  + ". Set your Tax Rate below, check the Newspaper, or click End Month.";
    } else {
        statusMsg = "All December calls are done. Click below to go to Election Night.";
    }
    drawWrappedText(window_, statusMsg, font, 13, COLOR_INK, 436.0f, 520.0f, 412.0f, 1.14f);

    // 5-notch tax rate picker inside the desk card
    drawRule(window_, 434.0f, 562.0f, 412.0f, 1.0f, sf::Color(168, 152, 124));
    const int appMo = city_.getMonthlyTaxPopularityDelta();
    const string taxLine = string("TAX RATE: ") + Constants::TAX_RATE_NAMES[city_.taxRateIndex]
                         + "  (Net " + formatCurrency(city_.getMonthlyNetBudget(), true) + "/mo, Approval "
                         + (appMo >= 0 ? "+" : "") + to_string(appMo) + "%/mo)";
    drawText(window_, taxLine, bold, 12, sf::Color(48, 38, 28), 434.0f, 569.0f, 412.0f);

    for (size_t i = 0; i < Constants::NUM_TAX_RATES; ++i) {
        const sf::FloatRect& notchRect = taxNotchBounds_[i];
        const bool selected = (static_cast<size_t>(city_.taxRateIndex) == i);
        const bool hovered  = !showTutorial_ && !statementModal_ && notchRect.contains(mouseWorldPos_);

        const sf::Color fill = selected ? COLOR_RED : (hovered ? sf::Color(216, 202, 174) : sf::Color(226, 216, 194));
        const sf::Color edge = selected ? sf::Color(58, 20, 18) : sf::Color(118, 100, 72);
        const sf::Color ink  = selected ? sf::Color(248, 240, 224) : COLOR_INK;
        drawPanel(window_, notchRect, fill, edge, selected ? 2.0f : 1.0f);
        drawCenteredText(window_, Constants::TAX_RATE_SHORT_NAMES[i], bold, 12, ink,
                         notchRect.position.x + notchRect.size.x * 0.5f, notchRect.position.y + 8.0f);
    }

    btnBond_.draw(window_, bold, 12);
    btnAdvanceMonth_.draw(window_, bold, 14);
    btnFlee_.draw(window_, bold, 14);

    if (statementModal_) {
        renderMonthlyStatementModal();
    }
}

// Draws the end-of-month financial summary popup after clicking End Month.
void Game::renderMonthlyStatementModal() {
    if (!statementModal_) {
        return;
    }

    const MonthlyStatement& st = *statementModal_;
    const sf::Font& font   = assets_.getSerifFont();
    const sf::Font& bold   = assets_.getSerifBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();

    drawBackdropDim(195);
    drawDoubleFrame(Layout::STATEMENT_MODAL, COLOR_PAPER, COLOR_INK_RULE, sf::Color(126, 108, 82));

    drawCenteredText(window_, "END OF MONTH SUMMARY  --  " + toUpperAscii(monthName(st.settledMonth)),
                     bold, 20, COLOR_INK, 640.0f, 180.0f);
    drawCenteredText(window_, "Tax Rate: " + string(Constants::TAX_RATE_NAMES[st.taxRateIndex]),
                     italic, 14, COLOR_INK_MUTED, 640.0f, 210.0f);
    drawRule(window_, 394.0f, 236.0f, 492.0f, 2.0f, COLOR_INK_RULE);

    auto drawRow = [&](float y, const string& left, const string& right, sf::Color col, bool isBold = false) {
        drawText(window_, left, isBold ? bold : font, 16, COLOR_INK, 402.0f, y);
        drawRightText(window_, right, bold, 16, col, 878.0f, y);
    };

    drawRow(252.0f, "Taxes Collected:", formatCurrency(st.taxCollected, true), COLOR_GREEN);
    drawRow(284.0f, "Monthly City Upkeep:", formatCurrency(-st.baseUpkeep, true), COLOR_RED);
    if (st.bondDebtService > 0) {
        drawRow(316.0f, "Emergency Bond Payment:", formatCurrency(-st.bondDebtService, true), COLOR_RED);
    } else {
        drawRow(316.0f, "Bond Payment:", "$0", COLOR_INK_MUTED);
    }

    drawRule(window_, 394.0f, 350.0f, 492.0f, 1.0f, sf::Color(156, 138, 110));
    drawRow(362.0f, "Net Treasury Change:", formatCurrency(st.netBudget, true),
            st.netBudget >= 0 ? COLOR_GREEN : COLOR_RED, true);

    const string popStr = (st.popularityDelta > 0 ? "+" : "") + to_string(st.popularityDelta) + "%";
    drawRow(396.0f, "Tax Approval Change:", popStr,
            st.popularityDelta > 0 ? COLOR_GREEN : (st.popularityDelta < 0 ? COLOR_RED : COLOR_INK_MUTED), true);

    drawRule(window_, 394.0f, 430.0f, 492.0f, 2.0f, COLOR_INK_RULE);
    drawCenteredText(window_, "New Treasury: " + formatCurrency(st.newReserves)
                              + "   |   New Approval: " + to_string(st.newPopularity) + "%",
                     bold, 16, COLOR_INK, 640.0f, 446.0f);

    btnCloseStatement_.draw(window_, bold, 14);
}

// Draws the skippable 1-page How to Play briefing card (auto-opens on a brand-new term).
void Game::renderTutorialModal() {
    const sf::Font& font   = assets_.getSerifFont();
    const sf::Font& bold   = assets_.getSerifBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();

    drawBackdropDim(210);
    drawDoubleFrame(Layout::TUTORIAL_MODAL, COLOR_PAPER, COLOR_INK_RULE, sf::Color(126, 108, 82));

    drawCenteredText(window_, "HOW TO PLAY", bold, 24, COLOR_INK, 640.0f, 152.0f);
    drawCenteredText(window_, "Survive 12 months in City Hall and win re-election", italic, 14, COLOR_INK_MUTED, 640.0f, 184.0f);
    drawRule(window_, 346.0f, 210.0f, 588.0f, 2.0f, COLOR_INK_RULE);

    const pair<const char*, const char*> items[] = {
        { "GOAL",
          "Reach Month 12 with 55%+ Approval. Avoid $0 Treasury, 0% Approval, or getting raided." },
        { "YOUR DESK",
          "Answer the Telephone [P], set your Tax Rate, check the Newspaper [N], then click End Month." },
        { "RISK & ESCAPE",
          "Shady deals grow Personal Cash ($120k to flee), but raise hidden Heat and trigger leaks or raids." }
    };

    float y = 230.0f;
    for (const auto& [heading, body] : items) {
        drawText(window_, heading, bold, 14, COLOR_RED, 354.0f, y);
        drawWrappedText(window_, body, font, 15, COLOR_INK, 354.0f, y + 22.0f, 572.0f, 1.24f);
        y += 84.0f;
        drawRule(window_, 346.0f, y - 10.0f, 588.0f, 1.0f, sf::Color(186, 172, 146));
    }

    drawCenteredText(window_, "Press Space, Enter, or Esc to continue  (reopen anytime with ?)",
                     italic, 13, COLOR_INK_MUTED, 640.0f, 492.0f);
    btnCloseTutorial_.draw(window_, bold, 15);
}

// Draws the incoming phone call overlay: caller portrait, speech text, and clickable choice cards.
void Game::renderEventDialogue() {
    if (!currentEvent_) {
        return;
    }

    const sf::Font& font   = assets_.getSerifFont();
    const sf::Font& bold   = assets_.getSerifBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();

    drawBackdropDim(205);
    drawDoubleFrame(Layout::DIALOGUE_PANEL, sf::Color(32, 24, 18, 252), COLOR_GOLD_EDGE, COLOR_BRONZE, 2.5f);

    // Caller portrait on the left
    drawPanel(window_, Layout::DIALOGUE_PHOTO_MOUNT, COLOR_PAPER, sf::Color(92, 74, 52), 1.5f);
    drawPanel(window_, Layout::DIALOGUE_PORTRAIT, sf::Color(42, 62, 90, 255), sf::Color(72, 58, 42), 1.5f);
    drawFittedSprite(window_, assets_.getTexture(currentEvent_->portraitKey), Layout::DIALOGUE_PORTRAIT, 2.0f);

    const float mountCenterX = Layout::DIALOGUE_PHOTO_MOUNT.position.x + Layout::DIALOGUE_PHOTO_MOUNT.size.x * 0.5f;
    drawCenteredText(window_, toUpperAscii(currentEvent_->speakerName), bold, 16, COLOR_INK, mountCenterX, 336.0f, 212.0f);
    drawCenteredText(window_, "INCOMING CALL", italic, 12, COLOR_INK_MUTED, mountCenterX, 360.0f);

    // Caller dialogue sheet on the right
    drawPanel(window_, Layout::DIALOGUE_MEMO_SHEET, COLOR_PAPER, sf::Color(92, 74, 52), 1.5f);
    const string callHeader = "PHONE CALL  |  " + toUpperAscii(monthName(city_.currentMonth))
                            + " -- CALL " + to_string(city_.eventsCompletedInMonth + 1)
                            + " OF " + to_string(targetEventsForCurrentQueue());
    drawText(window_, callHeader, bold, 13, COLOR_RED, 368.0f, 121.0f);
    drawRightText(window_, "Treasury: " + formatCurrency(city_.cityReserves) + "  |  Approval: " + to_string(city_.popularity) + "%",
                  bold, 13, sf::Color(48, 38, 28), 1162.0f, 121.0f);

    drawRule(window_, 368.0f, 146.0f, 794.0f, 2.0f, COLOR_INK_RULE);
    drawRule(window_, 368.0f, 150.0f, 794.0f, 1.0f, sf::Color(118, 98, 72));
    drawWrappedText(window_, "\"" + currentEvent_->dialogueText + "\"",
                    font, 21, COLOR_INK, 368.0f, 170.0f, Layout::DIALOGUE_MEMO_SHEET.size.x - 52.0f, 1.32f);

    drawRule(window_, 368.0f, 352.0f, 794.0f, 1.0f, sf::Color(168, 152, 124));
    const string keyHint = "CHOOSE YOUR DECISION (OR PRESS 1-" + to_string(max<size_t>(1, choiceCards_.size())) + "):";
    drawText(window_, keyHint, bold, 13, COLOR_INK_MUTED, 368.0f, 361.0f);
    btnDialoguePreview_.draw(window_, bold, 11);

    for (const ChoiceCard& card : choiceCards_) {
        card.draw(window_, assets_, city_, hideChoiceEffects_);
    }
}

void Game::renderStatusBanner() {
    const sf::Font& font = assets_.getSerifFont();
    const sf::Font& bold = assets_.getSerifBoldFont();

    if (!statusBanner_.empty()) {
        drawPanel(window_, Layout::STATUS_BANNER, sf::Color(55, 32, 18, 230), sf::Color(220, 165, 80), 1.0f);
        drawText(window_, statusBanner_, font, 12, sf::Color(255, 230, 185), 20.0f, 696.0f);
    }

    if (audio_.isMuted()) {
        drawPanel(window_, Layout::MUTE_BANNER, sf::Color(52, 22, 20, 235), sf::Color(218, 168, 86), 1.0f);
        drawCenteredText(window_, (screen_ == ScreenState::MAIN_MENU) ? "AUDIO MUTED" : "AUDIO MUTED (M)",
                         bold, 11, sf::Color(250, 234, 194), 1195.0f, 698.0f);
    } else if (screen_ == ScreenState::OFFICE_HUB && !showTutorial_ && !statementModal_) {
        drawPanel(window_, sf::FloatRect({1196.0f, 696.0f}, {72.0f, 20.0f}), sf::Color(20, 16, 12, 200), COLOR_BRONZE, 1.0f);
        drawCenteredText(window_, "M: Mute", font, 11, sf::Color(198, 188, 168), 1232.0f, 698.0f);
    }
}

// Draws color-coded stat impact pills on a newspaper article so outcomes scan at a glance.
static void drawNewsEffects(sf::RenderTarget& target, const NewsEntry& story,
                            const sf::Font& font, const sf::Font& bold, const sf::Font& italic,
                            float startX, float y) {
    float curX = startX;
    auto drawSeg = [&](const string& text, sf::Color col, const sf::Font& fnt) {
        sf::Text seg(fnt, text, 13);
        seg.setFillColor(col);
        seg.setPosition({round(curX), round(y)});
        target.draw(seg);
        const sf::FloatRect sb = seg.getLocalBounds();
        curX += sb.size.x + sb.position.x;
    };

    const sf::Color inkGold(124, 82, 18);
    drawSeg("Impact:  ", COLOR_INK_MUTED, bold);

    bool any = false;
    if (story.deltaPopularity != 0) {
        any = true;
        const bool pos = (story.deltaPopularity > 0);
        drawSeg(string("Approval ") + (pos ? "+" : "") + to_string(story.deltaPopularity) + "%",
                pos ? COLOR_GREEN : COLOR_RED, bold);
    }
    if (story.deltaReserves != 0) {
        if (any) drawSeg("   |   ", COLOR_INK_MUTED, font);
        any = true;
        drawSeg("Treasury " + formatCurrency(story.deltaReserves, true),
                story.deltaReserves > 0 ? COLOR_GREEN : COLOR_RED, bold);
    }
    if (story.deltaPersonal != 0) {
        if (any) drawSeg("   |   ", COLOR_INK_MUTED, font);
        any = true;
        drawSeg("Personal " + formatCurrency(story.deltaPersonal, true),
                story.deltaPersonal > 0 ? inkGold : COLOR_RED, bold);
    }
    if (!any) {
        drawSeg("No immediate money or approval change", COLOR_INK_MUTED, italic);
    }
}

// Draws the paginated Newspaper overlay showing past decisions and red heat-rumor warnings.
void Game::renderNewspaperView() {
    const sf::Font& font   = assets_.getSerifFont();
    const sf::Font& bold   = assets_.getSerifBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();

    drawBackdropDim(215);
    drawDoubleFrame(Layout::NEWSPAPER_SHEET, COLOR_PAPER, COLOR_INK_RULE, sf::Color(118, 102, 78));

    // Newspaper masthead
    drawPanel(window_, Layout::NEWSPAPER_EAR_LEFT, COLOR_PAPER_ALT, COLOR_INK_RULE, 1.0f);
    drawText(window_, "CITY EDITION\nWeather: Fair", font, 11, COLOR_INK, 205.0f, 51.0f);
    drawPanel(window_, Layout::NEWSPAPER_EAR_RIGHT, COLOR_PAPER_ALT, COLOR_INK_RULE, 1.0f);
    drawText(window_, "PRICE: 5 CENTS\nCity Hall Desk", font, 11, COLOR_INK, 948.0f, 51.0f);

    drawCenteredText(window_, "THE METROPOLITAN CHRONICLE", bold, 26, COLOR_INK, 640.0f, 46.0f);
    drawCenteredText(window_, "\"Your City's Daily News & Politics\"", italic, 11, COLOR_INK_MUTED, 640.0f, 78.0f);
    drawRule(window_, 196.0f, 100.0f, 888.0f, 2.0f, COLOR_INK_RULE);
    drawRule(window_, 196.0f, 104.0f, 888.0f, 1.0f, COLOR_INK_RULE);

    drawText(window_, "VOL. CXIV  No. 42", bold, 12, COLOR_INK, 202.0f, 108.0f);
    drawCenteredText(window_, "CITY HALL, " + toUpperAscii(monthName(city_.currentMonth)) + "  --  YEAR 1",
                     bold, 12, COLOR_INK, 640.0f, 108.0f);
    drawRightText(window_, "PAGE " + to_string(newspaperPage_ + 1) + " OF " + to_string(maxNewspaperPage() + 1),
                  bold, 12, COLOR_INK, 1080.0f, 108.0f);
    drawRule(window_, 196.0f, 126.0f, 888.0f, 2.0f, COLOR_INK_RULE);

    if (newsCache_.empty()) {
        drawCenteredText(window_, "NO NEWS YET", bold, 22, COLOR_INK, 640.0f, 290.0f);
        drawCenteredText(window_, "No decisions have been made yet this term.", italic, 18, COLOR_INK_MUTED, 640.0f, 336.0f);
        drawCenteredText(window_, "Click the Telephone on your desk to take your first call.", italic, 18, COLOR_INK_MUTED, 640.0f, 364.0f);
    } else {
        const int startIdx = newspaperPage_ * NEWS_PER_PAGE;
        const int endIdx = min(static_cast<int>(newsCache_.size()), startIdx + NEWS_PER_PAGE);

        float curY = 138.0f;
        const int totalStories = static_cast<int>(newsCache_.size());
        for (int i = startIdx; i < endIdx; ++i) {
            const NewsEntry& story = newsCache_[static_cast<size_t>(i)];
            // Negative event IDs mark hidden-heat rumor articles (skip -99 from older saves).
            const bool isRumor = (story.eventId < 0 && story.eventId != -99);
            const sf::FloatRect cardRect({198.0f, curY}, {884.0f, 136.0f});
            if (isRumor) {
                drawDoubleFrame(cardRect, COLOR_PAPER_ALT, COLOR_RED, COLOR_RED, 2.0f, 4.0f);
            } else {
                drawPanel(window_, cardRect, COLOR_PAPER_ALT, sf::Color(156, 140, 114), 1.0f);
            }

            const float leftX  = 216.0f;
            const float rightX = 1064.0f;
            const float textW  = 848.0f;
            const string monthUpper = toUpperAscii(monthName(story.month));

            drawText(window_, isRumor ? ("BREAKING RUMOR  |  " + monthUpper) : ("CITY NEWS  |  " + monthUpper),
                     bold, 12, isRumor ? COLOR_RED : COLOR_INK_MUTED, leftX, curY + 9.0f);
            drawRightText(window_, isRumor ? "INVESTIGATIVE DESK" : ("STORY #" + to_string(totalStories - i)),
                          bold, 11, isRumor ? COLOR_RED : COLOR_INK_MUTED, rightX, curY + 10.0f);

            string headline = story.headline;
            const string prefix = "[INVESTIGATIVE DESK] ";
            if (headline.starts_with(prefix)) {
                headline = headline.substr(prefix.size());
            }

            drawText(window_, headline, bold, 20, isRumor ? COLOR_RED : COLOR_INK, leftX, curY + 26.0f, textW);
            drawRule(window_, leftX, curY + 53.0f, textW, 1.0f, isRumor ? COLOR_RED : sf::Color(186, 172, 146));
            drawWrappedText(window_, "CITY HALL -- " + story.articleBody, font, 16, COLOR_INK, leftX, curY + 60.0f, textW, 1.24f);

            if (isRumor) {
                drawText(window_, "Warning: Investigators are looking closer at City Hall.",
                         italic, 13, COLOR_RED, leftX, curY + 108.0f);
            } else {
                drawNewsEffects(window_, story, font, bold, italic, leftX, curY + 108.0f);
            }

            curY += 146.0f;
        }
    }

    // Compact live City Hall snapshot strip at the foot of the broadsheet
    drawPanel(window_, sf::FloatRect({198.0f, 582.0f}, {884.0f, 32.0f}), COLOR_PAPER_ALT, sf::Color(156, 140, 114), 1.0f);
    const string ledger = "CITY HALL BRIEF:   Approval " + to_string(city_.popularity) + "%"
                        + "   |   Treasury " + formatCurrency(city_.cityReserves)
                        + "   |   Tax: " + string(Constants::TAX_RATE_NAMES[city_.taxRateIndex])
                        + "   |   Printed Stories: " + to_string(newsCache_.size());
    drawCenteredText(window_, ledger, bold, 12, COLOR_INK_MUTED, 640.0f, 591.0f, 860.0f);

    drawRule(window_, 196.0f, 624.0f, 888.0f, 2.0f, COLOR_INK_RULE);
    btnNewsPrev_.draw(window_, bold, 14);
    btnCloseNewspaper_.draw(window_, bold, 14);
    btnNewsNext_.draw(window_, bold, 14);
}

// Picks the broadsheet banner label and accent color for each ending.
static pair<const char*, sf::Color> endingBannerStyle(EndingType ending) {
    const sf::Color goldInk(128, 86, 20);
    switch (ending) {
        case EndingType::HONEST_REELECTION:  return { "ELECTION EXTRA   |   HONEST RE-ELECTION", COLOR_GREEN };
        case EndingType::CORRUPT_REELECTION: return { "ELECTION EXTRA   |   THE VELVET MACHINE", goldInk };
        case EndingType::AIRPORT_ESCAPE:     return { "SPECIAL EDITION   |   MIDNIGHT ESCAPE", goldInk };
        case EndingType::CAUGHT_FLEEING:     return { "SPECIAL EDITION   |   ARRESTED ON THE TARMAC", COLOR_RED };
        case EndingType::HOUSE_RAID:         return { "SPECIAL EDITION   |   FEDERAL INDICTMENT", COLOR_RED };
        case EndingType::BANKRUPTCY:         return { "SPECIAL EDITION   |   MUNICIPAL DEFAULT", COLOR_RED };
        case EndingType::VOTED_OUT_EARLY:    return { "SPECIAL EDITION   |   RECALLED FROM OFFICE", COLOR_RED };
        case EndingType::VOTED_OUT_ELECTION: return { "ELECTION EXTRA   |   DEFEATED AT THE POLLS", COLOR_RED };
        case EndingType::NONE:
        default:                             return { "FINAL EDITION   |   END OF TERM REPORT", COLOR_INK_RULE };
    }
}

// Draws the final special-edition newspaper when a term ends: epilogue, chart, headlines, and heat reveal.
void Game::renderEndingScreen() {
    const sf::Font& font   = assets_.getSerifFont();
    const sf::Font& bold   = assets_.getSerifBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();
    const EndingInfo& info = endingInfo(ending_);
    const auto [bannerLabel, accentCol] = endingBannerStyle(ending_);

    drawBackdropDim(225);
    drawDoubleFrame(Layout::ENDING_SHEET, COLOR_PAPER, COLOR_INK_RULE, sf::Color(118, 102, 78));

    // Newspaper masthead + dramatic outcome banner + oversized front-page headline
    drawCenteredText(window_, "THE METROPOLITAN CHRONICLE", bold, 26, COLOR_INK, 640.0f, 38.0f);
    drawPanel(window_, Layout::ENDING_BANNER, accentCol, COLOR_INK_RULE, 1.5f);
    drawCenteredText(window_, bannerLabel, bold, 13, sf::Color(248, 242, 226), 640.0f, 79.0f, 960.0f);

    drawCenteredText(window_, info.title, bold, 30, accentCol, 640.0f, 108.0f, 980.0f);
    drawRule(window_, 148.0f, 148.0f, 984.0f, 2.0f, COLOR_INK_RULE);
    drawRule(window_, 148.0f, 152.0f, 984.0f, 1.0f, COLOR_INK_RULE);

    // Left top: story epilogue + prominent front-page photo (if present)
    const string photoKey = "ending_" + toLowerAscii(info.code);
    const string leadStory = "CITY HALL -- " + string(info.epilogue);
    if (assets_.hasTextureFile(photoKey)) {
        drawWrappedText(window_, leadStory, font, 15, COLOR_INK, 148.0f, 162.0f, 362.0f, 1.24f);
        drawDoubleFrame(Layout::ENDING_PHOTO, sf::Color(28, 24, 20), COLOR_INK_RULE, sf::Color(168, 148, 112), 2.0f, 3.0f);
        drawFittedSprite(window_, assets_.getTexture(photoKey), Layout::ENDING_PHOTO, 4.0f);
        drawCenteredText(window_, "FRONT PAGE PHOTO", italic, 10, COLOR_INK_MUTED,
                         Layout::ENDING_PHOTO.position.x + Layout::ENDING_PHOTO.size.x * 0.5f, 287.0f);
    } else {
        drawWrappedText(window_, leadStory, font, 16, COLOR_INK, 148.0f, 162.0f, 596.0f, 1.24f);
    }

    // Left middle: 12-month performance chart
    renderEndingChart(Layout::ENDING_CHART);

    // Left bottom: key headlines from this term
    drawRule(window_, 148.0f, 474.0f, 596.0f, 1.0f, sf::Color(168, 152, 124));
    drawText(window_, "KEY HEADLINES FROM YOUR TERM", bold, 13, COLOR_RED, 148.0f, 481.0f);
    if (newsCache_.empty()) {
        drawText(window_, "No headlines were recorded before the term ended.", italic, 14, COLOR_INK_MUTED, 148.0f, 504.0f);
    } else {
        float hY = 502.0f;
        for (const NewsEntry& n : newsCache_) {
            const bool isRumor = (n.eventId < 0 && n.eventId != -99);
            string headline = n.headline;
            const string prefix = "[INVESTIGATIVE DESK] ";
            if (headline.starts_with(prefix)) {
                headline = headline.substr(prefix.size());
            }
            const string line = "[" + toUpperAscii(monthName(n.month)) + "]  " + headline;
            sf::Text hTxt(bold, wrapText(line, bold, 13, 592.0f), 13);
            hTxt.setFillColor(isRumor ? COLOR_RED : COLOR_INK);
            const sf::FloatRect hb = hTxt.getLocalBounds();
            if (hY + hb.size.y + hb.position.y > 612.0f) break;
            hTxt.setPosition({148.0f, hY});
            window_.draw(hTxt);
            hY += hb.size.y + hb.position.y + 8.0f;
        }
    }

    // Right column: final stats summary + hidden corruption reveal
    drawRule(window_, 758.0f, 162.0f, 1.5f, 450.0f, COLOR_INK_RULE);
    drawPanel(window_, Layout::ENDING_AUDIT_BOX, COLOR_PAPER_ALT, COLOR_INK_RULE, 1.5f);
    drawCenteredText(window_, "END-OF-TERM SUMMARY", bold, 16, COLOR_INK, 952.0f, 174.0f);
    drawRule(window_, 788.0f, 200.0f, 328.0f, 1.0f, COLOR_INK_RULE);

    auto drawStatRow = [&](float y, const string& label, const string& val, sf::Color valCol) {
        drawText(window_, label, font, 15, COLOR_INK_MUTED, 792.0f, y);
        drawRightText(window_, val, bold, 15, valCol, 1112.0f, y);
        drawRule(window_, 792.0f, y + 26.0f, 320.0f, 1.0f, sf::Color(186, 172, 146));
    };

    drawStatRow(212.0f, "Mayor:", formatMayorTitle(city_.mayorName), COLOR_INK);
    drawStatRow(248.0f, "Months in Office:", to_string(endingMonthsSurvived_) + " of " + to_string(Constants::MAX_MONTHS), COLOR_INK);
    drawStatRow(284.0f, "Final Approval:", to_string(city_.popularity) + "%",
                city_.popularity >= Constants::POPULARITY_REELECTION_MIN ? COLOR_GREEN : COLOR_RED);
    drawStatRow(320.0f, "Final Treasury:", formatCurrency(city_.cityReserves),
                city_.cityReserves > 0 ? COLOR_GREEN : COLOR_RED);
    drawStatRow(356.0f, "Personal Cash:", formatCurrency(city_.personalBalance), COLOR_INK);

    const sf::Color heatCol = (city_.corruptionHeat >= Constants::HEAT_CORRUPT_ELECTION_MIN) ? COLOR_RED : COLOR_GREEN;
    drawDoubleFrame(Layout::ENDING_HEAT_BOX, COLOR_PAPER, heatCol, heatCol, 2.0f, 4.0f);
    drawCenteredText(window_, "HIDDEN CORRUPTION REPORT", bold, 13, heatCol, 952.0f, 416.0f);
    drawCenteredText(window_, "CORRUPTION HEAT: " + to_string(city_.corruptionHeat) + "%", bold, 22, heatCol, 952.0f, 442.0f);

    // Visual heat bar with 85% raid threshold tick
    drawPanel(window_, Layout::ENDING_HEAT_BAR, sf::Color(220, 210, 188), COLOR_INK_RULE, 1.0f);
    const float heatRatio = clamp(static_cast<float>(city_.corruptionHeat) / static_cast<float>(Constants::MAX_HEAT), 0.0f, 1.0f);
    if (heatRatio > 0.0f) {
        sf::RectangleShape heatFill({(Layout::ENDING_HEAT_BAR.size.x - 2.0f) * heatRatio, Layout::ENDING_HEAT_BAR.size.y - 2.0f});
        heatFill.setPosition({Layout::ENDING_HEAT_BAR.position.x + 1.0f, Layout::ENDING_HEAT_BAR.position.y + 1.0f});
        heatFill.setFillColor(heatCol);
        window_.draw(heatFill);
    }
    const float raidTickX = Layout::ENDING_HEAT_BAR.position.x
        + Layout::ENDING_HEAT_BAR.size.x * (static_cast<float>(Constants::HEAT_HOUSE_RAID_THRESHOLD) / static_cast<float>(Constants::MAX_HEAT));
    drawRule(window_, raidTickX, Layout::ENDING_HEAT_BAR.position.y - 2.0f, 2.0f, Layout::ENDING_HEAT_BAR.size.y + 4.0f, COLOR_INK);

    string heatVerdict;
    if (city_.corruptionHeat >= Constants::HEAT_HOUSE_RAID_THRESHOLD) {
        heatVerdict = "Federal raid triggered (threshold: " + to_string(Constants::HEAT_HOUSE_RAID_THRESHOLD) + "%).";
    } else if (city_.corruptionHeat >= Constants::HEAT_CRISIS_MUSIC_THRESHOLD) {
        heatVerdict = "Under active federal investigation.";
    } else if (city_.corruptionHeat >= Constants::HEAT_CORRUPT_ELECTION_MIN) {
        heatVerdict = "Heavy corruption rumors surrounding City Hall.";
    } else {
        heatVerdict = "Clean record (below " + to_string(Constants::HEAT_CORRUPT_ELECTION_MIN) + "% heat).";
    }
    drawWrappedText(window_, heatVerdict, italic, 14, COLOR_INK, 808.0f, 506.0f, 288.0f, 1.24f);

    drawRule(window_, 148.0f, 622.0f, 984.0f, 2.0f, COLOR_INK_RULE);
    btnEndingMenu_.draw(window_, bold, 14);
    btnEndingArchives_.draw(window_, bold, 14);
}

// Plots approval % (left axis, green) and city treasury $k (right axis, blue) over M0..M12.
void Game::renderEndingChart(sf::FloatRect chartRect) {
    const sf::Font& font = assets_.getSerifFont();
    const sf::Font& bold = assets_.getSerifBoldFont();
    const sf::Color colApproval(24, 118, 54);
    const sf::Color colTreasury(28, 72, 138);

    drawPanel(window_, chartRect, COLOR_PAPER_ALT, sf::Color(92, 74, 52), 1.5f);
    drawText(window_, "TERM PERFORMANCE CHART (M0 - M" + to_string(Constants::MAX_MONTHS) + ")",
             bold, 13, COLOR_INK, chartRect.position.x + 12.0f, chartRect.position.y + 6.0f);
    drawText(window_, "-- Approval %", bold, 12, colApproval, chartRect.position.x + 356.0f, chartRect.position.y + 7.0f);
    drawText(window_, "-- Treasury ($k)", bold, 12, colTreasury, chartRect.position.x + 468.0f, chartRect.position.y + 7.0f);

    const float plotL = chartRect.position.x + 48.0f;
    const float plotR = chartRect.position.x + chartRect.size.x - 52.0f;
    const float plotT = chartRect.position.y + 32.0f;
    const float plotB = chartRect.position.y + chartRect.size.y - 24.0f;
    const float plotW = plotR - plotL;
    const float plotH = plotB - plotT;

    // Auto-scale the right Y-axis to fit the player's min and max treasury balance
    int minRes = 0, maxRes = 200000;
    for (const HistoryPoint& pt : historyCache_) {
        minRes = min(minRes, pt.cityReserves);
        maxRes = max(maxRes, pt.cityReserves);
    }
    if (maxRes <= minRes) maxRes = minRes + 100000;

    // Horizontal grid lines + left/right axis labels
    for (int g = 0; g <= 2; ++g) {
        const float frac = static_cast<float>(g) * 0.5f;
        const float y = round(plotB - frac * plotH);
        drawRule(window_, plotL, y, plotW, (g == 0) ? 1.5f : 1.0f, (g == 0) ? COLOR_INK : sf::Color(188, 174, 148));
        drawRightText(window_, to_string(g * 50) + "%", font, 10, colApproval, plotL - 6.0f, round(y - 6.0f));
        const int resK = static_cast<int>(round((minRes + frac * static_cast<float>(maxRes - minRes)) / 1000.0f));
        drawText(window_, formatShortK(resK), font, 10, colTreasury, plotR + 6.0f, y - 6.0f);
    }
    drawRule(window_, plotL, plotT, 1.5f, plotH, COLOR_INK);
    drawRule(window_, plotR, plotT, 1.5f, plotH, COLOR_INK);

    const float maxM = static_cast<float>(max(1, Constants::MAX_MONTHS));
    for (int m = 0; m <= Constants::MAX_MONTHS; ++m) {
        const float x = round(plotL + (static_cast<float>(m) / maxM) * plotW);
        drawRule(window_, x, plotB, 1.0f, 4.0f, COLOR_INK);
        drawCenteredText(window_, "M" + to_string(m), font, 10, COLOR_INK_MUTED, x, plotB + 5.0f);
    }

    if (historyCache_.empty()) {
        drawCenteredText(window_, "Not enough monthly data recorded.", font, 13, COLOR_INK_MUTED,
                         plotL + plotW * 0.5f, round(plotT + plotH * 0.45f));
        return;
    }

    // Draw two offset LineStrips per series because SFML lines are 1px thick.
    sf::VertexArray app1(sf::PrimitiveType::LineStrip), app2(sf::PrimitiveType::LineStrip);
    sf::VertexArray res1(sf::PrimitiveType::LineStrip), res2(sf::PrimitiveType::LineStrip);
    vector<sf::Vector2f> appDots, resDots;

    for (const HistoryPoint& pt : historyCache_) {
        // Convert each stat into a 0.0..1.0 fraction, then map it to pixel coordinates inside the plot box.
        const float monthFrac    = clamp(static_cast<float>(pt.monthIndex) / maxM, 0.0f, 1.0f);
        const float approvalFrac = clamp(static_cast<float>(pt.popularity) / 100.0f, 0.0f, 1.0f);
        const float treasuryFrac = clamp(static_cast<float>(pt.cityReserves - minRes) / static_cast<float>(maxRes - minRes), 0.0f, 1.0f);

        const float x  = plotL + monthFrac * plotW;
        const float ay = plotB - approvalFrac * plotH;
        const float ry = plotB - treasuryFrac * plotH;

        app1.append({{x, ay}, colApproval});
        app2.append({{x, ay + 1.2f}, colApproval});
        res1.append({{x, ry}, colTreasury});
        res2.append({{x, ry + 1.2f}, colTreasury});
        appDots.emplace_back(x, ay);
        resDots.emplace_back(x, ry);
    }

    window_.draw(res1); window_.draw(res2);
    window_.draw(app1); window_.draw(app2);

    auto drawDots = [&](const vector<sf::Vector2f>& dots, sf::Color col) {
        for (const sf::Vector2f& p : dots) {
            sf::CircleShape dot(3.2f);
            dot.setFillColor(col);
            dot.setOutlineColor(COLOR_PAPER);
            dot.setOutlineThickness(1.0f);
            dot.setPosition({p.x - 3.2f, p.y - 3.2f});
            window_.draw(dot);
        }
    };
    drawDots(resDots, colTreasury);
    drawDots(appDots, colApproval);
}

// Draws the Past Terms Archive showing finished runs from SQLite with Delete and Clear All buttons.
void Game::renderArchivesView() {
    const sf::Font& font   = assets_.getSerifFont();
    const sf::Font& bold   = assets_.getSerifBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();

    drawBackdropDim(220);
    drawDoubleFrame(Layout::ARCHIVES_SHEET, COLOR_PAPER, COLOR_INK_RULE, sf::Color(118, 102, 78));

    drawCenteredText(window_, "PAST TERMS ARCHIVE", bold, 25, COLOR_INK, 640.0f, 52.0f);
    drawRule(window_, 132.0f, 92.0f, 1016.0f, 2.0f, COLOR_INK_RULE);
    drawRule(window_, 132.0f, 96.0f, 1016.0f, 1.0f, COLOR_INK_RULE);

    if (pastRunsCache_.empty()) {
        drawCenteredText(window_, "No finished terms saved yet.", italic, 19, COLOR_INK_MUTED, 640.0f, 320.0f);
        drawCenteredText(window_, "Finish a 12-month term (or an early ending) to see it here.", italic, 19, COLOR_INK_MUTED, 640.0f, 350.0f);
    } else {
        const int startIdx = archivesPage_ * RUNS_PER_PAGE;
        const int endIdx = min(static_cast<int>(pastRunsCache_.size()), startIdx + RUNS_PER_PAGE);

        float curY = Layout::ARCHIVES_ROW_START_Y;
        for (int i = startIdx; i < endIdx; ++i) {
            const RunRecord& r = pastRunsCache_[static_cast<size_t>(i)];
            drawPanel(window_, sf::FloatRect({Layout::ARCHIVES_ROW_X, curY}, {Layout::ARCHIVES_ROW_W, Layout::ARCHIVES_ROW_H}),
                      COLOR_PAPER_ALT, sf::Color(128, 110, 82), 1.0f);

            const string title = "Run #" + to_string(r.runId) + "  |  " + formatMayorTitle(r.mayorName) + "  --  " + r.endingTitle;
            drawText(window_, title, bold, 16, COLOR_RED, 148.0f, curY + 11.0f, 868.0f);

            const string stats = "Term: " + to_string(r.monthsSurvived) + "/" + to_string(Constants::MAX_MONTHS) + " Mo"
                               + "   |   Approval: " + to_string(r.finalPopularity) + "%"
                               + "   |   Treasury: " + formatCurrency(r.finalReserves)
                               + "   |   Personal: " + formatCurrency(r.finalPersonal)
                               + "   |   Heat: " + to_string(r.finalHeat) + "%"
                               + "   |   " + r.completedAt;
            drawText(window_, stats, font, 14, COLOR_INK, 148.0f, curY + 44.0f, 984.0f);
            curY += Layout::ARCHIVES_ROW_STEP_Y;
        }

        for (const auto& [runId, btn] : archiveDeleteButtons_) {
            btn.draw(window_, bold, 12);
        }
    }

    drawRule(window_, 132.0f, 622.0f, 1016.0f, 2.0f, COLOR_INK_RULE);
    btnArchivesPrev_.draw(window_, bold, 13);
    btnArchivesClear_.draw(window_, bold, 13);
    btnArchivesBack_.draw(window_, bold, 13);
    btnArchivesNext_.draw(window_, bold, 13);
}
