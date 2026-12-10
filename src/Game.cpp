// Window setup, 60 FPS game loop, per-frame UI state updates, and gameplay actions
// (starting/resuming a term, answering calls, ending a month, triggering endings).
// Input handling is in src/GameInput.cpp; drawing is in GameRender.cpp & GameRenderOverlays.cpp.
#include "Game.hpp"
#include "Layout.hpp"

#include <algorithm>

using namespace std;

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
