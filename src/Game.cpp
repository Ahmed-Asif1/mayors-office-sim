// Window setup, 60 FPS game loop, per-frame UI/animation updates, and gameplay actions
// (starting/resuming a term, answering calls, desk actions, ending a month, triggering endings).
// Input handling is in src/GameInput.cpp; drawing is in GameRender.cpp & GameRenderOverlays.cpp.
#include "Game.hpp"
#include "Layout.hpp"

#include <algorithm>
#include <cmath>

using namespace std;

// Sets up the window, database, textures, buttons, and menu music.
Game::Game()
    : db_(Constants::DB_PATH) {

    createWindow(false);

    if (!db_.initialize(Constants::SCHEMA_PATH, Constants::SEED_PATH)) {
        statusBanner_ = "Database setup failed (check console log).";
    }

    preloadAssets();
    applyWindowIcon();

    if (assets_.hasAnyFallback() && statusBanner_.empty()) {
        statusBanner_ = "Note: One or more fallback assets active (check stderr log).";
    }

    refreshSlotSummaries();
    unlockedEndingsCache_ = db_.getUnlockedEndings();
    initButtonsAndBounds();

    cursorArrow_ = sf::Cursor::createFromSystem(sf::Cursor::Type::Arrow);
    cursorHand_  = sf::Cursor::createFromSystem(sf::Cursor::Type::Hand);
    cursorText_  = sf::Cursor::createFromSystem(sf::Cursor::Type::Text);

    audio_.playMusic("menu_theme.ogg");
}

// Loads fonts and common sprites up front so the first frame never stutters.
void Game::preloadAssets() {
    assets_.getUiFont();
    assets_.getUiBoldFont();
    assets_.getSerifFont();
    assets_.getSerifBoldFont();
    assets_.getSerifItalicFont();

    static constexpr const char* PRELOAD_KEYS[] = {
        "office_bg", "office_bg_crisis", "phone_idle", "phone_ringing",
        "desk_tax_plate", "desk_folder_closed", "desk_folder_ready",
        "newspaper_idle", "newspaper_breaking", "mayor",
        "icon_approval", "icon_treasury", "icon_personal", "icon_heat", "icon_lock",
        "icon_rally", "icon_deal", "stamp_signed", "trophy_gold", "trophy_locked"
    };
    for (const char* key : PRELOAD_KEYS) {
        assets_.getTexture(key);
    }
}

// Creates every screen's clickable buttons, hotspots, and card grids using Layout.hpp rectangles.
void Game::initButtonsAndBounds() {
    for (size_t i = 0; i < 3; ++i) {
        slotCardBounds_[i] = sf::FloatRect(
            {Layout::SLOT_CARD_START_X + static_cast<float>(i) * Layout::SLOT_CARD_STEP_X, Layout::SLOT_CARD_Y},
            {Layout::SLOT_CARD_W, Layout::SLOT_CARD_H}
        );
    }

    for (size_t i = 0; i < 8; ++i) {
        const float col = static_cast<float>(i % 4);
        const float row = static_cast<float>(i / 4);
        trophyCardBounds_[i] = sf::FloatRect(
            {Layout::TROPHY_CARD_START_X + col * Layout::TROPHY_CARD_STEP_X,
             Layout::TROPHY_CARD_START_Y + row * Layout::TROPHY_CARD_STEP_Y},
            {Layout::TROPHY_CARD_W, Layout::TROPHY_CARD_H}
        );
    }

    btnNewTerm_         = UIWidgets::Button(Layout::BTN_PLAY_EMPTY, "Play");
    btnContinue_        = UIWidgets::Button(Layout::BTN_CONTINUE, "Resume", slotSummaries_[0].occupied);
    btnHowToPlay_       = UIWidgets::Button(Layout::BTN_HOW_TO_PLAY, "How to Play");
    btnTogglePreview_   = UIWidgets::Button(Layout::BTN_TOGGLE_PREVIEW, "Blind: Off");
    btnArchives_        = UIWidgets::Button(Layout::BTN_ARCHIVES, "Archives");
    btnExit_            = UIWidgets::Button(Layout::BTN_EXIT, "Quit");
    btnDialoguePreview_ = UIWidgets::Button(Layout::BTN_DIALOGUE_PREVIEW, "Blind Mode (H): Off", true, false, true);

    phoneHotspot_ = UIWidgets::Hotspot(
        sf::FloatRect({Constants::PHONE_HOTSPOT_X, Constants::PHONE_HOTSPOT_Y},
                      {Constants::PHONE_HOTSPOT_W, Constants::PHONE_HOTSPOT_H}),
        "phone_idle", "Phone (P)"
    );
    ordersHotspot_ = UIWidgets::Hotspot(
        sf::FloatRect({Constants::ORDERS_HOTSPOT_X, Constants::ORDERS_HOTSPOT_Y},
                      {Constants::ORDERS_HOTSPOT_W, Constants::ORDERS_HOTSPOT_H}),
        "desk_folder_ready", "Orders (O)"
    );
    newsHotspot_ = UIWidgets::Hotspot(
        sf::FloatRect({Constants::NEWS_HOTSPOT_X, Constants::NEWS_HOTSPOT_Y},
                      {Constants::NEWS_HOTSPOT_W, Constants::NEWS_HOTSPOT_H}),
        "newspaper_idle", "Newspaper (N)"
    );

    btnOrdersRally_ = UIWidgets::Button(Layout::BTN_ORDERS_RALLY, "Hold Public Rally", true, false, true);
    btnOrdersDeal_  = UIWidgets::Button(Layout::BTN_ORDERS_DEAL,  "Cut Backroom Deal", true, true,  true);
    btnOrdersBond_  = UIWidgets::Button(Layout::BTN_ORDERS_BOND,  "Issue Emergency Bond", false, true, true);
    btnOrdersFlee_  = UIWidgets::Button(Layout::BTN_ORDERS_FLEE,  "Board Midnight Charter", false, true, true);
    btnCloseOrders_ = UIWidgets::Button(Layout::BTN_CLOSE_ORDERS, "Close Folder (Esc)", true, false, true);

    btnAdvanceMonth_   = UIWidgets::Button(Layout::BTN_ADVANCE_MONTH, "Answer Calls First", false);
    btnFlee_           = UIWidgets::Button(Layout::BTN_FLEE, "Flee Country", false, true);
    btnBond_           = UIWidgets::Button(
        Layout::BTN_BOND,
        "Emergency Bond (+$" + to_string(Constants::BOND_CASH_INJECTION / 1000) + "k)",
        false, true
    );
    btnHubHelp_        = UIWidgets::Button(Layout::BTN_HUB_HELP, "?");
    btnHubMute_        = UIWidgets::Button(Layout::BTN_HUB_MUTE, "Mute");
    btnHubFullscreen_  = UIWidgets::Button(Layout::BTN_HUB_FULLSCREEN, "Full");
    btnHubMenu_        = UIWidgets::Button(Layout::BTN_HUB_MENU, "Menu");
    btnCloseStatement_ = UIWidgets::Button(Layout::BTN_CLOSE_STATEMENT, "Continue", true, false, true);
    btnCloseStatement_.isReadyAction = true;
    btnCloseTutorial_  = UIWidgets::Button(Layout::BTN_CLOSE_TUTORIAL, "Play", true, false, true);
    btnCloseTutorial_.isReadyAction = true;

    btnNewsPrev_       = UIWidgets::Button(Layout::BTN_NEWS_PREV, "< Newer", true, false, true);
    btnCloseNewspaper_ = UIWidgets::Button(Layout::BTN_NEWS_CLOSE, "Close Paper (Esc)", true, false, true);
    btnNewsNext_       = UIWidgets::Button(Layout::BTN_NEWS_NEXT, "Older >", true, false, true);

    btnEndingMenu_     = UIWidgets::Button(Layout::BTN_ENDING_MENU, "Main Menu", true, false, true);
    btnEndingArchives_ = UIWidgets::Button(Layout::BTN_ENDING_ARCHIVES, "Archives & Trophies", true, false, true);

    btnArchivesTabRuns_     = UIWidgets::Button(Layout::BTN_ARCHIVES_TAB_RUNS, "Past Terms", true, false, true);
    btnArchivesTabTrophies_ = UIWidgets::Button(Layout::BTN_ARCHIVES_TAB_TROPHIES, "Trophies (0/8)", true, false, true);
    btnCloseTrophyModal_    = UIWidgets::Button(Layout::BTN_CLOSE_TROPHY_MODAL, "Close (Esc)", true, false, true);
    btnCloseTrophyModal_.isReadyAction = true;

    btnArchivesPrev_   = UIWidgets::Button(Layout::BTN_ARCHIVES_PREV, "< Newer", true, false, true);
    btnArchivesClear_  = UIWidgets::Button(Layout::BTN_ARCHIVES_CLEAR, "Clear All History", true, true, true);
    btnArchivesBack_   = UIWidgets::Button(Layout::BTN_ARCHIVES_BACK, "Back to Menu", true, false, true);
    btnArchivesNext_   = UIWidgets::Button(Layout::BTN_ARCHIVES_NEXT, "Older >", true, false, true);
}

