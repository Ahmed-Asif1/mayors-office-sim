#include "Game.hpp"
#include "Constants.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <sstream>

using namespace std;

namespace {
    constexpr int kNewsPerPage = 3;
    constexpr int kRunsPerPage = 6;

    const char* monthName(int month) {
        static const char* kMonths[] = {
            "January", "February", "March", "April", "May", "June",
            "July", "August", "September", "October", "November", "December"
        };
        if (month >= 1 && month <= 12) {
            return kMonths[month - 1];
        }
        return "Election Night";
    }

    string toUpperAscii(string s) {
        for (char& ch : s) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        return s;
    }

    string toLowerAscii(string s) {
        for (char& ch : s) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        return s;
    }

    string trimAscii(const string& s) {
        const size_t first = s.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            return "";
        }
        const size_t last = s.find_last_not_of(" \t\r\n");
        return s.substr(first, last - first + 1);
    }

    // Strips any leading "MAYOR " prefix so typing "Mayor Adam" never prints "MAYOR MAYOR ADAM".
    string sanitizeMayorName(const string& rawName) {
        string cleaned = trimAscii(rawName);
        string upper = toUpperAscii(cleaned);
        while (upper.starts_with("MAYOR ")) {
            cleaned = trimAscii(cleaned.substr(6));
            upper = toUpperAscii(cleaned);
        }
        return cleaned;
    }

    string formatMayorTitle(const string& rawName) {
        const string cleaned = sanitizeMayorName(rawName);
        if (cleaned.empty() || toUpperAscii(cleaned) == "MAYOR") {
            return "OFFICE OF THE MAYOR";
        }
        return "MAYOR " + toUpperAscii(cleaned);
    }

    string formatShortK(int amountK) {
        if (amountK < 0) {
            return "-$" + to_string(-amountK) + "k";
        }
        return "$" + to_string(amountK) + "k";
    }

    void drawBackdropDim(sf::RenderTarget& target, uint8_t alpha) {
        sf::RectangleShape overlay({static_cast<float>(Constants::WINDOW_WIDTH),
                                    static_cast<float>(Constants::WINDOW_HEIGHT)});
        overlay.setFillColor(sf::Color(10, 8, 6, alpha));
        target.draw(overlay);
    }

    void drawDoubleFrame(sf::RenderTarget& target, sf::FloatRect outer,
                         sf::Color fill, sf::Color outerCol, sf::Color innerCol,
                         float outerThickness = 3.0f, float inset = 8.0f) {
        UIWidgets::drawPanel(target, outer, fill, outerCol, outerThickness);
        const sf::FloatRect inner(
            {outer.position.x + inset, outer.position.y + inset},
            {outer.size.x - inset * 2.0f, outer.size.y - inset * 2.0f}
        );
        UIWidgets::drawPanel(target, inner, sf::Color::Transparent, innerCol, 1.0f);
    }

    string formatChoiceEffectSummary(const NewsEntry& story) {
        vector<string> parts;
        if (story.deltaPopularity != 0) {
            parts.push_back(string("Public Approval ")
                            + (story.deltaPopularity > 0 ? "+" : "")
                            + to_string(story.deltaPopularity) + "%");
        }
        if (story.deltaReserves != 0) {
            parts.push_back("City Treasury " + UIWidgets::formatCurrency(story.deltaReserves, true));
        }
        if (story.deltaPersonal != 0) {
            parts.push_back("Personal Retainer " + UIWidgets::formatCurrency(story.deltaPersonal, true));
        }
        if (parts.empty()) {
            return "Official Ledger: No immediate fiscal or approval shift recorded.";
        }
        ostringstream oss;
        oss << "Official Ledger:  ";
        for (size_t i = 0; i < parts.size(); ++i) {
            if (i > 0) {
                oss << "   |   ";
            }
            oss << parts[i];
        }
        return oss.str();
    }
} // namespace

// ============================================================================
// 1. Setup, Assets & Letterbox Viewport
// ============================================================================

// Initializes the SFML window, loads SQLite schema/seed data, warms up core fonts/textures,
// positions all UI buttons/hotspots, and starts the main menu theme.
Game::Game()
    : db_(Constants::DB_PATH) {

    createWindow(false);

    if (!db_.initialize(Constants::SCHEMA_PATH, Constants::SEED_PATH)) {
        statusBanner_ = "Database warning: " + db_.lastError();
    }

    // Warm up core fonts and desk textures once at startup so the first frame doesn't hitch.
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

    // 3 Save Slot cards on Main Menu (centered inside 230..1050)
    for (size_t i = 0; i < 3; ++i) {
        slotCardBounds_[i] = sf::FloatRect(
            {266.0f + static_cast<float>(i) * 255.0f, 228.0f},
            {238.0f, 74.0f}
        );
    }
    refreshSlotSummaries();

    // Main Menu buttons
    btnNewTerm_         = UIWidgets::Button(sf::FloatRect({440.0f, 372.0f}, {400.0f, 44.0f}), "BEGIN NEW TERM (SLOT 1)");
    btnContinue_        = UIWidgets::Button(sf::FloatRect({440.0f, 424.0f}, {400.0f, 44.0f}), "RESUME SAVED TERM (SLOT 1)", slotSummaries_[0].occupied);
    btnTogglePreview_   = UIWidgets::Button(sf::FloatRect({440.0f, 476.0f}, {400.0f, 44.0f}), "CHOICE PREVIEWS: SHOWN (STANDARD)");
    btnArchives_        = UIWidgets::Button(sf::FloatRect({440.0f, 528.0f}, {400.0f, 44.0f}), "MUNICIPAL ARCHIVES");
    btnExit_            = UIWidgets::Button(sf::FloatRect({440.0f, 580.0f}, {400.0f, 44.0f}), "EXIT TO DESKTOP");
    btnDialoguePreview_ = UIWidgets::Button(sf::FloatRect({1012.0f, 356.0f}, {150.0f, 26.0f}), "EFFECTS: SHOWN", true, false, true);

    // Office Hub hotspots & bottom action bar
    phoneHotspot_ = UIWidgets::Hotspot(
        sf::FloatRect({Constants::PHONE_HOTSPOT_X, Constants::PHONE_HOTSPOT_Y},
                      {Constants::PHONE_HOTSPOT_W, Constants::PHONE_HOTSPOT_H}),
        "phone_idle", "OFFICIAL TELEPHONE"
    );
    newsHotspot_ = UIWidgets::Hotspot(
        sf::FloatRect({Constants::NEWS_HOTSPOT_X, Constants::NEWS_HOTSPOT_Y},
                      {Constants::NEWS_HOTSPOT_W, Constants::NEWS_HOTSPOT_H}),
        "newspaper_idle", "THE CHRONICLE"
    );

    btnAdvanceMonth_   = UIWidgets::Button(sf::FloatRect({420.0f, 648.0f}, {440.0f, 48.0f}), "COMPLETE APPOINTMENTS TO ADVANCE", false);
    btnFlee_           = UIWidgets::Button(sf::FloatRect({874.0f, 648.0f}, {382.0f, 48.0f}), "FLEE COUNTRY (Requires $120,000 Personal)", false, true);
    btnBond_           = UIWidgets::Button(sf::FloatRect({24.0f, 648.0f}, {382.0f, 48.0f}), "ISSUE EMERGENCY BOND (+$45,000)", false, true);
    btnHubMenu_        = UIWidgets::Button(sf::FloatRect({1134.0f, 18.0f}, {124.0f, 48.0f}), "MAIN MENU");
    btnCloseStatement_ = UIWidgets::Button(sf::FloatRect({470.0f, 492.0f}, {340.0f, 44.0f}), "CONTINUE TO NEXT MONTH", true, false, true);

    // 5-Notch Municipal Tax Slider bounds inside Desk Blotter (x=434..846, y=592..624)
    for (size_t i = 0; i < Constants::NUM_TAX_RATES; ++i) {
        taxNotchBounds_[i] = sf::FloatRect(
            {434.0f + static_cast<float>(i) * 83.0f, 592.0f},
            {80.0f, 32.0f}
        );
    }

    // Newspaper, Ending & Archives buttons
    btnNewsPrev_       = UIWidgets::Button(sf::FloatRect({196.0f, 636.0f}, {200.0f, 40.0f}), "< NEWER PAGE", true, false, true);
    btnCloseNewspaper_ = UIWidgets::Button(sf::FloatRect({520.0f, 636.0f}, {240.0f, 40.0f}), "FOLD PAPER (ESC)", true, false, true);
    btnNewsNext_       = UIWidgets::Button(sf::FloatRect({884.0f, 636.0f}, {200.0f, 40.0f}), "OLDER PAGE >", true, false, true);

    btnEndingMenu_     = UIWidgets::Button(sf::FloatRect({380.0f, 634.0f}, {240.0f, 42.0f}), "RETURN TO MAIN MENU", true, false, true);
    btnEndingArchives_ = UIWidgets::Button(sf::FloatRect({660.0f, 634.0f}, {240.0f, 42.0f}), "OPEN MUNICIPAL ARCHIVES", true, false, true);

    btnArchivesPrev_   = UIWidgets::Button(sf::FloatRect({132.0f, 634.0f}, {180.0f, 42.0f}), "< NEWER PAGE", true, false, true);
    btnArchivesClear_  = UIWidgets::Button(sf::FloatRect({390.0f, 634.0f}, {230.0f, 42.0f}), "CLEAR ALL ARCHIVES", true, true, false);
    btnArchivesBack_   = UIWidgets::Button(sf::FloatRect({650.0f, 634.0f}, {230.0f, 42.0f}), "CLOSE LEDGER (ESC)", true, false, true);
    btnArchivesNext_   = UIWidgets::Button(sf::FloatRect({968.0f, 634.0f}, {180.0f, 42.0f}), "OLDER PAGE >", true, false, true);

    audio_.playMusic("menu_theme.ogg");
}

void Game::refreshSlotSummaries() {
    for (int i = 0; i < 3; ++i) {
        slotSummaries_[static_cast<size_t>(i)] = db_.getSaveSlotSummary(i + 1);
    }
}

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

void Game::applyWindowIcon() {
    if (assets_.hasTextureFile("city_hall_seal")) {
        const sf::Image sealImg = assets_.getTexture("city_hall_seal").copyToImage();
        const sf::Vector2u sz = sealImg.getSize();
        if (sz.x > 0 && sz.y > 0) {
            window_.setIcon(sz, sealImg.getPixelsPtr());
        }
    }
}

void Game::toggleFullscreen() {
    createWindow(!isFullscreen_);
    applyWindowIcon();
    mouseWorldPos_ = window_.mapPixelToCoords(sf::Mouse::getPosition(window_));
}

