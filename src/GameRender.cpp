// Draws the core screens: main menu, top HUD bar, office desk, end-of-month popup,
// phone call dialogue, and bottom status/mute banners.
// Uses shared colors and drawText/drawWrappedText helpers from UIWidgets.hpp
// and screen coordinates from Layout.hpp.
#include "Game.hpp"
#include "Layout.hpp"

#include <algorithm>
#include <cmath>

using namespace std;
using namespace UIWidgets;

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