// Loads the 3 save previews shown on the Main Menu.
void Game::refreshSlotSummaries() {
    for (int i = 0; i < 3; ++i) {
        slotSummaries_[static_cast<size_t>(i)] = db_.getSaveSlotSummary(i + 1);
    }
}

// Checks whether the next waiting call in this month's queue is a timed Urgent call.
void Game::refreshNextCallUrgency() {
    nextCallIsUrgent_ = false;
    if (!hasPendingCalls()) {
        return;
    }
    const int nextEventId = city_.monthQueue[static_cast<size_t>(city_.eventsCompletedInMonth)];
    if (optional<EventData> ev = db_.getEventById(nextEventId)) {
        nextCallIsUrgent_ = ev->isUrgent;
    }
}

// Snaps HUD rolling display numbers straight to real values (used on New Game / Resume).
void Game::syncDisplayStatsImmediate() {
    displayApproval_ = static_cast<float>(city_.popularity);
    displayTreasury_ = static_cast<float>(city_.cityReserves);
    displayPersonal_ = static_cast<float>(city_.personalBalance);
    displayTaxNotch_ = static_cast<float>(city_.taxRateIndex);
    popups_.clear();
}

// Spawns rising color-coded stat delta badges underneath the matching HUD boxes.
void Game::spawnStatPopups(int deltaPop, int deltaReserves, int deltaPersonal) {
    auto addPopup = [&](const string& text, const char* iconKey, sf::FloatRect hudBox, sf::Color color) {
        FloatingPopup p;
        p.text    = text;
        p.iconKey = iconKey;
        p.x       = hudBox.position.x + hudBox.size.x * 0.5f;
        p.y       = 82.0f;
        p.color   = color;
        popups_.push_back(move(p));
    };

    if (deltaPop != 0) {
        const string label = (deltaPop > 0 ? "+" : "") + to_string(deltaPop) + "%";
        addPopup(label, "icon_approval", Layout::HUD_APPROVAL_BOX,
                 deltaPop > 0 ? UIWidgets::COLOR_HUD_GREEN : UIWidgets::COLOR_HUD_RED);
    }
    if (deltaReserves != 0) {
        addPopup(UIWidgets::formatShortCurrencyDelta(deltaReserves), "icon_treasury", Layout::HUD_TREASURY_BOX,
                 deltaReserves > 0 ? UIWidgets::COLOR_HUD_GREEN : UIWidgets::COLOR_HUD_RED);
    }
    if (deltaPersonal != 0) {
        addPopup(UIWidgets::formatShortCurrencyDelta(deltaPersonal), "icon_personal", Layout::HUD_PERSONAL_BOX,
                 deltaPersonal > 0 ? UIWidgets::COLOR_HUD_AMBER : UIWidgets::COLOR_HUD_RED);
    }
}

void Game::showDeskToast(const string& tag, const string& headline, bool urgent, float duration) {
    if (headline.empty()) {
        return;
    }
    toastTag_      = tag;
    toastText_     = headline;
    toastUrgent_   = urgent;
    toastDuration_ = max(duration, 0.5f);
    toastTimer_    = toastDuration_;
}

void Game::triggerScreenShake(float magnitude, float duration) {
    shakeMagnitude_ = max(shakeMagnitude_, magnitude);
    shakeDuration_  = max(duration, 0.05f);
    shakeTimer_     = shakeDuration_;
}

// Opens (or recreates) the SFML window in windowed or borderless fullscreen mode and applies the 16:9 view.
void Game::createWindow(bool fullscreen) {
    isFullscreen_ = fullscreen;
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 4;

    if (fullscreen) {
        const sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
        // Borderless fullscreen at native desktop size avoids Windows exclusive-fullscreen DPI blur & flicker.
        window_.create(desktop, Constants::WINDOW_TITLE, sf::Style::None, sf::State::Windowed, settings);
        window_.setPosition({0, 0});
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
    currentCursorType_ = sf::Cursor::Type::Arrow;
    const sf::Vector2u actualSize = window_.getSize();
    applyLetterboxView(actualSize.x, actualSize.y);
    // Paint dark walnut immediately so Windows never flashes a white frame before assets load.
    window_.clear(sf::Color(14, 12, 10));
    window_.display();
}

// Uses the City Hall seal as the taskbar/titlebar icon when the PNG is available.
void Game::applyWindowIcon() {
    if (assets_.hasTextureFile("city_hall_seal")) {
        const sf::Image sealImg = assets_.getTexture("city_hall_seal").copyToImage();
        const sf::Vector2u sealSize = sealImg.getSize();
        if (sealSize.x > 0 && sealSize.y > 0) {
            window_.setIcon(sealSize, sealImg.getPixelsPtr());
        }
    }
}

// Switches between windowed and fullscreen mode and updates the mouse position.
void Game::toggleFullscreen() {
    createWindow(!isFullscreen_);
    applyWindowIcon();
    mouseWorldPos_ = window_.mapPixelToCoords(sf::Mouse::getPosition(window_), baseView_);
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
            sizeX = targetRatio / windowRatio;
            posX  = (1.0f - sizeX) * 0.5f;
        } else if (windowRatio < targetRatio) {
            sizeY = windowRatio / targetRatio;
            posY  = (1.0f - sizeY) * 0.5f;
        }
        view.setViewport(sf::FloatRect({posX, posY}, {sizeX, sizeY}));
    }

    baseView_ = view;
    window_.setView(baseView_);
}