// Locks the logical camera to 1280x720 and adds black bars on wider or taller windows
// so buttons and artwork never stretch or distort.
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

    window_.setView(view);
}

// ============================================================================
// 2. Main Loop, Input Routing & Hover Updates
// ============================================================================

void Game::run() {
    sf::Clock frameClock;
    while (window_.isOpen()) {
        const float dt = frameClock.restart().asSeconds();
        handleEvents();
        update(dt);
        render();
    }
}

// Polls all SFML 3 window events and routes keyboard/mouse input to the active screen.
// Uses mapPixelToCoords() on every mouse move/click to convert raw window pixels into our
// 1280x720 virtual coordinate space, keeping clicks accurate on any window size or monitor.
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
            const sf::Keyboard::Key key = keyPressed->code;

            if (key == sf::Keyboard::Key::F11 ||
                (key == sf::Keyboard::Key::Enter && keyPressed->alt)) {
                toggleFullscreen();
                return;
            }

            // Mute toggle (ignored on Main Menu so typing 'm' in the Mayor's name works normally).
            if (key == sf::Keyboard::Key::M && screen_ != ScreenState::MAIN_MENU) {
                audio_.toggleMute();
                continue;
            }

            if (screen_ == ScreenState::EVENT_DIALOGUE) {
                handleDialogueKeyPress(key);
            } else if (screen_ == ScreenState::OFFICE_HUB) {
                if (statementModal_) {
                    if (key == sf::Keyboard::Key::Space ||
                        key == sf::Keyboard::Key::Enter ||
                        key == sf::Keyboard::Key::Escape) {
                        statementModal_.reset();
                        if (hasPendingCalls()) {
                            audio_.playSfx("phone_ring");
                        }
                    }
                } else {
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
                        if (city_.taxRateIndex > 0) {
                            city_.setTaxRate(city_.taxRateIndex - 1);
                            db_.saveGame(city_);
                            audio_.playSfx("page_flip");
                        }
                    } else if (key == sf::Keyboard::Key::Right || key == sf::Keyboard::Key::RBracket) {
                        if (city_.taxRateIndex < Constants::NUM_TAX_RATES - 1) {
                            city_.setTaxRate(city_.taxRateIndex + 1);
                            db_.saveGame(city_);
                            audio_.playSfx("page_flip");
                        }
                    }
                }
            } else if (screen_ == ScreenState::NEWSPAPER_VIEW) {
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
            } else if (screen_ == ScreenState::ENDING_SCREEN) {
                if (key == sf::Keyboard::Key::Escape) {
                    returnToMainMenu();
                }
            } else if (screen_ == ScreenState::ARCHIVES_VIEW) {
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
            }
        }

        if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseBtn->button == sf::Mouse::Button::Left) {
                const sf::Vector2f clickPos = window_.mapPixelToCoords(mouseBtn->position);
                mouseWorldPos_ = clickPos;

                switch (screen_) {
                    case ScreenState::MAIN_MENU:
                        handleMainMenuClick(clickPos);
                        break;
                    case ScreenState::OFFICE_HUB:
                        handleOfficeHubClick(clickPos);
                        break;
                    case ScreenState::EVENT_DIALOGUE:
                        handleDialogueClick(clickPos);
                        break;
                    case ScreenState::NEWSPAPER_VIEW:
                        handleNewspaperClick(clickPos);
                        break;
                    case ScreenState::ENDING_SCREEN:
                        handleEndingClick(clickPos);
                        break;
                    case ScreenState::ARCHIVES_VIEW:
                        handleArchivesClick(clickPos);
                        break;
                }
            }
        }
    }
}

// Updates animations, audio cross-fades, button labels, and hover highlights each frame.
void Game::update(float dt) {
    elapsedSeconds_ = animClock_.getElapsedTime().asSeconds();
    audio_.update(dt);

    switch (screen_) {
        case ScreenState::MAIN_MENU: {
            if (audio_.currentMusic() != "menu_theme.ogg") {
                audio_.playMusic("menu_theme.ogg");
            }

            const SaveSlotSummary& sel = slotSummaries_[static_cast<size_t>(selectedSlotId_ - 1)];
            btnNewTerm_.label = sel.occupied
                ? ("OVERWRITE & BEGIN NEW TERM (SLOT " + to_string(selectedSlotId_) + ")")
                : ("BEGIN NEW TERM (SLOT " + to_string(selectedSlotId_) + ")");
            btnContinue_.enabled = sel.occupied;
            btnContinue_.label = sel.occupied
                ? ("RESUME SAVED TERM (SLOT " + to_string(selectedSlotId_) + " -- MONTH " + to_string(sel.currentMonth) + ")")
                : ("NO SAVED TERM IN SLOT " + to_string(selectedSlotId_));
            btnTogglePreview_.label = hideChoiceEffects_
                ? "CHOICE PREVIEWS: HIDDEN (BLIND MODE)"
                : "CHOICE PREVIEWS: SHOWN (STANDARD)";

            btnNewTerm_.hovered       = btnNewTerm_.contains(mouseWorldPos_);
            btnContinue_.hovered      = btnContinue_.enabled && btnContinue_.contains(mouseWorldPos_);
            btnTogglePreview_.hovered = btnTogglePreview_.contains(mouseWorldPos_);
            btnArchives_.hovered      = btnArchives_.contains(mouseWorldPos_);
            btnExit_.hovered          = btnExit_.contains(mouseWorldPos_);
            break;
        }
        case ScreenState::OFFICE_HUB: {
            if (statementModal_) {
                phoneHotspot_.hovered      = false;
                newsHotspot_.hovered       = false;
                btnAdvanceMonth_.hovered   = false;
                btnFlee_.hovered           = false;
                btnBond_.hovered           = false;
                btnHubMenu_.hovered        = false;
                btnCloseStatement_.hovered = btnCloseStatement_.contains(mouseWorldPos_);
                break;
            }

            const int totalCalls = targetEventsForCurrentQueue();
            const int remainingCalls = max(0, totalCalls - city_.eventsCompletedInMonth);
            const bool hasCallsLeft = (remainingCalls > 0);

            phoneHotspot_.glowing     = hasCallsLeft;
            phoneHotspot_.showBadge   = hasCallsLeft;
            phoneHotspot_.urgentBadge = false;
            phoneHotspot_.badgeText   = hasCallsLeft
                ? ("LINE RINGING (" + to_string(remainingCalls) + ")")
                : "";
            phoneHotspot_.caption     = hasCallsLeft ? "OFFICIAL TELEPHONE" : "CALLS COMPLETE";
            phoneHotspot_.hovered     = hasCallsLeft && phoneHotspot_.contains(mouseWorldPos_);

            newsHotspot_.glowing      = newsBadge_;
            newsHotspot_.showBadge    = newsBadge_;
            newsHotspot_.urgentBadge  = breakingNewsBadge_;
            newsHotspot_.badgeText    = breakingNewsBadge_ ? "BREAKING!" : (newsBadge_ ? "NEW EDITION" : "");
            newsHotspot_.caption      = "THE CHRONICLE";
            newsHotspot_.hovered      = newsHotspot_.contains(mouseWorldPos_);

            btnAdvanceMonth_.enabled       = !hasCallsLeft;
            btnAdvanceMonth_.isReadyAction = !hasCallsLeft;
            if (btnAdvanceMonth_.enabled) {
                btnAdvanceMonth_.label = (city_.currentMonth >= Constants::MAX_MONTHS)
                    ? "PROCEED TO ELECTION NIGHT >>"
                    : ("END " + toUpperAscii(monthName(city_.currentMonth)) + " & SETTLE TREASURY >>");
            } else {
                btnAdvanceMonth_.label = "TAKE SCHEDULED CALLS FIRST ("
                    + to_string(city_.eventsCompletedInMonth) + " OF " + to_string(totalCalls) + " DONE)";
            }
            btnAdvanceMonth_.hovered = btnAdvanceMonth_.enabled && btnAdvanceMonth_.contains(mouseWorldPos_);

            btnFlee_.enabled = city_.canFlee();
            btnFlee_.label = btnFlee_.enabled
                ? ("BOARD MIDNIGHT FLIGHT (" + UIWidgets::formatCurrency(city_.personalBalance) + ")")
                : ("FLEE COUNTRY [Requires " + UIWidgets::formatCurrency(Constants::FLEE_MIN_BALANCE) + " Personal]");
            btnFlee_.hovered = btnFlee_.enabled && btnFlee_.contains(mouseWorldPos_);

            btnBond_.enabled = city_.canIssueEmergencyBond();
            if (city_.bondIssued) {
                btnBond_.label = "EMERGENCY BOND ALREADY ISSUED";
            } else if (btnBond_.enabled) {
                btnBond_.label = "ISSUE EMERGENCY BOND (+$"
                    + to_string(Constants::BOND_CASH_INJECTION / 1000) + "k / "
                    + to_string(Constants::BOND_POPULARITY_PENALTY) + "% App / +$"
                    + to_string(Constants::BOND_EXTRA_UPKEEP / 1000) + "k/mo)";
            } else {
                btnBond_.label = "EMERGENCY BOND [Unlocked < "
                    + UIWidgets::formatCurrency(Constants::BOND_TRIGGER_THRESHOLD) + " Treasury]";
            }
            btnBond_.hovered = btnBond_.enabled && btnBond_.contains(mouseWorldPos_);

            btnHubMenu_.hovered = btnHubMenu_.contains(mouseWorldPos_);
            break;
        }
        case ScreenState::EVENT_DIALOGUE: {
            for (UIWidgets::ChoiceCard& card : choiceCards_) {
                card.hovered = card.enabled && card.contains(mouseWorldPos_);
            }
            btnDialoguePreview_.label   = hideChoiceEffects_ ? "EFFECTS: HIDDEN" : "EFFECTS: SHOWN";
            btnDialoguePreview_.hovered = btnDialoguePreview_.contains(mouseWorldPos_);
            break;
        }
        case ScreenState::NEWSPAPER_VIEW: {
            const int maxPage = maxNewspaperPage();
            newspaperPage_ = clamp(newspaperPage_, 0, maxPage);

            btnNewsPrev_.enabled = (newspaperPage_ > 0);
            btnNewsNext_.enabled = (newspaperPage_ < maxPage);
            btnNewsPrev_.hovered = btnNewsPrev_.enabled && btnNewsPrev_.contains(mouseWorldPos_);
            btnNewsNext_.hovered = btnNewsNext_.enabled && btnNewsNext_.contains(mouseWorldPos_);
            btnCloseNewspaper_.hovered = btnCloseNewspaper_.contains(mouseWorldPos_);
            break;
        }
        case ScreenState::ENDING_SCREEN: {
            btnEndingMenu_.hovered     = btnEndingMenu_.contains(mouseWorldPos_);
            btnEndingArchives_.hovered = btnEndingArchives_.contains(mouseWorldPos_);
            break;
        }
        case ScreenState::ARCHIVES_VIEW: {
            const int maxPage = maxArchivesPage();
            if (archivesPage_ > maxPage) {
                archivesPage_ = maxPage;
                rebuildArchivesDeleteButtons();
            }

            btnArchivesPrev_.enabled  = (archivesPage_ > 0);
            btnArchivesNext_.enabled  = (archivesPage_ < maxPage);
            btnArchivesClear_.enabled = !pastRunsCache_.empty();

            btnArchivesPrev_.hovered  = btnArchivesPrev_.enabled && btnArchivesPrev_.contains(mouseWorldPos_);
            btnArchivesNext_.hovered  = btnArchivesNext_.enabled && btnArchivesNext_.contains(mouseWorldPos_);
            btnArchivesClear_.hovered = btnArchivesClear_.enabled && btnArchivesClear_.contains(mouseWorldPos_);
            btnArchivesBack_.hovered  = btnArchivesBack_.contains(mouseWorldPos_);

            for (auto& [runId, btn] : archiveDeleteButtons_) {
                btn.hovered = btn.contains(mouseWorldPos_);
            }
            break;
        }
    }
}

void Game::rebuildArchivesDeleteButtons() {
    archiveDeleteButtons_.clear();
    const int totalRuns = static_cast<int>(pastRunsCache_.size());
    archivesPage_ = clamp(archivesPage_, 0, maxArchivesPage());

    const int startIdx = archivesPage_ * kRunsPerPage;
    const int endIdx = min(totalRuns, startIdx + kRunsPerPage);

    float curY = 112.0f;
    for (int i = startIdx; i < endIdx; ++i) {
        const RunRecord& r = pastRunsCache_[static_cast<size_t>(i)];
        UIWidgets::Button delBtn(
            sf::FloatRect({1032.0f, curY + 8.0f}, {104.0f, 28.0f}),
            "EXPUNGE",
            true,
            true,
            false
        );
        archiveDeleteButtons_.emplace_back(r.runId, move(delBtn));
        curY += 84.0f;
    }
}

// ============================================================================
// 3. Workflow Transitions & State Coordination
// ============================================================================

int Game::targetEventsForCurrentQueue() const {
    const int available = static_cast<int>(city_.monthQueue.size());
    return min(Constants::EVENTS_PER_MONTH, available);
}

bool Game::hasPendingCalls() const {
    return city_.eventsCompletedInMonth < targetEventsForCurrentQueue();
}

int Game::maxNewspaperPage() const {
    return max(0, (static_cast<int>(newsCache_.size()) - 1) / kNewsPerPage);
}

int Game::maxArchivesPage() const {
    return max(0, (static_cast<int>(pastRunsCache_.size()) - 1) / kRunsPerPage);
}

void Game::openNewspaper() {
    audio_.stopAllSfx();
    audio_.playSfx("page_flip");
    newsCache_ = db_.getAllNews(city_.slotId);
    newsBadge_ = false;
    breakingNewsBadge_ = false;
    newspaperPage_ = 0;
    screen_ = ScreenState::NEWSPAPER_VIEW;
}

void Game::openArchives() {
    audio_.stopAllSfx();
    audio_.playSfx("page_flip");
    pastRunsCache_ = db_.getPastRuns();
    archivesPage_ = 0;
    rebuildArchivesDeleteButtons();
    screen_ = ScreenState::ARCHIVES_VIEW;
}

void Game::returnToMainMenu() {
    audio_.stopAllSfx();
    refreshSlotSummaries();
    audio_.playMusic("menu_theme.ogg");
    screen_ = ScreenState::MAIN_MENU;
}

// Picks the right music track based on the current month or hidden Corruption Heat.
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

// Picks up to EVENTS_PER_MONTH eligible events once per month and locks them into city_.monthQueue.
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

void Game::startNewTerm() {
    db_.deleteSaveSlot(selectedSlotId_);

    const string sanitized = sanitizeMayorName(mayorNameInput_);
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

    refreshSlotSummaries();
    updateMusicForState();
    audio_.playSfx("phone_ring");
    screen_ = ScreenState::OFFICE_HUB;
}

void Game::continueTerm() {
    if (!db_.loadGame(city_, selectedSlotId_)) {
        statusBanner_ = "Could not load saved game in Slot " + to_string(selectedSlotId_) + ".";
        return;
    }

    city_.mayorName = sanitizeMayorName(city_.mayorName);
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
    newsBadge_ = !newsCache_.empty();
    breakingNewsBadge_ = false;
    currentEvent_.reset();
    ending_ = EndingType::NONE;

    updateMusicForState();
    if (hasPendingCalls()) {
        audio_.playSfx("phone_ring");
    }
    screen_ = ScreenState::OFFICE_HUB;
}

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
    const size_t numChoices = min<size_t>(currentEvent_->choices.size(), 4);
    const bool fourChoices = (numChoices >= 4);
    const float startY = fourChoices ? 398.0f : 408.0f;
    const float cardH  = fourChoices ? 66.0f  : 80.0f;
    const float gapY   = fourChoices ? 6.0f   : 12.0f;

    for (size_t i = 0; i < numChoices; ++i) {
        const ChoiceData& c = currentEvent_->choices[i];
        const bool selectable = city_.meetsRequirements(c);
        const float y = startY + static_cast<float>(i) * (cardH + gapY);

        choiceCards_.emplace_back(
            sf::FloatRect({96.0f, y}, {1088.0f, cardH}),
            static_cast<int>(i + 1),
            c,
            selectable
        );
    }

    screen_ = ScreenState::EVENT_DIALOGUE;
}

// Prints a one-time BREAKING! investigative story into The Chronicle whenever hidden
// Corruption Heat crosses 20, 40, 60, or 75. Uses rumor_<tier> flags so each tier fires once.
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

// Runs the full post-decision pipeline: stamp sound -> update CityState -> log headline & rumors
// -> save progress immediately -> update music -> check if an immediate ending fired.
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