// Main 60 FPS loop: read input -> update state/animations -> draw frame.
void Game::run() {
    sf::Clock frameClock;
    while (window_.isOpen()) {
        const float dt = min(frameClock.restart().asSeconds(), 0.1f);
        handleEvents();
        update(dt);
        render();
    }
}

bool Game::isTypewriterFinished() const {
    return typewriterChars_ >= static_cast<float>(wrappedDialogueText_.getSize());
}

// Runs once every frame to advance animations, rolling HUD numbers, popups, timers, and hover states.
void Game::update(float dt) {
    elapsedSeconds_ = animClock_.getElapsedTime().asSeconds();
    audio_.update(dt);

    // Gently glide the displayed HUD numbers toward the real stats each frame (~0.35s settle).
    const float blend = min(1.0f, dt * 9.5f);
    auto smoothTowards = [blend](float& shown, int realValue, float snapEpsilon) {
        const float target = static_cast<float>(realValue);
        shown += (target - shown) * blend;
        if (fabs(shown - target) < snapEpsilon) {
            shown = target;
        }
    };
    smoothTowards(displayApproval_, city_.popularity,      0.05f);
    smoothTowards(displayTreasury_, city_.cityReserves,    1.0f);
    smoothTowards(displayPersonal_, city_.personalBalance, 1.0f);
    smoothTowards(displayTaxNotch_, city_.taxRateIndex,    0.01f);

    // Advance floating HUD delta popups
    for (FloatingPopup& p : popups_) {
        p.age += dt;
    }
    popups_.erase(
        remove_if(popups_.begin(), popups_.end(),
                  [](const FloatingPopup& p) { return p.age >= Constants::POPUP_LIFETIME_SECONDS; }),
        popups_.end()
    );

    // Decay desk headline toast only while the desk is visible (never expires behind a modal)
    if (toastTimer_ > 0.0f && screen_ == ScreenState::OFFICE_HUB &&
        !showTutorial_ && !statementModal_ && !showOrdersModal_) {
        toastTimer_ = max(0.0f, toastTimer_ - dt);
    }

    // Decay screen shake
    if (shakeTimer_ > 0.0f) {
        shakeTimer_ = max(0.0f, shakeTimer_ - dt);
        if (shakeTimer_ <= 0.0f) {
            shakeMagnitude_ = 0.0f;
        }
    }

    switch (screen_) {
        case ScreenState::MAIN_MENU:
            updateMainMenu();
            break;
        case ScreenState::OFFICE_HUB:
            updateOfficeHub();
            break;
        case ScreenState::EVENT_DIALOGUE:
            updateDialogue(dt);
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

    updateMouseCursor();
}

// Updates main menu button labels and layout based on whether the selected save is occupied.
void Game::updateMainMenu() {
    if (audio_.currentMusic() != "menu_theme.ogg") {
        audio_.playMusic("menu_theme.ogg");
    }

    const SaveSlotSummary& sel = slotSummaries_[static_cast<size_t>(selectedSlotId_ - 1)];
    if (sel.occupied) {
        btnContinue_.bounds = Layout::BTN_CONTINUE;
        btnContinue_.enabled = true;
        btnContinue_.isReadyAction = true;
        btnContinue_.label = "Resume";

        btnNewTerm_.bounds = Layout::BTN_NEW_TERM;
        btnNewTerm_.enabled = true;
        btnNewTerm_.isReadyAction = false;
        btnNewTerm_.isDanger = confirmOverwriteMenu_;
        btnNewTerm_.label = confirmOverwriteMenu_ ? "Confirm New?" : "New Game";
    } else {
        confirmOverwriteMenu_ = false;
        btnContinue_.enabled = false;
        btnContinue_.isReadyAction = false;

        btnNewTerm_.bounds = Layout::BTN_PLAY_EMPTY;
        btnNewTerm_.enabled = true;
        btnNewTerm_.isReadyAction = true;
        btnNewTerm_.isDanger = false;
        btnNewTerm_.label = "Play";
    }

    btnTogglePreview_.label = hideChoiceEffects_ ? "Blind: On" : "Blind: Off";

    if (showTutorial_) {
        btnNewTerm_.hovered = btnContinue_.hovered = btnHowToPlay_.hovered = false;
        btnTogglePreview_.hovered = btnArchives_.hovered = btnExit_.hovered = false;
        btnCloseTutorial_.label = "Got It";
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

// Updates desk props, badges, Executive Orders dossier buttons, and bottom bar buttons.
void Game::updateOfficeHub() {
    btnHubMute_.label       = audio_.isMuted() ? "Muted" : "Mute";
    btnHubMute_.isDanger    = audio_.isMuted();
    btnHubFullscreen_.label = isFullscreen_ ? "Window" : "Full";

    if (showTutorial_ || statementModal_ || showOrdersModal_) {
        updateOfficeModals();
        return;
    }
    updateOfficeDeskProps();
}

// Clears desk hover states and updates active modal controls (Tutorial, Monthly Ledger, or Orders).
void Game::updateOfficeModals() {
    phoneHotspot_.hovered     = false;
    ordersHotspot_.hovered    = false;
    newsHotspot_.hovered      = false;
    btnAdvanceMonth_.hovered  = false;
    btnFlee_.hovered          = false;
    btnBond_.hovered          = false;
    btnHubHelp_.hovered       = false;
    btnHubMute_.hovered       = false;
    btnHubFullscreen_.hovered = false;
    btnHubMenu_.hovered       = false;

    if (showTutorial_) {
        btnCloseTutorial_.label = (city_.currentMonth == 1 && city_.eventsCompletedInMonth == 0) ? "Start Term" : "Got It";
        btnCloseTutorial_.updateHover(mouseWorldPos_);
    } else if (statementModal_) {
        btnCloseStatement_.updateHover(mouseWorldPos_);
    } else {
        const bool rallyReady     = city_.canPerformPublicRally();
        btnOrdersRally_.enabled       = rallyReady;
        btnOrdersRally_.isReadyAction = rallyReady;
        btnOrdersDeal_.enabled        = city_.canPerformBackroomDeal();
        btnOrdersBond_.enabled        = city_.canIssueEmergencyBond();
        btnOrdersFlee_.enabled        = city_.canFlee();

        if (!city_.canUseDeskAction()) {
            const string cdLabel = "Cooldown (" + to_string(city_.deskActionCooldown) + " mo)";
            btnOrdersRally_.label = cdLabel;
            btnOrdersDeal_.label  = cdLabel;
        } else {
            btnOrdersRally_.label = rallyReady
                ? "Hold Public Rally"
                : ("Needs > " + UIWidgets::formatShortK(Constants::RALLY_COST / 1000) + " Treasury");
            btnOrdersDeal_.label  = "Cut Backroom Deal";
        }

        btnOrdersRally_.updateHover(mouseWorldPos_);
        btnOrdersDeal_.updateHover(mouseWorldPos_);
        btnOrdersBond_.updateHover(mouseWorldPos_);
        btnOrdersFlee_.updateHover(mouseWorldPos_);
        btnCloseOrders_.updateHover(mouseWorldPos_);
    }
}

// Updates desk prop badges, hover highlights, and bottom action bar state.
void Game::updateOfficeDeskProps() {
    const int totalCalls = targetEventsForCurrentQueue();
    const int remainingCalls = max(0, totalCalls - city_.eventsCompletedInMonth);
    const bool hasCallsLeft = (remainingCalls > 0);

    phoneHotspot_.spriteKey   = hasCallsLeft ? "phone_ringing" : "phone_idle";
    phoneHotspot_.glowing     = hasCallsLeft;
    phoneHotspot_.showBadge   = hasCallsLeft;
    phoneHotspot_.urgentBadge = hasCallsLeft && nextCallIsUrgent_;
    if (hasCallsLeft) {
        phoneHotspot_.badgeText = nextCallIsUrgent_
            ? ("URGENT (" + to_string(remainingCalls) + ")")
            : (to_string(remainingCalls) + (remainingCalls == 1 ? " Call" : " Calls"));
    } else {
        phoneHotspot_.badgeText.clear();
    }
    phoneHotspot_.caption = hasCallsLeft ? "Answer Phone (P)" : "Phone Quiet";
    phoneHotspot_.hovered = hasCallsLeft && phoneHotspot_.contains(mouseWorldPos_);

    const bool hasEmergencyOrder = city_.canIssueEmergencyBond() || city_.canFlee();
    const bool ordersReady       = city_.canUseDeskAction() || hasEmergencyOrder;
    ordersHotspot_.spriteKey     = ordersReady ? "desk_folder_ready" : "desk_folder_closed";
    ordersHotspot_.glowing       = ordersReady;
    ordersHotspot_.showBadge     = hasEmergencyOrder || city_.canUseDeskAction();
    ordersHotspot_.urgentBadge   = hasEmergencyOrder;
    if (city_.canFlee()) {
        ordersHotspot_.badgeText = "Escape Ready";
    } else if (city_.canIssueEmergencyBond()) {
        ordersHotspot_.badgeText = "Bond Ready";
    } else if (city_.canUseDeskAction()) {
        ordersHotspot_.badgeText = "Ready";
    } else {
        ordersHotspot_.badgeText.clear();
    }
    ordersHotspot_.caption = city_.canUseDeskAction()
        ? "Orders (O)"
        : ("Orders (" + to_string(city_.deskActionCooldown) + " mo)");
    ordersHotspot_.hovered = ordersHotspot_.contains(mouseWorldPos_);

    newsHotspot_.spriteKey   = breakingNewsBadge_ ? "newspaper_breaking" : "newspaper_idle";
    newsHotspot_.glowing     = newsBadge_;
    newsHotspot_.showBadge   = newsBadge_;
    newsHotspot_.urgentBadge = breakingNewsBadge_;
    newsHotspot_.badgeText   = breakingNewsBadge_ ? "Breaking!" : (newsBadge_ ? "New Issue" : "");
    newsHotspot_.caption     = "Newspaper (N)";
    newsHotspot_.hovered     = newsHotspot_.contains(mouseWorldPos_);

    btnAdvanceMonth_.enabled       = true;
    btnAdvanceMonth_.isReadyAction = !hasCallsLeft;
    if (hasCallsLeft) {
        btnAdvanceMonth_.label = "Answer Phone: Call "
                               + to_string(city_.eventsCompletedInMonth + 1) + " of "
                               + to_string(totalCalls) + " (P)";
    } else {
        btnAdvanceMonth_.label = (city_.currentMonth >= Constants::MAX_MONTHS)
            ? "Go to Election Night"
            : ("End " + string(UIWidgets::monthName(city_.currentMonth)));
    }
    btnAdvanceMonth_.updateHover(mouseWorldPos_);

    // Bond & Flee also appear directly beside End Month whenever unlocked for 1-click access
    btnBond_.enabled = city_.canIssueEmergencyBond();
    btnBond_.updateHover(mouseWorldPos_);

    btnFlee_.enabled = city_.canFlee();
    btnFlee_.label   = "Flee Country (" + UIWidgets::formatShortK(city_.personalBalance / 1000) + ")";
    btnFlee_.updateHover(mouseWorldPos_);

    btnHubHelp_.updateHover(mouseWorldPos_);
    btnHubMute_.updateHover(mouseWorldPos_);
    btnHubFullscreen_.updateHover(mouseWorldPos_);
    btnHubMenu_.updateHover(mouseWorldPos_);
}

// Advances dialogue portrait slide-in, typewriter reveal, Urgent countdown bar, and SIGNED stamp animation.
void Game::updateDialogue(float dt) {
    if (!currentEvent_) {
        screen_ = ScreenState::OFFICE_HUB;
        return;
    }

    dialogueOpenTimer_ += dt;

    if (!isTypewriterFinished()) {
        if (typewriterPauseTimer_ > 0.0f) {
            typewriterPauseTimer_ = max(0.0f, typewriterPauseTimer_ - dt);
        } else {
            const size_t prevVisible = static_cast<size_t>(typewriterChars_);
            const size_t totalSize   = wrappedDialogueText_.getSize();
            typewriterChars_ = min(
                static_cast<float>(totalSize),
                typewriterChars_ + dt * Constants::TYPEWRITER_CHARS_PER_SEC
            );
            const size_t visibleNow = static_cast<size_t>(typewriterChars_);

            bool playedTickThisFrame = false;
            for (size_t i = prevVisible; i < visibleNow && i < totalSize; ++i) {
                const char32_t ch = wrappedDialogueText_[i];
                if (ch != U' ' && ch != U'\n' && ch != U'\r') {
                    ++typewriterNonSpaceCount_;
                    if (!playedTickThisFrame && (typewriterNonSpaceCount_ % 5 == 0)) {
                        audio_.playSfx("typewriter_tick");
                        playedTickThisFrame = true;
                    }
                }
                if (i + 1 < totalSize) {
                    if (ch == U',' || ch == U';' || ch == U':') {
                        typewriterChars_ = static_cast<float>(i + 1);
                        typewriterPauseTimer_ = 0.06f;
                        break;
                    }
                    const bool isEllipsisMid = (ch == U'.' && wrappedDialogueText_[i + 1] == U'.');
                    if (!isEllipsisMid && (ch == U'.' || ch == U'?' || ch == U'!')) {
                        typewriterChars_ = static_cast<float>(i + 1);
                        typewriterPauseTimer_ = 0.12f;
                        break;
                    }
                }
            }
        }
    }

    if (stampedChoiceIdx_) {
        stampTimer_ += dt;
        for (UIWidgets::ChoiceCard& card : choiceCards_) {
            card.hovered = false;
        }
        btnDialoguePreview_.hovered = false;
        if (stampTimer_ >= Constants::STAMP_ANIM_DURATION) {
            commitStampedChoice();
        }
        return;
    }

    // Hold urgent timer while caller is still typing (up to a 1.8s reading grace cap)
    if (currentEvent_->isUrgent && (isTypewriterFinished() || dialogueOpenTimer_ >= 1.8f)) {
        urgentTimer_ -= dt;
        // Tick a soft pocket-watch click once per second during the final 5 seconds.
        const int secLeft = static_cast<int>(ceil(urgentTimer_));
        if (secLeft <= 5 && secLeft > 0 && secLeft != lastUrgentTickSec_) {
            lastUrgentTickSec_ = secLeft;
            audio_.playSfx("clock_tick");
        }
        if (urgentTimer_ <= 0.0f) {
            urgentTimer_ = 0.0f;
            onUrgentCallTimedOut();
            return;
        }
    }

    const bool useKeyFocus = focusedChoiceIdx_ && *focusedChoiceIdx_ < choiceCards_.size()
                          && choiceCards_[*focusedChoiceIdx_].enabled;
    for (size_t i = 0; i < choiceCards_.size(); ++i) {
        UIWidgets::ChoiceCard& card = choiceCards_[i];
        card.hovered = card.enabled && (useKeyFocus ? (*focusedChoiceIdx_ == i) : card.contains(mouseWorldPos_));
    }
    btnDialoguePreview_.label = hideChoiceEffects_ ? "Blind Mode (H): On" : "Blind Mode (H): Off";
    btnDialoguePreview_.updateHover(mouseWorldPos_);
}

// Updates tab buttons, Trophy modal, and pagination on the Archives screen.
void Game::updateArchives() {
    btnArchivesTabRuns_.label     = "Past Terms (" + to_string(pastRunsCache_.size()) + ")";
    btnArchivesTabTrophies_.label = "Trophies (" + to_string(unlockedEndingsCache_.size()) + "/8)";
    btnArchivesTabRuns_.isReadyAction     = false;
    btnArchivesTabTrophies_.isReadyAction = false;
    btnArchivesTabRuns_.isActive          = !showTrophyTab_;
    btnArchivesTabTrophies_.isActive      = showTrophyTab_;
    btnArchivesClear_.label               = confirmClearArchives_ ? "Confirm Clear?" : "Clear All History";

    if (inspectedTrophy_) {
        btnArchivesTabRuns_.hovered = btnArchivesTabTrophies_.hovered = false;
        btnArchivesPrev_.hovered = btnArchivesNext_.hovered = false;
        btnArchivesClear_.hovered = btnArchivesBack_.hovered = false;
        btnCloseTrophyModal_.updateHover(mouseWorldPos_);
        return;
    }

    btnArchivesTabRuns_.updateHover(mouseWorldPos_);
    btnArchivesTabTrophies_.updateHover(mouseWorldPos_);
    btnArchivesBack_.bounds = showTrophyTab_
        ? sf::FloatRect({525.0f, Layout::BTN_ARCHIVES_BACK.position.y}, Layout::BTN_ARCHIVES_BACK.size)
        : Layout::BTN_ARCHIVES_BACK;
    btnArchivesBack_.updateHover(mouseWorldPos_);

    if (showTrophyTab_) {
        btnArchivesPrev_.hovered = btnArchivesNext_.hovered = btnArchivesClear_.hovered = false;
        return;
    }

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

    for (auto& [runId, btn] : archiveDeleteButtons_) {
        btn.updateHover(mouseWorldPos_);
    }
}

bool Game::isOfficeCursorHand() const {
    if (statementModal_) {
        return btnCloseStatement_.hovered;
    }
    if (showOrdersModal_) {
        return btnOrdersRally_.hovered || btnOrdersDeal_.hovered || btnOrdersBond_.hovered ||
               btnOrdersFlee_.hovered || btnCloseOrders_.hovered;
    }
    return phoneHotspot_.hovered || ordersHotspot_.hovered || newsHotspot_.hovered ||
           btnAdvanceMonth_.hovered || btnBond_.hovered || btnFlee_.hovered ||
           btnHubHelp_.hovered || btnHubMute_.hovered || btnHubFullscreen_.hovered ||
           btnHubMenu_.hovered || hitTestTaxNotch(mouseWorldPos_) >= 0 ||
           (toastTimer_ > 0.0f && Layout::DESK_TOAST.contains(mouseWorldPos_)) ||
           (city_.canFlee() && Layout::HUD_PERSONAL_BOX.contains(mouseWorldPos_));
}

bool Game::isArchivesCursorHand() const {
    if (inspectedTrophy_) {
        return btnCloseTrophyModal_.hovered;
    }
    if (btnArchivesTabRuns_.hovered || btnArchivesTabTrophies_.hovered || btnArchivesBack_.hovered) {
        return true;
    }
    if (showTrophyTab_) {
        for (const sf::FloatRect& card : trophyCardBounds_) {
            if (card.contains(mouseWorldPos_)) {
                return true;
            }
        }
        return false;
    }
    if (btnArchivesPrev_.hovered || btnArchivesNext_.hovered || btnArchivesClear_.hovered) {
        return true;
    }
    for (const auto& entry : archiveDeleteButtons_) {
        if (entry.second.hovered) {
            return true;
        }
    }
    return false;
}

// Updates the native OS cursor (Hand over clickable items, Text over name input, Arrow otherwise).
void Game::updateMouseCursor() {
    sf::Cursor::Type desired = sf::Cursor::Type::Arrow;

    if (showTutorial_) {
        if (btnCloseTutorial_.hovered) desired = sf::Cursor::Type::Hand;
    } else if (screen_ == ScreenState::MAIN_MENU) {
        if (btnContinue_.hovered || btnNewTerm_.hovered || btnHowToPlay_.hovered ||
            btnTogglePreview_.hovered || btnArchives_.hovered || btnExit_.hovered) {
            desired = sf::Cursor::Type::Hand;
        } else if (any_of(slotCardBounds_.begin(), slotCardBounds_.end(),
                          [this](const sf::FloatRect& card) { return card.contains(mouseWorldPos_); })) {
            desired = sf::Cursor::Type::Hand;
        } else if (Layout::MENU_NAME_BOX.contains(mouseWorldPos_)) {
            desired = sf::Cursor::Type::Text;
        }
    } else if (screen_ == ScreenState::OFFICE_HUB) {
        if (isOfficeCursorHand()) desired = sf::Cursor::Type::Hand;
    } else if (screen_ == ScreenState::EVENT_DIALOGUE && !stampedChoiceIdx_) {
        if (btnDialoguePreview_.hovered ||
            any_of(choiceCards_.begin(), choiceCards_.end(),
                   [this](const UIWidgets::ChoiceCard& c) { return c.enabled && c.contains(mouseWorldPos_); })) {
            desired = sf::Cursor::Type::Hand;
        }
    } else if (screen_ == ScreenState::NEWSPAPER_VIEW) {
        if (btnNewsPrev_.hovered || btnNewsNext_.hovered || btnCloseNewspaper_.hovered) {
            desired = sf::Cursor::Type::Hand;
        }
    } else if (screen_ == ScreenState::ENDING_SCREEN) {
        if (btnEndingMenu_.hovered || btnEndingArchives_.hovered) {
            desired = sf::Cursor::Type::Hand;
        }
    } else if (screen_ == ScreenState::ARCHIVES_VIEW && isArchivesCursorHand()) {
        desired = sf::Cursor::Type::Hand;
    }

    if (desired == currentCursorType_) {
        return;
    }

    const optional<sf::Cursor>* targetCursor = &cursorArrow_;
    if (desired == sf::Cursor::Type::Hand)      targetCursor = &cursorHand_;
    else if (desired == sf::Cursor::Type::Text) targetCursor = &cursorText_;

    if (*targetCursor) {
        window_.setMouseCursor(**targetCursor);
        currentCursorType_ = desired;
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
            "Delete",
            true,
            true,
            true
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

// Loads all news stories for this save and opens the Newspaper overlay.
void Game::openNewspaper() {
    audio_.stopAllSfx();
    audio_.playSfx("page_flip");
    newsCache_ = db_.getAllNews(city_.slotId);
    newsBadge_ = false;
    breakingNewsBadge_ = false;
    newspaperPage_ = 0;
    screen_ = ScreenState::NEWSPAPER_VIEW;
}

// Loads all finished runs and unlocked endings from SQLite and opens the Archives screen.
void Game::openArchives(bool startOnTrophies) {
    audio_.stopAllSfx();
    audio_.playSfx("page_flip");
    confirmOverwriteMenu_ = false;
    confirmClearArchives_ = false;
    showTrophyTab_        = startOnTrophies;
    inspectedTrophy_.reset();
    pastRunsCache_        = db_.getPastRuns();
    unlockedEndingsCache_ = db_.getUnlockedEndings();
    archivesPage_ = 0;
    rebuildArchivesDeleteButtons();
    screen_ = ScreenState::ARCHIVES_VIEW;
}

// Refreshes save previews and switches back to the Main Menu.
void Game::returnToMainMenu() {
    audio_.stopAllSfx();
    showTutorial_ = false;
    showOrdersModal_ = false;
    confirmOverwriteMenu_ = false;
    confirmClearArchives_ = false;
    newTrophyUnlocked_ = false;
    inspectedTrophy_.reset();
    stampedChoiceIdx_.reset();
    popups_.clear();
    toastTimer_ = 0.0f;
    refreshSlotSummaries();
    unlockedEndingsCache_ = db_.getUnlockedEndings();
    audio_.playMusic("menu_theme.ogg");
    screen_ = ScreenState::MAIN_MENU;
}

// Switches background music as the year progresses, or plays crisis music when City Hall is in crisis.
void Game::updateMusicForState() {
    if (city_.isCrisisState()) {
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
        refreshNextCallUrgency();
        return;
    }

    const vector<EventData> monthEvents = db_.getEventsForMonth(city_.currentMonth, city_.flags);
    for (const EventData& ev : monthEvents) {
        if (static_cast<int>(city_.monthQueue.size()) >= Constants::EVENTS_PER_MONTH) {
            break;
        }
        city_.monthQueue.push_back(ev.eventId);
    }
    refreshNextCallUrgency();
}

// Starts a brand-new 12-month term in the selected save, clearing any old save there.
void Game::startNewTerm() {
    confirmOverwriteMenu_ = false;
    db_.deleteSaveSlot(selectedSlotId_);

    const string sanitized = UIWidgets::sanitizeMayorName(mayorNameInput_);
    mayorNameInput_ = sanitized.empty() ? "Adam" : sanitized;
    city_.resetNewTerm(mayorNameInput_, selectedSlotId_);
    buildMonthQueueIfNeeded();
    db_.saveGame(city_);
    db_.recordHistoryPoint(city_.slotId, 0, city_.popularity, city_.cityReserves, city_.personalBalance);

    syncDisplayStatsImmediate();
    newsCache_.clear();
    historyCache_.clear();
    statementModal_.reset();
    stampedChoiceIdx_.reset();
    showOrdersModal_ = false;
    toastTimer_ = 0.0f;
    newsBadge_ = false;
    breakingNewsBadge_ = false;
    currentEvent_.reset();
    ending_ = EndingType::NONE;
    newTrophyUnlocked_ = false;
    statusBanner_.clear();

    refreshSlotSummaries();
    updateMusicForState();
    showTutorial_ = true;
    screen_ = ScreenState::OFFICE_HUB;
}

// Loads a saved term from SQLite and resumes at the office desk.
void Game::continueTerm() {
    confirmOverwriteMenu_ = false;
    if (!db_.loadGame(city_, selectedSlotId_)) {
        statusBanner_ = "Could not load Save " + to_string(selectedSlotId_) + ".";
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
    } else {
        refreshNextCallUrgency();
    }

    // Backfill an initial point if resuming an older save created before run_history existed.
    if (db_.getRunHistory(city_.slotId).empty()) {
        db_.recordHistoryPoint(city_.slotId, max(0, city_.currentMonth - 1),
                               city_.popularity, city_.cityReserves, city_.personalBalance);
    }

    syncDisplayStatsImmediate();
    newsCache_ = db_.getAllNews(city_.slotId);
    statementModal_.reset();
    stampedChoiceIdx_.reset();
    showTutorial_ = false;
    showOrdersModal_ = false;
    toastTimer_ = 0.0f;
    newsBadge_ = !newsCache_.empty();
    breakingNewsBadge_ = false;
    currentEvent_.reset();
    ending_ = EndingType::NONE;
    newTrophyUnlocked_ = false;
    statusBanner_.clear();

    updateMusicForState();
    if (hasPendingCalls()) {
        audio_.playSfx("phone_ring");
    }
    screen_ = ScreenState::OFFICE_HUB;
}

// Opens the next queued phone call for this month, pre-wraps typewriter text, and builds choice cards.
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

    // Pre-wrap the full dialogue quote once so words never jump lines mid-typewriter reveal.
    wrappedDialogueText_ = UIWidgets::toSfString(UIWidgets::wrapText(
        "\"" + currentEvent_->dialogueText + "\"",
        assets_.getSerifFont(),
        23,
        Layout::DIALOGUE_MEMO_SHEET.size.x - 84.0f
    ));
    dialogueOpenTimer_       = 0.0f;
    typewriterChars_         = 0.0f;
    typewriterPauseTimer_    = 0.0f;
    typewriterNonSpaceCount_ = 0;
    urgentTimer_             = currentEvent_->isUrgent ? Constants::URGENT_CALL_SECONDS : 0.0f;
    // Start at 6 so the final 5-second countdown (5, 4, 3, 2, 1) ticks once per second without repeating earlier seconds.
    lastUrgentTickSec_       = 6;
    focusedChoiceIdx_.reset();
    stampedChoiceIdx_.reset();
    stampTimer_              = 0.0f;

    // Switch music during high-stakes Prosecutor or timed Urgent calls (faster fade-out on urgent calls).
    const float fadeOutSec = currentEvent_->isUrgent ? 0.20f : 0.55f;
    if (currentEvent_->portraitKey == "prosecutor") {
        audio_.playMusic("prosecutor_theme.ogg", fadeOutSec);
    } else if (currentEvent_->isUrgent) {
        audio_.playMusic("urgent_call.ogg", fadeOutSec);
    }
    if (currentEvent_->isUrgent) {
        // Immediate watch-tick cue so the 15s countdown registers while urgent music fades in.
        audio_.playSfx("clock_tick", 1.15f);
    }

    choiceCards_.clear();
    const size_t numChoices = min<size_t>(currentEvent_->choices.size(), 4);
    const bool fourChoices  = (numChoices >= 4);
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

// Starts the crisp red SIGNED rubber-stamp animation over the chosen card before committing it.
void Game::beginChoiceStamp(size_t choiceIdx) {
    if (!currentEvent_ || stampedChoiceIdx_ || choiceIdx >= currentEvent_->choices.size()) {
        return;
    }
    typewriterChars_      = static_cast<float>(wrappedDialogueText_.getSize());
    typewriterPauseTimer_ = 0.0f;
    focusedChoiceIdx_.reset();
    stampedChoiceIdx_     = choiceIdx;
    stampTimer_           = 0.0f;
    audio_.playSfx("stamp_thud");
    triggerScreenShake(3.0f, 0.14f);
}

void Game::commitStampedChoice() {
    if (!currentEvent_ || !stampedChoiceIdx_) {
        return;
    }
    const size_t idx = *stampedChoiceIdx_;
    stampedChoiceIdx_.reset();
    if (idx < currentEvent_->choices.size()) {
        onChoiceSelected(currentEvent_->choices[idx]);
    }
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

// Checks for bankruptcy, early recall, or federal raid; records the final chart point if triggered.
bool Game::checkAndTriggerImmediateEnding() {
    const EndingType immediate = city_.evaluateImmediateEnding();
    if (immediate == EndingType::NONE) {
        return false;
    }
    db_.recordHistoryPoint(city_.slotId, city_.currentMonth,
                           city_.popularity, city_.cityReserves, city_.personalBalance);
    triggerEnding(immediate, city_.currentMonth);
    return true;
}

// Applies the player's choice, logs the newspaper story, spawns HUD popups, saves, and checks endings.
void Game::onChoiceSelected(const ChoiceData& choice) {
    if (!currentEvent_) {
        return;
    }

    const int prevPop          = city_.popularity;
    const int prevRes          = city_.cityReserves;
    const int prevPers         = city_.personalBalance;
    const bool couldFleeBefore = city_.canFlee();
    const bool couldBondBefore = city_.canIssueEmergencyBond();
    // Copy headline before currentEvent_.reset() frees the ChoiceData backing memory.
    const string chosenHeadline = choice.newsHeadline;

    city_.applyChoice(choice);
    db_.logDecision(city_.slotId, city_.currentMonth, currentEvent_->eventId, choice);
    checkAndLogHeatRumors();
    db_.saveGame(city_);

    spawnStatPopups(city_.popularity - prevPop, city_.cityReserves - prevRes, city_.personalBalance - prevPers);
    if (choice.deltaHeat >= 14) {
        triggerScreenShake(5.0f, 0.24f);
    }

    newsCache_ = db_.getAllNews(city_.slotId);
    newsBadge_ = true;
    currentEvent_.reset();
    refreshNextCallUrgency();
    updateMusicForState();

    if (!checkAndTriggerImmediateEnding()) {
        if (!couldFleeBefore && city_.canFlee()) {
            showDeskToast("FLIGHT READY",
                          "$120k stashed! Click Flee Country below or Personal Cash above.",
                          true, Constants::DESK_TOAST_URGENT_SECONDS);
        } else if (!couldBondBefore && city_.canIssueEmergencyBond()) {
            showDeskToast("BOND UNLOCKED",
                          "Treasury low! Emergency Bond ready below or in Orders (O).",
                          true, Constants::DESK_TOAST_URGENT_SECONDS);
        } else if (!newsCache_.empty() && newsCache_.front().eventId < 0) {
            showDeskToast("BREAKING RUMOR", UIWidgets::stripRumorPrefix(newsCache_.front().headline),
                          true, Constants::DESK_TOAST_URGENT_SECONDS);
        } else if (!chosenHeadline.empty()) {
            showDeskToast("HOT OFF THE PRESS", chosenHeadline, false, Constants::DESK_TOAST_SECONDS);
        }
        if (hasPendingCalls()) {
            audio_.playSfx("phone_ring", nextCallIsUrgent_ ? 1.0f : 0.70f);
        }
        screen_ = ScreenState::OFFICE_HUB;
    }
}

// Fires when a 15-second Urgent crisis call runs out of time: Mayor freezes, loses 5% approval & gains +3 heat.
void Game::onUrgentCallTimedOut() {
    if (!currentEvent_) {
        return;
    }

    const int eventId = currentEvent_->eventId;
    const int prevPop = city_.popularity;
    city_.applyCallTimeout();

    ChoiceData timeoutLog;
    timeoutLog.deltaPopularity = Constants::URGENT_TIMEOUT_POPULARITY_PENALTY;
    timeoutLog.deltaHeat       = Constants::URGENT_TIMEOUT_HEAT_PENALTY;
    timeoutLog.newsHeadline    = "MAYOR FREEZES ON LIVE CRISIS LINE";
    timeoutLog.newsBody        = "The emergency line went dead after the Mayor failed to give an order. Department chiefs were left scrambling on their own.";

    db_.logDecision(city_.slotId, city_.currentMonth, eventId, timeoutLog);
    checkAndLogHeatRumors();
    db_.saveGame(city_);

    audio_.playSfx("gavel");
    triggerScreenShake(6.5f, 0.30f);
    spawnStatPopups(city_.popularity - prevPop, 0, 0);

    newsCache_ = db_.getAllNews(city_.slotId);
    newsBadge_ = true;
    currentEvent_.reset();
    refreshNextCallUrgency();
    updateMusicForState();

    if (!checkAndTriggerImmediateEnding()) {
        showDeskToast("CRISIS LINE DROPPED", timeoutLog.newsHeadline, true, Constants::DESK_TOAST_URGENT_SECONDS);
        if (hasPendingCalls()) {
            audio_.playSfx("phone_ring", nextCallIsUrgent_ ? 1.0f : 0.70f);
        }
        screen_ = ScreenState::OFFICE_HUB;
    }
}

// Rare Desk Action 1: Spend $15,000 Treasury for +6% Approval (3-month cooldown).
void Game::onPublicRallyClicked() {
    const int prevPop = city_.popularity;
    const int prevRes = city_.cityReserves;
    const bool couldBondBefore = city_.canIssueEmergencyBond();
    if (!city_.performPublicRally()) {
        return;
    }
    showOrdersModal_ = false;

    ChoiceData rallyLog;
    rallyLog.deltaPopularity = Constants::RALLY_POPULARITY_GAIN;
    rallyLog.deltaReserves   = -Constants::RALLY_COST;
    rallyLog.newsHeadline    = "MAYOR RALLIES VOTERS ON CITY HALL STEPS";
    rallyLog.newsBody        = "Hundreds stood on the marble steps in the afternoon sun as the Mayor promised cleaner streets and fair taxes.";

    db_.saveGame(city_);
    db_.logDecision(city_.slotId, city_.currentMonth, Constants::DESK_ACTION_LOG_EVENT_ID, rallyLog);
    newsCache_ = db_.getAllNews(city_.slotId);
    newsBadge_ = true;

    audio_.playSfx("cheering");
    spawnStatPopups(city_.popularity - prevPop, city_.cityReserves - prevRes, 0);
    updateMusicForState();
    if (!couldBondBefore && city_.canIssueEmergencyBond()) {
        showDeskToast("BOND UNLOCKED", "Treasury low! Emergency Bond ready below or in Orders (O).",
                      true, Constants::DESK_TOAST_URGENT_SECONDS);
    } else {
        showDeskToast("HOT OFF THE PRESS", rallyLog.newsHeadline, false, Constants::DESK_TOAST_SECONDS);
    }
}

// Rare Desk Action 2: Gain +$12,000 Personal Cash at +10 Hidden Heat & -3% Approval (3-month cooldown).
void Game::onBackroomDealClicked() {
    const int prevPop          = city_.popularity;
    const int prevPers         = city_.personalBalance;
    const bool couldFleeBefore = city_.canFlee();
    if (!city_.performBackroomDeal()) {
        return;
    }
    showOrdersModal_ = false;

    checkAndLogHeatRumors();
    db_.saveGame(city_);
    newsCache_ = db_.getAllNews(city_.slotId);
    if (breakingNewsBadge_) {
        newsBadge_ = true;
    }

    audio_.playSfx("stamp_thud");
    triggerScreenShake(4.0f, 0.20f);
    spawnStatPopups(city_.popularity - prevPop, 0, city_.personalBalance - prevPers);
    updateMusicForState();
    if (!checkAndTriggerImmediateEnding()) {
        if (!couldFleeBefore && city_.canFlee()) {
            showDeskToast("FLIGHT READY",
                          "$120k stashed! Click Flee Country below or Personal Cash above.",
                          true, Constants::DESK_TOAST_URGENT_SECONDS);
        } else if (!newsCache_.empty() && newsCache_.front().eventId < 0) {
            showDeskToast("BREAKING RUMOR", UIWidgets::stripRumorPrefix(newsCache_.front().headline),
                          true, Constants::DESK_TOAST_URGENT_SECONDS);
        } else {
            showDeskToast("BACKROOM DEAL", "+$12,000 moved quietly into your personal account.",
                          false, Constants::DESK_TOAST_SECONDS);
        }
    }
}

// Runs end-of-month taxes and upkeep, checks for bankruptcy/election, and shows the summary popup.
void Game::onAdvanceMonthClicked() {
    const int completedMonth   = city_.currentMonth;
    const int prevPop          = city_.popularity;
    const int prevRes          = city_.cityReserves;
    const bool couldBondBefore = city_.canIssueEmergencyBond();
    const MonthlyStatement statement = city_.advanceMonth();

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

    spawnStatPopups(city_.popularity - prevPop, city_.cityReserves - prevRes, 0);
    updateMusicForState();
    toastTimer_ = 0.0f;
    if (!couldBondBefore && city_.canIssueEmergencyBond()) {
        showDeskToast("BOND UNLOCKED", "Treasury dropped below $20k. Emergency Bond ready below or in Orders (O).",
                      true, Constants::DESK_TOAST_URGENT_SECONDS);
    }
    statementModal_ = statement;
    audio_.playSfx("page_flip");
}

// Issues the one-time emergency bond, prints a news article about it, and checks for recall.
void Game::onEmergencyBondClicked() {
    const int prevPop = city_.popularity;
    const int prevRes = city_.cityReserves;
    if (!city_.issueEmergencyBond()) {
        return;
    }
    showOrdersModal_ = false;
    audio_.playSfx("stamp_thud");

    ChoiceData bondLog;
    bondLog.deltaPopularity = Constants::BOND_POPULARITY_PENALTY;
    bondLog.deltaReserves   = Constants::BOND_CASH_INJECTION;
    bondLog.deltaPersonal   = 0;
    bondLog.newsHeadline    = "CITY HALL SIGNS EMERGENCY BANK LOAN";
    bondLog.newsBody        = "With city accounts running dry, the Mayor floated a costly bailout bond "
                              "to make payroll, adding steep monthly payments.";

    db_.saveGame(city_);
    db_.logDecision(city_.slotId, city_.currentMonth, Constants::BOND_LOG_EVENT_ID, bondLog);
    newsCache_ = db_.getAllNews(city_.slotId);
    newsBadge_ = true;

    spawnStatPopups(city_.popularity - prevPop, city_.cityReserves - prevRes, 0);
    triggerScreenShake(4.0f, 0.22f);
    updateMusicForState();
    if (!checkAndTriggerImmediateEnding()) {
        showDeskToast("HOT OFF THE PRESS", bondLog.newsHeadline, true, Constants::DESK_TOAST_URGENT_SECONDS);
    }
}

// Records the final chart point and triggers either escape or airport arrest.
void Game::onFleeClicked() {
    if (!city_.canFlee()) {
        return;
    }
    showOrdersModal_ = false;
    audio_.playSfx("stamp_thud");
    db_.recordHistoryPoint(city_.slotId, city_.currentMonth,
                           city_.popularity, city_.cityReserves, city_.personalBalance);
    const EndingType flightEnding = city_.evaluateFlightEnding();
    triggerEnding(flightEnding, city_.currentMonth);
}

// Ends the run, saves it to the past-terms archive, deletes the active save, and plays ending audio.
void Game::triggerEnding(EndingType ending, int monthsSurvived) {
    ending_ = ending;
    endingMonthsSurvived_ = monthsSurvived;

    // Check before recordPastRun() so we know whether this ending is a brand-new trophy unlock.
    newTrophyUnlocked_ = !db_.getUnlockedEndings().contains(endingInfo(ending_).code);

    // Load news and chart history before deleting the save slot, because ON DELETE CASCADE wipes them.
    newsCache_    = db_.getAllNews(city_.slotId);
    historyCache_ = db_.getRunHistory(city_.slotId);
    db_.recordPastRun(city_, ending_, endingMonthsSurvived_);
    db_.deleteSaveSlot(city_.slotId);
    refreshSlotSummaries();
    unlockedEndingsCache_ = db_.getUnlockedEndings();

    audio_.stopAllSfx();
    switch (ending) {
        case EndingType::HOUSE_RAID:
        case EndingType::CAUGHT_FLEEING:
            audio_.playSfx("siren");
            triggerScreenShake(8.0f, 0.45f);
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
            triggerScreenShake(5.5f, 0.30f);
            break;
    }

    // Match the ending music to the outcome: ballroom fanfare for victory, courtroom noir for arrests.
    if (ending == EndingType::HONEST_REELECTION || ending == EndingType::CORRUPT_REELECTION) {
        audio_.playMusic("victory_theme.ogg");
    } else if (ending == EndingType::AIRPORT_ESCAPE) {
        audio_.playMusic("menu_theme.ogg");
    } else if (ending == EndingType::HOUSE_RAID || ending == EndingType::CAUGHT_FLEEING) {
        audio_.playMusic("prosecutor_theme.ogg");
    } else {
        audio_.playMusic("crisis_theme.ogg");
    }

    screen_ = ScreenState::ENDING_SCREEN;
}