// Settles taxes, upkeep, and bond debt at the end of a month, records a chart point,
// checks for immediate endings or Month 12 Election Night, and opens the ledger popup.
void Game::onAdvanceMonthClicked() {
    const int completedMonth = city_.currentMonth;
    const MonthlyStatement stmt = city_.advanceMonth();

    // Record the post-upkeep chart point before checking endings so the graph reflects final balances.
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

void Game::onFleeClicked() {
    if (!city_.canFlee()) {
        return;
    }
    db_.recordHistoryPoint(city_.slotId, city_.currentMonth,
                           city_.popularity, city_.cityReserves, city_.personalBalance);
    const EndingType flightEnding = city_.evaluateFlightEnding();
    triggerEnding(flightEnding, city_.currentMonth);
}

// Finalizes a completed term, archives it to past_runs, clears the active save slot,
// and plays the ending's stinger sound and music.
void Game::triggerEnding(EndingType ending, int monthsSurvived) {
    ending_ = ending;
    endingMonthsSurvived_ = monthsSurvived;

    // Snapshot decision_log and run_history into memory BEFORE deleteSaveSlot(),
    // because ON DELETE CASCADE removes every row tied to this slot_id in SQLite.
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

void Game::handleMainMenuTextEntered(char32_t unicode) {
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

void Game::handleMainMenuClick(sf::Vector2f mousePos) {
    for (int i = 0; i < 3; ++i) {
        const size_t idx = static_cast<size_t>(i);
        if (slotCardBounds_[idx].contains(mousePos)) {
            if (selectedSlotId_ != i + 1) {
                selectedSlotId_ = i + 1;
                audio_.playSfx("page_flip");
                const SaveSlotSummary& sum = slotSummaries_[idx];
                if (sum.occupied && !sum.mayorName.empty()) {
                    mayorNameInput_ = sanitizeMayorName(sum.mayorName);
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
    } else if (btnTogglePreview_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        hideChoiceEffects_ = !hideChoiceEffects_;
    } else if (btnArchives_.contains(mousePos)) {
        openArchives();
    } else if (btnExit_.contains(mousePos)) {
        window_.close();
    }
}

void Game::handleOfficeHubClick(sf::Vector2f mousePos) {
    if (statementModal_) {
        if (btnCloseStatement_.contains(mousePos)) {
            statementModal_.reset();
            if (hasPendingCalls()) {
                audio_.playSfx("phone_ring");
            }
        }
        return;
    }

    if (btnHubMenu_.contains(mousePos)) {
        db_.saveGame(city_);
        returnToMainMenu();
        return;
    }

    for (int i = 0; i < Constants::NUM_TAX_RATES; ++i) {
        if (taxNotchBounds_[static_cast<size_t>(i)].contains(mousePos)) {
            if (city_.taxRateIndex != i) {
                city_.setTaxRate(i);
                db_.saveGame(city_);
                audio_.playSfx("page_flip");
            }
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

// ============================================================================
// 4. Screen Renderers
// ============================================================================

void Game::render() {
    // Keep the 16:9 letterbox viewport synced if the OS resized or moved the window.
    const sf::Vector2u currentSize = window_.getSize();
    if (currentSize != lastWindowSize_ && currentSize.x > 0 && currentSize.y > 0) {
        applyLetterboxView(currentSize.x, currentSize.y);
        mouseWorldPos_ = window_.mapPixelToCoords(sf::Mouse::getPosition(window_));
    }

    window_.clear(sf::Color(14, 12, 10));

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
        case ScreenState::MAIN_MENU:
            renderMainMenu();
            break;
        case ScreenState::OFFICE_HUB:
            renderOfficeHub();
            break;
        case ScreenState::EVENT_DIALOGUE:
            renderOfficeHub();
            renderEventDialogue();
            break;
        case ScreenState::NEWSPAPER_VIEW:
            renderOfficeHub();
            renderNewspaperView();
            break;
        case ScreenState::ENDING_SCREEN:
            renderEndingScreen();
            break;
        case ScreenState::ARCHIVES_VIEW:
            renderArchivesView();
            break;
    }

    renderStatusBanner();
    window_.display();
}

void Game::renderMainMenu() {
    const sf::Font& serifFont   = assets_.getSerifFont();
    const sf::Font& serifBold   = assets_.getSerifBoldFont();
    const sf::Font& serifItalic = assets_.getSerifItalicFont();

    drawBackdropDim(window_, 185);

    // Executive dossier frame (820x636 centered)
    drawDoubleFrame(window_, sf::FloatRect({230.0f, 24.0f}, {820.0f, 636.0f}),
                    sf::Color(26, 20, 16, 248), sf::Color(188, 152, 84), sf::Color(112, 90, 54));

    if (assets_.hasTextureFile("city_hall_seal")) {
        UIWidgets::drawFittedSprite(window_, assets_.getTexture("city_hall_seal"),
                                    sf::FloatRect({522.0f, 44.0f}, {104.0f, 104.0f}), 0.0f);

        const sf::FloatRect mayorFrame({650.0f, 42.0f}, {108.0f, 108.0f});
        UIWidgets::drawPanel(window_, mayorFrame, sf::Color(35, 52, 78), sf::Color(198, 162, 88), 2.0f);
        UIWidgets::drawFittedSprite(window_, assets_.getTexture("mayor"), mayorFrame, 4.0f);
    } else {
        const sf::FloatRect mayorFrame({586.0f, 42.0f}, {108.0f, 108.0f});
        UIWidgets::drawPanel(window_, mayorFrame, sf::Color(35, 52, 78), sf::Color(198, 162, 88), 2.0f);
        UIWidgets::drawFittedSprite(window_, assets_.getTexture("mayor"), mayorFrame, 4.0f);
    }

    UIWidgets::drawCenteredText(window_, "THE MAYOR'S OFFICE", serifBold, 32,
                                sf::Color(244, 224, 164), 640.0f, 158.0f);
    UIWidgets::drawCenteredText(window_, "A Twelve-Month Municipal Political & Editorial Simulation",
                                serifItalic, 15, sf::Color(210, 198, 176), 640.0f, 196.0f);

    // 3 Interactive Save Slot Cards
    for (int i = 0; i < 3; ++i) {
        const size_t idx = static_cast<size_t>(i);
        const sf::FloatRect& cardRect = slotCardBounds_[idx];
        const SaveSlotSummary& sum = slotSummaries_[idx];
        const bool selected = (selectedSlotId_ == i + 1);
        const bool hovered  = cardRect.contains(mouseWorldPos_);

        const sf::Color cardFill = selected ? sf::Color(240, 230, 206, 255)
                                 : (hovered ? sf::Color(46, 36, 28, 248) : sf::Color(34, 26, 20, 240));
        const sf::Color cardOutline = selected ? sf::Color(168, 36, 30)
                                    : (hovered ? sf::Color(224, 186, 98) : sf::Color(126, 104, 64));
        UIWidgets::drawPanel(window_, cardRect, cardFill, cardOutline, selected ? 2.5f : 1.5f);

        const sf::Color headCol = selected ? sf::Color(138, 28, 24) : sf::Color(244, 220, 154);
        const sf::Color bodyCol = selected ? sf::Color(28, 22, 16)  : sf::Color(210, 200, 182);
        const sf::Color subCol  = selected ? sf::Color(86, 72, 54)  : sf::Color(156, 146, 130);

        sf::Text slotTitle(serifBold, "SLOT " + to_string(i + 1) + (selected ? "  [SELECTED]" : ""), 13);
        slotTitle.setFillColor(headCol);
        slotTitle.setPosition({cardRect.position.x + 12.0f, cardRect.position.y + 8.0f});
        window_.draw(slotTitle);

        if (sum.occupied) {
            UIWidgets::drawRightText(window_, "Mo " + to_string(sum.currentMonth) + "/12",
                                     serifBold, 12,
                                     selected ? sf::Color(36, 92, 48) : sf::Color(142, 218, 152),
                                     cardRect.position.x + cardRect.size.x - 12.0f,
                                     cardRect.position.y + 9.0f);

            sf::Text mayorTxt(serifBold, formatMayorTitle(sum.mayorName), 14);
            mayorTxt.setFillColor(bodyCol);
            UIWidgets::fitTextToWidth(mayorTxt, cardRect.size.x - 24.0f, 11);
            mayorTxt.setPosition({cardRect.position.x + 12.0f, cardRect.position.y + 29.0f});
            window_.draw(mayorTxt);

            const string statStr = "App: " + to_string(sum.popularity) + "%  |  "
                                 + UIWidgets::formatCurrency(sum.cityReserves);
            sf::Text statTxt(serifFont, statStr, 12);
            statTxt.setFillColor(subCol);
            UIWidgets::fitTextToWidth(statTxt, cardRect.size.x - 24.0f, 10);
            statTxt.setPosition({cardRect.position.x + 12.0f, cardRect.position.y + 50.0f});
            window_.draw(statTxt);
        } else {
            sf::Text emptyTxt(serifBold, "EMPTY DOSSIER", 14);
            emptyTxt.setFillColor(bodyCol);
            emptyTxt.setPosition({cardRect.position.x + 12.0f, cardRect.position.y + 30.0f});
            window_.draw(emptyTxt);

            sf::Text hintTxt(serifItalic, "Click to select slot", 12);
            hintTxt.setFillColor(subCol);
            hintTxt.setPosition({cardRect.position.x + 12.0f, cardRect.position.y + 50.0f});
            window_.draw(hintTxt);
        }
    }

    // Candidate Name input box
    UIWidgets::drawPanel(window_, sf::FloatRect({440.0f, 314.0f}, {400.0f, 46.0f}),
                         sf::Color(238, 228, 206, 255), sf::Color(92, 74, 52), 1.5f);
    const bool showCursor = (static_cast<int>(elapsedSeconds_ * 2.0f) % 2 == 0);
    const string nameDisplay = "Candidate Name:  " + mayorNameInput_ + (showCursor ? "_" : "");
    sf::Text nameTxt(serifBold, nameDisplay, 16);
    nameTxt.setFillColor(sf::Color(28, 22, 16));
    UIWidgets::fitTextToWidth(nameTxt, 370.0f, 11);
    const sf::FloatRect ntb = nameTxt.getLocalBounds();
    nameTxt.setPosition({456.0f, round(314.0f + (46.0f - ntb.size.y) * 0.5f - ntb.position.y)});
    window_.draw(nameTxt);

    btnNewTerm_.draw(window_, serifBold, 15);
    btnContinue_.draw(window_, serifBold, 15);
    btnTogglePreview_.draw(window_, serifBold, 14);
    btnArchives_.draw(window_, serifBold, 15);
    btnExit_.draw(window_, serifBold, 15);
}

void Game::renderHud() {
    const sf::Font& serifFont = assets_.getSerifFont();
    const sf::Font& serifBold = assets_.getSerifBoldFont();

    UIWidgets::drawPanel(window_, sf::FloatRect({12.0f, 10.0f}, {1256.0f, 64.0f}),
                         sf::Color(24, 18, 14, 245), sf::Color(178, 144, 78), 2.0f);

    // 1. Mayor Administration & Month (x=20..308)
    UIWidgets::drawPanel(window_, sf::FloatRect({20.0f, 16.0f}, {288.0f, 52.0f}),
                         sf::Color(34, 26, 20, 245), sf::Color(108, 88, 54), 1.0f);

    sf::Text mayorLabel(serifBold, formatMayorTitle(city_.mayorName), 14);
    mayorLabel.setFillColor(sf::Color(242, 218, 152));
    UIWidgets::fitTextToWidth(mayorLabel, 210.0f, 10);
    mayorLabel.setPosition({32.0f, 21.0f});
    window_.draw(mayorLabel);

    UIWidgets::drawRightText(window_, "SLOT " + to_string(city_.slotId), serifBold, 11,
                             sf::Color(186, 164, 114), 296.0f, 22.0f);

    ostringstream calOss;
    calOss << monthName(city_.currentMonth) << "  --  Month "
           << min(city_.currentMonth, Constants::MAX_MONTHS)
           << " of " << Constants::MAX_MONTHS;
    sf::Text calTxt(serifFont, calOss.str(), 14);
    calTxt.setFillColor(sf::Color(222, 212, 194));
    UIWidgets::fitTextToWidth(calTxt, 264.0f, 11);
    calTxt.setPosition({32.0f, 43.0f});
    window_.draw(calTxt);

    // 2. Public Approval Rating + Bar (x=316..576)
    UIWidgets::drawPanel(window_, sf::FloatRect({316.0f, 16.0f}, {260.0f, 52.0f}),
                         sf::Color(34, 26, 20, 245), sf::Color(108, 88, 54), 1.0f);

    sf::Text appTitle(serifBold, "PUBLIC APPROVAL", 12);
    appTitle.setFillColor(sf::Color(198, 176, 126));
    appTitle.setPosition({328.0f, 21.0f});
    window_.draw(appTitle);

    const sf::Color appCol = city_.popularity >= Constants::POPULARITY_REELECTION_MIN ? sf::Color(142, 218, 152)
                           : (city_.popularity >= 30 ? sf::Color(238, 198, 108) : sf::Color(235, 112, 104));
    UIWidgets::drawRightText(window_, to_string(city_.popularity) + "%", serifBold, 14,
                             appCol, 564.0f, 19.0f);

    UIWidgets::StatBar popBar(sf::FloatRect({328.0f, 42.0f}, {236.0f, 18.0f}),
                              "", city_.popularity, Constants::MAX_POPULARITY);
    popBar.draw(window_, serifFont);

    // 3. City Treasury & Monthly Net Forecast (x=584..874)
    UIWidgets::drawPanel(window_, sf::FloatRect({584.0f, 16.0f}, {290.0f, 52.0f}),
                         sf::Color(34, 26, 20, 245), sf::Color(108, 88, 54), 1.0f);

    sf::Text trTitle(serifBold, "CITY TREASURY", 12);
    trTitle.setFillColor(sf::Color(198, 176, 126));
    trTitle.setPosition({596.0f, 21.0f});
    window_.draw(trTitle);

    const int netMonthly = city_.getMonthlyNetBudget();
    UIWidgets::drawRightText(window_, "Net " + UIWidgets::formatCurrency(netMonthly, true) + "/mo",
                             serifFont, 12,
                             netMonthly >= 0 ? sf::Color(142, 218, 152) : sf::Color(228, 156, 118),
                             862.0f, 21.0f);

    sf::Text trVal(serifBold, UIWidgets::formatCurrency(city_.cityReserves), 19);
    trVal.setFillColor(city_.cityReserves > 35000 ? sf::Color(238, 232, 214) : sf::Color(242, 118, 108));
    trVal.setPosition({596.0f, 39.0f});
    window_.draw(trVal);

    // 4. Personal Retainer Account (x=882..1126)
    UIWidgets::drawPanel(window_, sf::FloatRect({882.0f, 16.0f}, {244.0f, 52.0f}),
                         sf::Color(34, 26, 20, 245), sf::Color(108, 88, 54), 1.0f);

    sf::Text peTitle(serifBold, "PERSONAL RETAINER", 12);
    peTitle.setFillColor(sf::Color(198, 176, 126));
    peTitle.setPosition({894.0f, 21.0f});
    window_.draw(peTitle);

    UIWidgets::drawRightText(window_,
                             city_.canFlee() ? "FLIGHT READY"
                                             : ("Flight: $" + to_string(Constants::FLEE_MIN_BALANCE / 1000) + "k"),
                             serifFont, 12,
                             city_.canFlee() ? sf::Color(245, 208, 98) : sf::Color(168, 158, 140),
                             1114.0f, 21.0f);

    sf::Text peVal(serifBold, UIWidgets::formatCurrency(city_.personalBalance), 19);
    peVal.setFillColor(city_.canFlee() ? sf::Color(248, 214, 104) : sf::Color(238, 232, 214));
    peVal.setPosition({894.0f, 39.0f});
    window_.draw(peVal);

    // 5. Main Menu Button (x=1134..1258)
    btnHubMenu_.draw(window_, serifBold, 14);
}

void Game::renderOfficeHub() {
    const sf::Font& serifFont = assets_.getSerifFont();
    const sf::Font& serifBold = assets_.getSerifBoldFont();

    renderHud();

    phoneHotspot_.draw(window_, assets_, elapsedSeconds_);
    newsHotspot_.draw(window_, assets_, elapsedSeconds_);

    const int totalCalls = targetEventsForCurrentQueue();
    const int remainingCalls = max(0, totalCalls - city_.eventsCompletedInMonth);
    const bool readyToAdvance = (remainingCalls == 0);

    // Center Desk Blotter (y=486..638)
    const sf::Color blotterBorder = readyToAdvance ? sf::Color(38, 116, 56) : sf::Color(86, 68, 48);
    UIWidgets::drawPanel(window_, sf::FloatRect({420.0f, 486.0f}, {440.0f, 152.0f}),
                         sf::Color(238, 228, 204, 248), blotterBorder, readyToAdvance ? 2.5f : 1.5f);

    const string deskHeading = readyToAdvance
        ? ("ALL " + toUpperAscii(monthName(city_.currentMonth)) + " CALLS COMPLETE -- END MONTH")
        : ("DESK BLOTTER  --  " + toUpperAscii(monthName(city_.currentMonth))
           + " CALL " + to_string(city_.eventsCompletedInMonth + 1) + "/" + to_string(totalCalls));
    sf::Text headTxt(serifBold, deskHeading, 13);
    headTxt.setFillColor(readyToAdvance ? sf::Color(26, 98, 46) : sf::Color(138, 32, 26));
    headTxt.setPosition({436.0f, 493.0f});
    window_.draw(headTxt);

    UIWidgets::drawRule(window_, 434.0f, 513.0f, 412.0f, 1.0f, sf::Color(168, 152, 124));

    string deskStatus;
    if (!readyToAdvance) {
        deskStatus = "Switchboard holds " + to_string(remainingCalls)
                   + " pending call" + (remainingCalls > 1 ? "s" : "")
                   + " on Line One. Lift the Official Telephone to answer.";
    } else if (city_.currentMonth < Constants::MAX_MONTHS) {
        deskStatus = "All " + to_string(totalCalls) + " callers answered for "
                   + string(monthName(city_.currentMonth))
                   + ". Adjust Tax Policy below, read The Chronicle, or conclude the month.";
    } else {
        deskStatus = "December business is concluded. All ward tallies are sealed and ready for Election Night.";
    }

    const string wrappedStatus = UIWidgets::wrapText(deskStatus, serifFont, 13, 412.0f);
    sf::Text statusTxt(serifFont, wrappedStatus, 13);
    statusTxt.setFillColor(sf::Color(32, 26, 20));
    statusTxt.setLineSpacing(1.14f);
    statusTxt.setPosition({436.0f, 520.0f});
    window_.draw(statusTxt);

    // 5-Notch Municipal Tax Policy Slider inside Desk Blotter (y=564..630)
    UIWidgets::drawRule(window_, 434.0f, 562.0f, 412.0f, 1.0f, sf::Color(168, 152, 124));

    const int taxIdx = clamp(city_.taxRateIndex, 0, Constants::NUM_TAX_RATES - 1);
    const int netMo  = city_.getMonthlyNetBudget();
    const int appMo  = city_.getMonthlyTaxPopularityDelta();

    ostringstream taxLabelOss;
    taxLabelOss << "TAX POLICY: " << Constants::TAX_RATE_NAMES[taxIdx]
                << "  (Net " << UIWidgets::formatCurrency(netMo, true) << "/mo, "
                << "Approval " << (appMo >= 0 ? "+" : "") << appMo << "%/mo)";
    sf::Text taxLabel(serifBold, taxLabelOss.str(), 12);
    taxLabel.setFillColor(sf::Color(48, 38, 28));
    UIWidgets::fitTextToWidth(taxLabel, 412.0f, 10);
    taxLabel.setPosition({434.0f, 569.0f});
    window_.draw(taxLabel);

    for (size_t i = 0; i < Constants::NUM_TAX_RATES; ++i) {
        const sf::FloatRect& nr = taxNotchBounds_[i];
        const bool selected = (static_cast<size_t>(taxIdx) == i);
        const bool hovered  = !statementModal_ && nr.contains(mouseWorldPos_);

        const sf::Color nFill = selected ? sf::Color(138, 28, 24)
                              : (hovered ? sf::Color(216, 202, 174) : sf::Color(226, 216, 194));
        const sf::Color nEdge = selected ? sf::Color(58, 20, 18) : sf::Color(118, 100, 72);
        const sf::Color nInk  = selected ? sf::Color(248, 240, 224) : sf::Color(34, 28, 22);
        UIWidgets::drawPanel(window_, nr, nFill, nEdge, selected ? 2.0f : 1.0f);

        sf::Text nt(serifBold, Constants::TAX_RATE_SHORT_NAMES[i], 12);
        nt.setFillColor(nInk);
        const sf::FloatRect ntb = nt.getLocalBounds();
        nt.setPosition({
            round(nr.position.x + (nr.size.x - ntb.size.x) * 0.5f - ntb.position.x),
            round(nr.position.y + (nr.size.y - ntb.size.y) * 0.5f - ntb.position.y)
        });
        window_.draw(nt);
    }

    btnBond_.draw(window_, serifBold, 12);
    btnAdvanceMonth_.draw(window_, serifBold, 14);
    btnFlee_.draw(window_, serifBold, 14);

    if (statementModal_) {
        renderMonthlyStatementModal();
    }
}

void Game::renderMonthlyStatementModal() {
    if (!statementModal_) {
        return;
    }

    const MonthlyStatement& st = *statementModal_;
    const sf::Font& serifFont   = assets_.getSerifFont();
    const sf::Font& serifBold   = assets_.getSerifBoldFont();
    const sf::Font& serifItalic = assets_.getSerifItalicFont();

    drawBackdropDim(window_, 195);
    drawDoubleFrame(window_, sf::FloatRect({360.0f, 154.0f}, {560.0f, 404.0f}),
                    sf::Color(242, 234, 212, 255), sf::Color(52, 42, 32), sf::Color(126, 108, 82));

    const sf::Color inkDark(24, 18, 14);
    const sf::Color inkCrimson(138, 28, 24);
    const sf::Color inkGreen(26, 98, 46);
    const sf::Color inkMuted(86, 72, 54);

    const string heading = "TREASURY SETTLEMENT  --  " + toUpperAscii(monthName(st.settledMonth));
    UIWidgets::drawCenteredText(window_, heading, serifBold, 20, inkDark, 640.0f, 180.0f);

    const int taxIdx = clamp(st.taxRateIndex, 0, Constants::NUM_TAX_RATES - 1);
    UIWidgets::drawCenteredText(
        window_,
        "Active Policy: " + string(Constants::TAX_RATE_NAMES[taxIdx]) + " Municipal Tax Rate",
        serifItalic, 14, inkMuted, 640.0f, 210.0f
    );

    UIWidgets::drawRule(window_, 394.0f, 236.0f, 492.0f, 2.0f, sf::Color(58, 48, 36));

    auto drawRow = [&](float y, const string& left, const string& right,
                       sf::Color rightCol, bool bold = false) {
        sf::Text lTxt(bold ? serifBold : serifFont, left, 16);
        lTxt.setFillColor(inkDark);
        lTxt.setPosition({402.0f, y});
        window_.draw(lTxt);

        UIWidgets::drawRightText(window_, right, serifBold, 16, rightCol, 878.0f, y);
    };

    drawRow(252.0f, "Municipal Tax Collected:", UIWidgets::formatCurrency(st.taxCollected, true), inkGreen);
    drawRow(284.0f, "Base Municipal Upkeep:", UIWidgets::formatCurrency(-st.baseUpkeep, true), inkCrimson);
    if (st.bondDebtService > 0) {
        drawRow(316.0f, "Emergency Bond Debt Service:", UIWidgets::formatCurrency(-st.bondDebtService, true), inkCrimson);
    } else {
        drawRow(316.0f, "Bond Debt Service:", "$0", inkMuted);
    }

    UIWidgets::drawRule(window_, 394.0f, 350.0f, 492.0f, 1.0f, sf::Color(156, 138, 110));

    drawRow(362.0f, "Net Monthly Treasury Change:", UIWidgets::formatCurrency(st.netBudget, true),
            st.netBudget >= 0 ? inkGreen : inkCrimson, true);

    const string popDeltaStr = (st.popularityDelta > 0 ? "+" : "") + to_string(st.popularityDelta) + "%";
    drawRow(396.0f, "Tax Policy Public Approval Shift:", popDeltaStr,
            st.popularityDelta > 0 ? inkGreen : (st.popularityDelta < 0 ? inkCrimson : inkMuted), true);

    UIWidgets::drawRule(window_, 394.0f, 430.0f, 492.0f, 2.0f, sf::Color(58, 48, 36));

    const string finalLine = "New Treasury: " + UIWidgets::formatCurrency(st.newReserves)
                           + "   |   New Approval: " + to_string(st.newPopularity) + "%";
    UIWidgets::drawCenteredText(window_, finalLine, serifBold, 16, inkDark, 640.0f, 446.0f);

    btnCloseStatement_.draw(window_, serifBold, 14);
}

void Game::renderEventDialogue() {
    if (!currentEvent_) {
        return;
    }

    const sf::Font& serifFont   = assets_.getSerifFont();
    const sf::Font& serifBold   = assets_.getSerifBoldFont();
    const sf::Font& serifItalic = assets_.getSerifItalicFont();

    drawBackdropDim(window_, 205);
    drawDoubleFrame(window_, sf::FloatRect({68.0f, 80.0f}, {1144.0f, 610.0f}),
                    sf::Color(32, 24, 18, 252), sf::Color(178, 144, 78), sf::Color(104, 84, 52), 2.5f);

    const sf::FloatRect photoMount({96.0f, 106.0f}, {232.0f, 282.0f});
    UIWidgets::drawPanel(window_, photoMount,
                         sf::Color(236, 226, 202, 255), sf::Color(92, 74, 52), 1.5f);

    const sf::FloatRect portraitFrame({108.0f, 118.0f}, {208.0f, 208.0f});
    UIWidgets::drawPanel(window_, portraitFrame,
                         sf::Color(42, 62, 90, 255), sf::Color(72, 58, 42), 1.5f);
    UIWidgets::drawFittedSprite(window_, assets_.getTexture(currentEvent_->portraitKey), portraitFrame, 2.0f);

    const float mountCenterX = photoMount.position.x + photoMount.size.x * 0.5f;
    UIWidgets::drawCenteredText(window_, toUpperAscii(currentEvent_->speakerName), serifBold, 16,
                                sf::Color(28, 22, 16), mountCenterX, 336.0f, 212.0f);
    UIWidgets::drawCenteredText(window_, "CITY HALL DISPATCH", serifItalic, 12,
                                sf::Color(98, 84, 66), mountCenterX, 360.0f);

    const sf::FloatRect memoSheet({346.0f, 106.0f}, {838.0f, 282.0f});
    UIWidgets::drawPanel(window_, memoSheet,
                         sf::Color(240, 232, 210, 255), sf::Color(92, 74, 52), 1.5f);

    ostringstream memoHeadOss;
    memoHeadOss << "MEMORANDUM  |  " << toUpperAscii(monthName(city_.currentMonth))
                << " -- CALL " << (city_.eventsCompletedInMonth + 1)
                << " OF " << targetEventsForCurrentQueue();
    sf::Text headerLeft(serifBold, memoHeadOss.str(), 13);
    headerLeft.setFillColor(sf::Color(128, 28, 24));
    headerLeft.setPosition({368.0f, 121.0f});
    window_.draw(headerLeft);

    ostringstream statsRightOss;
    statsRightOss << "Treasury: " << UIWidgets::formatCurrency(city_.cityReserves)
                  << "  |  Approval: " << city_.popularity << "%";
    UIWidgets::drawRightText(window_, statsRightOss.str(), serifBold, 13,
                             sf::Color(48, 38, 28), 1162.0f, 121.0f);

    UIWidgets::drawRule(window_, 368.0f, 146.0f, 794.0f, 2.0f, sf::Color(52, 42, 32));
    UIWidgets::drawRule(window_, 368.0f, 150.0f, 794.0f, 1.0f, sf::Color(118, 98, 72));

    const string wrappedDialogue = UIWidgets::wrapText(
        "\"" + currentEvent_->dialogueText + "\"", serifFont, 21, memoSheet.size.x - 52.0f
    );
    sf::Text dialogueTxt(serifFont, wrappedDialogue, 21);
    dialogueTxt.setFillColor(sf::Color(24, 18, 14));
    dialogueTxt.setLineSpacing(1.32f);
    dialogueTxt.setPosition({368.0f, 170.0f});
    window_.draw(dialogueTxt);

    UIWidgets::drawRule(window_, 368.0f, 352.0f, 794.0f, 1.0f, sf::Color(168, 152, 124));
    sf::Text promptHint(serifBold, "SELECT MAYORAL DIRECTIVE TO STAMP & SIGN:", 13);
    promptHint.setFillColor(sf::Color(86, 72, 54));
    promptHint.setPosition({368.0f, 361.0f});
    window_.draw(promptHint);

    btnDialoguePreview_.draw(window_, serifBold, 11);

    for (const UIWidgets::ChoiceCard& card : choiceCards_) {
        card.draw(window_, assets_, city_, hideChoiceEffects_);
    }
}

void Game::renderNewspaperView() {
    const sf::Font& serifFont   = assets_.getSerifFont();
    const sf::Font& serifBold   = assets_.getSerifBoldFont();
    const sf::Font& serifItalic = assets_.getSerifItalicFont();

    drawBackdropDim(window_, 215);
    drawDoubleFrame(window_, sf::FloatRect({170.0f, 28.0f}, {940.0f, 664.0f}),
                    sf::Color(241, 233, 211, 255), sf::Color(48, 38, 28), sf::Color(118, 102, 78));

    const sf::Color inkDark(22, 18, 14);
    const sf::Color inkMuted(78, 66, 52);
    const sf::Color inkRule(58, 48, 36);
    const sf::Color inkCrimson(138, 26, 22);

    UIWidgets::drawPanel(window_, sf::FloatRect({196.0f, 46.0f}, {148.0f, 44.0f}),
                         sf::Color(235, 226, 202), inkRule, 1.0f);
    sf::Text leftEar(serifFont, "LATE CITY EDITION\nWeather: Fair & Crisp", 11);
    leftEar.setFillColor(inkDark);
    leftEar.setLineSpacing(1.15f);
    leftEar.setPosition({205.0f, 51.0f});
    window_.draw(leftEar);

    UIWidgets::drawPanel(window_, sf::FloatRect({936.0f, 46.0f}, {148.0f, 44.0f}),
                         sf::Color(235, 226, 202), inkRule, 1.0f);
    sf::Text rightEar(serifFont, "PRICE: FIVE CENTS\nCity Hall Bureau", 11);
    rightEar.setFillColor(inkDark);
    rightEar.setLineSpacing(1.15f);
    rightEar.setPosition({948.0f, 51.0f});
    window_.draw(rightEar);

    UIWidgets::drawCenteredText(window_, "THE METROPOLITAN CHRONICLE", serifBold, 26, inkDark, 640.0f, 46.0f);
    UIWidgets::drawCenteredText(
        window_,
        "\"An Independent Broadsheet Devoted to Municipal Governance & Public Accountability\"",
        serifItalic, 11, inkMuted, 640.0f, 78.0f
    );

    UIWidgets::drawRule(window_, 196.0f, 100.0f, 888.0f, 2.0f, inkRule);
    UIWidgets::drawRule(window_, 196.0f, 104.0f, 888.0f, 1.0f, inkRule);

    const int totalPages = maxNewspaperPage() + 1;

    sf::Text volLeft(serifBold, "VOL. CXIV ... No. 42", 12);
    volLeft.setFillColor(inkDark);
    volLeft.setPosition({202.0f, 108.0f});
    window_.draw(volLeft);

    UIWidgets::drawCenteredText(
        window_,
        "CITY HALL, " + toUpperAscii(monthName(city_.currentMonth)) + "  --  TERM YEAR 1",
        serifBold, 12, inkDark, 640.0f, 108.0f
    );
    UIWidgets::drawRightText(
        window_,
        "PAGE " + to_string(newspaperPage_ + 1) + " OF " + to_string(totalPages),
        serifBold, 12, inkDark, 1080.0f, 108.0f
    );

    UIWidgets::drawRule(window_, 196.0f, 126.0f, 888.0f, 2.0f, inkRule);

    if (newsCache_.empty()) {
        UIWidgets::drawCenteredText(window_, "PRESS ROOM AWAITS INAUGURAL MAYORAL DIRECTIVES",
                                    serifBold, 22, inkDark, 640.0f, 290.0f);

        sf::Text emptyTxt(serifItalic,
                          "No official decrees have been signed into the municipal record yet this term.\n"
                          "Answer the Official Telephone on your desk to shape the front page.", 18);
        emptyTxt.setFillColor(inkMuted);
        emptyTxt.setLineSpacing(1.3f);
        const sf::FloatRect eb = emptyTxt.getLocalBounds();
        emptyTxt.setPosition({round(640.0f - eb.size.x * 0.5f - eb.position.x), 336.0f});
        window_.draw(emptyTxt);
    } else {
        const int startIdx = newspaperPage_ * kNewsPerPage;
        const int endIdx = min(static_cast<int>(newsCache_.size()), startIdx + kNewsPerPage);

        float curY = 138.0f;
        for (int i = startIdx; i < endIdx; ++i) {
            const NewsEntry& story = newsCache_[static_cast<size_t>(i)];
            // Negative event IDs (-20, -40, -60, -75) mark investigative heat rumors.
            const bool isRumor = (story.eventId < 0 && story.eventId != -99);

            if (isRumor) {
                drawDoubleFrame(window_, sf::FloatRect({198.0f, curY}, {884.0f, 150.0f}),
                                sf::Color(235, 224, 198, 255), inkCrimson, inkCrimson, 2.0f, 4.0f);
            }

            const float leftX = isRumor ? 216.0f : 202.0f;
            const float textW = isRumor ? 848.0f : 876.0f;

            const string kicker = isRumor
                ? ("INVESTIGATIVE DESK EXCLUSIVE   |   " + toUpperAscii(monthName(story.month)) + " REPORT")
                : ("MUNICIPAL BUREAU   |   " + toUpperAscii(monthName(story.month)) + " DISPATCH");
            sf::Text kickerTxt(serifBold, kicker, 12);
            kickerTxt.setFillColor(isRumor ? inkCrimson : inkMuted);
            kickerTxt.setPosition({leftX, curY + 8.0f});
            window_.draw(kickerTxt);

            string cleanHeadline = story.headline;
            const string tagPrefix = "[INVESTIGATIVE DESK] ";
            if (cleanHeadline.starts_with(tagPrefix)) {
                cleanHeadline = cleanHeadline.substr(tagPrefix.size());
            }

            sf::Text headTxt(serifBold, cleanHeadline, 20);
            headTxt.setFillColor(isRumor ? inkCrimson : inkDark);
            UIWidgets::fitTextToWidth(headTxt, textW, 14);
            headTxt.setPosition({leftX, curY + 26.0f});
            window_.draw(headTxt);

            const string wrappedBody = UIWidgets::wrapText("CITY HALL -- " + story.articleBody, serifFont, 16, textW);
            sf::Text bodyTxt(serifFont, wrappedBody, 16);
            bodyTxt.setFillColor(inkDark);
            bodyTxt.setLineSpacing(1.24f);
            bodyTxt.setPosition({leftX, curY + 60.0f});
            window_.draw(bodyTxt);

            const string ledgerLine = isRumor
                ? "Source: Confidential City Hall Ethics Watchdog  --  Unverified Subpoena & Audit Trail"
                : formatChoiceEffectSummary(story);
            sf::Text ledgerTxt(isRumor ? serifItalic : serifBold, ledgerLine, 13);
            ledgerTxt.setFillColor(isRumor ? inkCrimson : inkMuted);
            ledgerTxt.setPosition({leftX, curY + 124.0f});
            window_.draw(ledgerTxt);

            curY += 156.0f;
            if (i + 1 < endIdx) {
                UIWidgets::drawRule(window_, 196.0f, curY - 4.0f, 888.0f, 1.0f, sf::Color(138, 122, 96));
            }
        }
    }

    UIWidgets::drawRule(window_, 196.0f, 624.0f, 888.0f, 2.0f, inkRule);
    btnNewsPrev_.draw(window_, serifBold, 14);
    btnCloseNewspaper_.draw(window_, serifBold, 14);
    btnNewsNext_.draw(window_, serifBold, 14);
}

// Plots a dual-axis line chart on the Ending Screen:
// left Y-axis = Approval (0..100%), right Y-axis = City Treasury ($k, auto-scaled).
void Game::renderEndingChart(sf::FloatRect chartRect) {
    const sf::Font& serifFont = assets_.getSerifFont();
    const sf::Font& serifBold = assets_.getSerifBoldFont();

    const sf::Color inkDark(26, 20, 16);
    const sf::Color inkMuted(96, 82, 64);
    const sf::Color inkGrid(188, 174, 148);
    const sf::Color colApproval(24, 118, 54);
    const sf::Color colTreasury(28, 72, 138);

    UIWidgets::drawPanel(window_, chartRect,
                         sf::Color(235, 226, 202, 255), sf::Color(92, 74, 52), 1.5f);

    sf::Text chTitle(serifBold, "TERM PERFORMANCE CHART (M0 - M12)", 13);
    chTitle.setFillColor(inkDark);
    chTitle.setPosition({chartRect.position.x + 12.0f, chartRect.position.y + 6.0f});
    window_.draw(chTitle);

    sf::Text legApp(serifBold, "-- Approval %", 12);
    legApp.setFillColor(colApproval);
    legApp.setPosition({chartRect.position.x + 356.0f, chartRect.position.y + 7.0f});
    window_.draw(legApp);

    sf::Text legTre(serifBold, "-- Treasury ($k)", 12);
    legTre.setFillColor(colTreasury);
    legTre.setPosition({chartRect.position.x + 468.0f, chartRect.position.y + 7.0f});
    window_.draw(legTre);

    const float plotL = chartRect.position.x + 48.0f;
    const float plotR = chartRect.position.x + chartRect.size.x - 52.0f;
    const float plotT = chartRect.position.y + 32.0f;
    const float plotB = chartRect.position.y + chartRect.size.y - 24.0f;
    const float plotW = plotR - plotL;
    const float plotH = plotB - plotT;

    int minRes = 0;
    int maxRes = 200000;
    for (const HistoryPoint& pt : historyCache_) {
        minRes = min(minRes, pt.cityReserves);
        maxRes = max(maxRes, pt.cityReserves);
    }
    if (maxRes <= minRes) {
        maxRes = minRes + 100000;
    }

    for (int g = 0; g <= 2; ++g) {
        const float frac = static_cast<float>(g) * 0.5f;
        const float y = round(plotB - frac * plotH);
        UIWidgets::drawRule(window_, plotL, y, plotW, (g == 0) ? 1.5f : 1.0f, (g == 0) ? inkDark : inkGrid);

        UIWidgets::drawRightText(window_, to_string(g * 50) + "%", serifFont, 10,
                                 colApproval, plotL - 6.0f, round(y - 6.0f));

        const int resVal = minRes + static_cast<int>(round(frac * static_cast<float>(maxRes - minRes)));
        const int resK = static_cast<int>(round(static_cast<double>(resVal) / 1000.0));
        sf::Text yRight(serifFont, formatShortK(resK), 10);
        yRight.setFillColor(colTreasury);
        yRight.setPosition({round(plotR + 6.0f), round(y - 6.0f)});
        window_.draw(yRight);
    }

    UIWidgets::drawRule(window_, plotL, plotT, 1.5f, plotH, inkDark);
    UIWidgets::drawRule(window_, plotR, plotT, 1.5f, plotH, inkDark);

    for (int m = 0; m <= Constants::MAX_MONTHS; ++m) {
        const float x = round(plotL + (static_cast<float>(m) / 12.0f) * plotW);
        UIWidgets::drawRule(window_, x, plotB, 1.0f, 4.0f, inkDark);
        UIWidgets::drawCenteredText(window_, (m == 0) ? "M0" : ("M" + to_string(m)),
                                    serifFont, 10, inkMuted, x, plotB + 5.0f);
    }

    if (historyCache_.empty()) {
        UIWidgets::drawCenteredText(window_, "Insufficient monthly data recorded.", serifFont, 13,
                                    inkMuted, plotL + plotW * 0.5f, round(plotT + plotH * 0.45f));
        return;
    }

    // Draw two offset LineStrips per series to give the lines a clean 2px weight.
    sf::VertexArray appLine1(sf::PrimitiveType::LineStrip);
    sf::VertexArray appLine2(sf::PrimitiveType::LineStrip);
    sf::VertexArray resLine1(sf::PrimitiveType::LineStrip);
    sf::VertexArray resLine2(sf::PrimitiveType::LineStrip);

    vector<sf::Vector2f> appDots;
    vector<sf::Vector2f> resDots;

    for (const HistoryPoint& pt : historyCache_) {
        const float clampedM = clamp(static_cast<float>(pt.monthIndex), 0.0f, 12.0f);
        const float x = plotL + (clampedM / 12.0f) * plotW;

        const float appFrac = clamp(static_cast<float>(pt.popularity) / 100.0f, 0.0f, 1.0f);
        const float ay = plotB - appFrac * plotH;

        const float resFrac = clamp(
            static_cast<float>(pt.cityReserves - minRes) / static_cast<float>(maxRes - minRes),
            0.0f, 1.0f
        );
        const float ry = plotB - resFrac * plotH;

        appLine1.append(sf::Vertex{{x, ay}, colApproval});
        appLine2.append(sf::Vertex{{x, ay + 1.2f}, colApproval});
        resLine1.append(sf::Vertex{{x, ry}, colTreasury});
        resLine2.append(sf::Vertex{{x, ry + 1.2f}, colTreasury});

        appDots.emplace_back(x, ay);
        resDots.emplace_back(x, ry);
    }

    window_.draw(resLine1);
    window_.draw(resLine2);
    window_.draw(appLine1);
    window_.draw(appLine2);

    auto drawDots = [&](const vector<sf::Vector2f>& dots, sf::Color col) {
        for (const sf::Vector2f& p : dots) {
            sf::CircleShape dot(3.2f);
            dot.setFillColor(col);
            dot.setOutlineColor(sf::Color(241, 233, 211));
            dot.setOutlineThickness(1.0f);
            dot.setPosition({p.x - 3.2f, p.y - 3.2f});
            window_.draw(dot);
        }
    };
    drawDots(resDots, colTreasury);
    drawDots(appDots, colApproval);
}

void Game::renderEndingScreen() {
    const sf::Font& serifFont   = assets_.getSerifFont();
    const sf::Font& serifBold   = assets_.getSerifBoldFont();
    const sf::Font& serifItalic = assets_.getSerifItalicFont();
    const EndingInfo& info = endingInfo(ending_);

    drawBackdropDim(window_, 225);
    drawDoubleFrame(window_, sf::FloatRect({120.0f, 28.0f}, {1040.0f, 664.0f}),
                    sf::Color(241, 233, 211, 255), sf::Color(48, 38, 28), sf::Color(118, 102, 78));

    const sf::Color inkDark(22, 18, 14);
    const sf::Color inkMuted(78, 66, 52);
    const sf::Color inkRule(58, 48, 36);
    const sf::Color inkCrimson(142, 26, 22);
    const sf::Color inkGreen(26, 92, 44);

    UIWidgets::drawCenteredText(window_, "THE METROPOLITAN CHRONICLE", serifBold, 28, inkDark, 640.0f, 42.0f);

    UIWidgets::drawRule(window_, 148.0f, 82.0f, 984.0f, 2.0f, inkRule);
    UIWidgets::drawCenteredText(
        window_,
        "EXTRA! SPECIAL FINAL EDITION   |   END OF TERM REPORT   |   DOSSIER CODE: " + string(info.code),
        serifBold, 13, inkCrimson, 640.0f, 88.0f
    );
    UIWidgets::drawRule(window_, 148.0f, 108.0f, 984.0f, 2.0f, inkRule);

    UIWidgets::drawCenteredText(window_, info.title, serifBold, 26, inkDark, 640.0f, 118.0f, 980.0f);
    UIWidgets::drawRule(window_, 148.0f, 158.0f, 984.0f, 1.0f, inkRule);

    // Left Column Top (y=168..294): Lead Editorial Story + Optional Front-Page Wirephoto
    const string endingPhotoKey = "ending_" + toLowerAscii(info.code);
    const bool hasEndingPhoto = assets_.hasTextureFile(endingPhotoKey);
    const string leadStory = "CITY HALL -- " + string(info.epilogue);

    if (hasEndingPhoto) {
        sf::Text epilogueTxt(serifFont, UIWidgets::wrapText(leadStory, serifFont, 14, 396.0f), 14);
        epilogueTxt.setFillColor(inkDark);
        epilogueTxt.setLineSpacing(1.16f);
        epilogueTxt.setPosition({148.0f, 168.0f});
        window_.draw(epilogueTxt);

        const sf::FloatRect photoFrame({558.0f, 162.0f}, {184.0f, 122.0f});
        UIWidgets::drawPanel(window_, photoFrame, sf::Color(32, 28, 24), inkRule, 1.5f);
        UIWidgets::drawFittedSprite(window_, assets_.getTexture(endingPhotoKey), photoFrame, 2.0f);

        UIWidgets::drawCenteredText(window_, "CHRONICLE WIREPHOTO", serifItalic, 10, inkMuted,
                                    photoFrame.position.x + photoFrame.size.x * 0.5f, 285.0f);
    } else {
        sf::Text epilogueTxt(serifFont, UIWidgets::wrapText(leadStory, serifFont, 16, 596.0f), 16);
        epilogueTxt.setFillColor(inkDark);
        epilogueTxt.setLineSpacing(1.22f);
        epilogueTxt.setPosition({148.0f, 168.0f});
        window_.draw(epilogueTxt);
    }

    // Left Column Middle (y=298..468): 12-Month Performance Graph
    renderEndingChart(sf::FloatRect({148.0f, 298.0f}, {596.0f, 170.0f}));

    // Left Column Bottom (y=476..614): Key Chronicle Headlines
    sf::Text logHeader(serifBold, "CHRONICLE ARCHIVE: KEY HEADLINES OF THE TERM", 14);
    logHeader.setFillColor(inkCrimson);
    logHeader.setPosition({148.0f, 476.0f});
    window_.draw(logHeader);

    if (newsCache_.empty()) {
        sf::Text noNews(serifItalic, "No major municipal headlines were logged prior to term termination.", 14);
        noNews.setFillColor(inkMuted);
        noNews.setPosition({148.0f, 502.0f});
        window_.draw(noNews);
    } else {
        float hY = 500.0f;
        for (const NewsEntry& n : newsCache_) {
            ostringstream hLine;
            hLine << "[" << toUpperAscii(monthName(n.month)) << "]  " << n.headline;
            sf::Text hTxt(serifBold, UIWidgets::wrapText(hLine.str(), serifBold, 13, 592.0f), 13);
            hTxt.setFillColor(inkDark);
            const sf::FloatRect hb = hTxt.getLocalBounds();
            const float rowBottom = hY + hb.size.y + hb.position.y;
            if (rowBottom > 612.0f) {
                break;
            }
            hTxt.setPosition({148.0f, hY});
            window_.draw(hTxt);
            hY = rowBottom + 8.0f;
        }
    }

    // Right Column: Official Municipal Audit + Declassified Ethics Dossier
    UIWidgets::drawRule(window_, 758.0f, 168.0f, 1.5f, 444.0f, inkRule);

    UIWidgets::drawPanel(window_, sf::FloatRect({772.0f, 170.0f}, {360.0f, 440.0f}),
                         sf::Color(233, 223, 198, 255), inkRule, 1.5f);

    UIWidgets::drawCenteredText(window_, "OFFICIAL MUNICIPAL AUDIT", serifBold, 16, inkDark, 952.0f, 182.0f);
    UIWidgets::drawRule(window_, 788.0f, 208.0f, 328.0f, 1.0f, inkRule);

    auto drawAuditRow = [&](float y, const string& label, const string& val, sf::Color valCol) {
        sf::Text lTxt(serifFont, label, 15);
        lTxt.setFillColor(inkMuted);
        lTxt.setPosition({792.0f, y});
        window_.draw(lTxt);

        const sf::FloatRect lb = lTxt.getLocalBounds();
        const float maxValW = 320.0f - (lb.size.x + lb.position.x) - 14.0f;
        sf::Text vTxt(serifBold, val, 15);
        vTxt.setFillColor(valCol);
        UIWidgets::fitTextToWidth(vTxt, maxValW, 10);
        const sf::FloatRect vb = vTxt.getLocalBounds();
        vTxt.setPosition({round(1112.0f - vb.size.x - vb.position.x), y});
        window_.draw(vTxt);

        UIWidgets::drawRule(window_, 792.0f, y + 28.0f, 320.0f, 1.0f, sf::Color(186, 172, 146));
    };

    drawAuditRow(222.0f, "Administration:", formatMayorTitle(city_.mayorName), inkDark);
    drawAuditRow(262.0f, "Months in Office:",
                 to_string(endingMonthsSurvived_) + " of " + to_string(Constants::MAX_MONTHS), inkDark);
    drawAuditRow(302.0f, "Final Public Approval:",
                 to_string(city_.popularity) + "%",
                 city_.popularity >= Constants::POPULARITY_REELECTION_MIN ? inkGreen : inkCrimson);
    drawAuditRow(342.0f, "Final City Treasury:",
                 UIWidgets::formatCurrency(city_.cityReserves),
                 city_.cityReserves > 0 ? inkGreen : inkCrimson);
    drawAuditRow(382.0f, "Personal Retainer:",
                 UIWidgets::formatCurrency(city_.personalBalance), inkDark);

    drawDoubleFrame(window_, sf::FloatRect({788.0f, 430.0f}, {328.0f, 162.0f}),
                    sf::Color(242, 232, 210, 255), inkCrimson, inkCrimson, 2.0f, 4.0f);

    UIWidgets::drawCenteredText(window_, "DECLASSIFIED ETHICS DOSSIER", serifBold, 14, inkCrimson, 952.0f, 444.0f);
    UIWidgets::drawCenteredText(window_, "CORRUPTION HEAT: " + to_string(city_.corruptionHeat) + "%",
                                serifBold, 22,
                                city_.corruptionHeat >= Constants::HEAT_CORRUPT_ELECTION_MIN ? inkCrimson : inkGreen,
                                952.0f, 478.0f);

    string heatVerdict;
    if (city_.corruptionHeat >= Constants::HEAT_HOUSE_RAID_THRESHOLD) {
        heatVerdict = "Status: Federal Grand Jury Indictment Executed (Threshold: "
                    + to_string(Constants::HEAT_HOUSE_RAID_THRESHOLD) + "%)";
    } else if (city_.corruptionHeat >= Constants::HEAT_CRISIS_MUSIC_THRESHOLD) {
        heatVerdict = "Status: Active Federal Surveillance & Subpoenas";
    } else if (city_.corruptionHeat >= Constants::HEAT_CORRUPT_ELECTION_MIN) {
        heatVerdict = "Status: Patronage Machine Under Watchdog Scrutiny";
    } else {
        heatVerdict = "Status: Clean Public Integrity Record (< "
                    + to_string(Constants::HEAT_CORRUPT_ELECTION_MIN) + "% Heat)";
    }
    sf::Text verdictTxt(serifItalic, UIWidgets::wrapText(heatVerdict, serifItalic, 14, 296.0f), 14);
    verdictTxt.setFillColor(inkDark);
    verdictTxt.setPosition({804.0f, 522.0f});
    window_.draw(verdictTxt);

    UIWidgets::drawRule(window_, 148.0f, 622.0f, 984.0f, 2.0f, inkRule);
    btnEndingMenu_.draw(window_, serifBold, 14);
    btnEndingArchives_.draw(window_, serifBold, 14);
}

void Game::renderArchivesView() {
    const sf::Font& serifFont   = assets_.getSerifFont();
    const sf::Font& serifBold   = assets_.getSerifBoldFont();
    const sf::Font& serifItalic = assets_.getSerifItalicFont();

    drawBackdropDim(window_, 220);
    drawDoubleFrame(window_, sf::FloatRect({100.0f, 32.0f}, {1080.0f, 656.0f}),
                    sf::Color(241, 233, 211, 255), sf::Color(48, 38, 28), sf::Color(118, 102, 78));

    const sf::Color inkDark(22, 18, 14);
    const sf::Color inkMuted(78, 66, 52);
    const sf::Color inkRule(58, 48, 36);
    const sf::Color inkCrimson(138, 26, 22);

    UIWidgets::drawCenteredText(window_, "MUNICIPAL HALL OF ARCHIVES  --  HISTORICAL LEDGER",
                                serifBold, 25, inkDark, 640.0f, 52.0f);

    UIWidgets::drawRule(window_, 132.0f, 92.0f, 1016.0f, 2.0f, inkRule);
    UIWidgets::drawRule(window_, 132.0f, 96.0f, 1016.0f, 1.0f, inkRule);

    if (pastRunsCache_.empty()) {
        sf::Text emptyTxt(serifItalic,
                          "No completed administrations are currently recorded in the Municipal Ledger.\n"
                          "Complete a term to enter your administration into City Hall history.", 19);
        emptyTxt.setFillColor(inkMuted);
        emptyTxt.setLineSpacing(1.3f);
        const sf::FloatRect eb = emptyTxt.getLocalBounds();
        emptyTxt.setPosition({round(640.0f - eb.size.x * 0.5f - eb.position.x), 320.0f});
        window_.draw(emptyTxt);
    } else {
        const int startIdx = archivesPage_ * kRunsPerPage;
        const int endIdx = min(static_cast<int>(pastRunsCache_.size()), startIdx + kRunsPerPage);

        float curY = 112.0f;
        for (int i = startIdx; i < endIdx; ++i) {
            const RunRecord& r = pastRunsCache_[static_cast<size_t>(i)];

            UIWidgets::drawPanel(window_, sf::FloatRect({132.0f, curY}, {1016.0f, 76.0f}),
                                 sf::Color(234, 224, 198, 255), sf::Color(128, 110, 82), 1.0f);

            ostringstream line1;
            line1 << "Entry #" << r.runId << "  |  " << formatMayorTitle(r.mayorName)
                  << "  --  " << r.endingTitle;
            sf::Text t1(serifBold, line1.str(), 16);
            t1.setFillColor(inkCrimson);
            UIWidgets::fitTextToWidth(t1, 868.0f, 11);
            t1.setPosition({148.0f, curY + 11.0f});
            window_.draw(t1);

            ostringstream line2;
            line2 << "Term: " << r.monthsSurvived << "/12 Mo"
                  << "   |   Approval: " << r.finalPopularity << "%"
                  << "   |   Treasury: " << UIWidgets::formatCurrency(r.finalReserves)
                  << "   |   Personal: " << UIWidgets::formatCurrency(r.finalPersonal)
                  << "   |   Heat: " << r.finalHeat << "%"
                  << "   |   " << r.completedAt;
            sf::Text t2(serifFont, line2.str(), 14);
            t2.setFillColor(inkDark);
            UIWidgets::fitTextToWidth(t2, 984.0f, 11);
            t2.setPosition({148.0f, curY + 44.0f});
            window_.draw(t2);

            curY += 84.0f;
        }

        for (const auto& [runId, btn] : archiveDeleteButtons_) {
            btn.draw(window_, serifBold, 12);
        }
    }

    UIWidgets::drawRule(window_, 132.0f, 622.0f, 1016.0f, 2.0f, inkRule);
    btnArchivesPrev_.draw(window_, serifBold, 13);
    btnArchivesClear_.draw(window_, serifBold, 13);
    btnArchivesBack_.draw(window_, serifBold, 13);
    btnArchivesNext_.draw(window_, serifBold, 13);
}

void Game::renderStatusBanner() {
    const sf::Font& font = assets_.getSerifFont();
    const sf::Font& bold = assets_.getSerifBoldFont();

    if (!statusBanner_.empty()) {
        UIWidgets::drawPanel(window_, sf::FloatRect({12.0f, 692.0f}, {430.0f, 24.0f}),
                             sf::Color(55, 32, 18, 230), sf::Color(220, 165, 80), 1.0f);
        sf::Text txt(font, statusBanner_, 12);
        txt.setFillColor(sf::Color(255, 230, 185));
        txt.setPosition({20.0f, 696.0f});
        window_.draw(txt);
    }

    if (audio_.isMuted()) {
        const sf::FloatRect muteBox({1122.0f, 694.0f}, {146.0f, 22.0f});
        UIWidgets::drawPanel(window_, muteBox,
                             sf::Color(52, 22, 20, 235), sf::Color(218, 168, 86), 1.0f);
        const string muteLabel = (screen_ == ScreenState::MAIN_MENU)
            ? "AUDIO MUTED"
            : "AUDIO MUTED (M)";
        UIWidgets::drawCenteredText(window_, muteLabel, bold, 11,
                                    sf::Color(250, 234, 194), 1195.0f, 698.0f);
    }
}
