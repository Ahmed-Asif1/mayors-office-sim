// Draws the core screens: compact main menu, icon+number HUD, office desk with live crisis art,
// 3-icon visual tutorial, end-of-month popup, Phoenix Wright / Suzerain phone call, and status banners.
// Uses UI Sans-Serif for HUD/buttons/pills and Editorial Serif for titles, quotes, and newsprint.
#include "Game.hpp"
#include "Layout.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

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

// Draws the background (swapping to stormy crisis office automatically when under pressure),
// the active screen, floating popups, and banners, then flips the frame.
void Game::render() {
    const sf::Vector2u currentSize = window_.getSize();
    if (currentSize != lastWindowSize_ && currentSize.x > 0 && currentSize.y > 0) {
        applyLetterboxView(currentSize.x, currentSize.y);
        mouseWorldPos_ = window_.mapPixelToCoords(sf::Mouse::getPosition(window_), baseView_);
    }

    // Apply subtle damped screen shake on a temporary copy of baseView_ so input coords stay exact.
    sf::View renderView = baseView_;
    if (shakeTimer_ > 0.0f && shakeDuration_ > 0.0f) {
        const float ratio = shakeTimer_ / shakeDuration_;
        const float amp   = shakeMagnitude_ * ratio;
        const float ox    = sin(elapsedSeconds_ * 68.0f) * amp;
        const float oy    = cos(elapsedSeconds_ * 54.0f) * amp * 0.7f;
        renderView.setCenter({baseView_.getCenter().x + ox, baseView_.getCenter().y + oy});
    }
    window_.setView(renderView);

    window_.clear(sf::Color(14, 12, 10));

    const bool showCrisisBg = (screen_ != ScreenState::MAIN_MENU &&
                               screen_ != ScreenState::ARCHIVES_VIEW &&
                               city_.isCrisisState());
    const sf::Texture& bgTex = assets_.getTexture(showCrisisBg ? "office_bg_crisis" : "office_bg");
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

    // Restore clean letterbox view after drawing so mouse mapping never inherits shake.
    window_.setView(baseView_);
}

// Draws the compact centered title card with Save 1/2/3, Resume/New Game (or Play), and utility row.
void Game::renderMainMenu() {
    const sf::Font& uiFont      = assets_.getUiFont();
    const sf::Font& uiBold      = assets_.getUiBoldFont();
    const sf::Font& serifBold   = assets_.getSerifBoldFont();
    const sf::Font& serifItalic = assets_.getSerifItalicFont();

    drawBackdropDim(150);
    drawDoubleFrame(Layout::MENU_PANEL, COLOR_WOOD_DARK, COLOR_GOLD_EDGE, COLOR_BRONZE, 2.5f, 8.0f);

    // Top City Hall seal + Mayor portrait
    const sf::FloatRect portraitBox = assets_.hasTextureFile("city_hall_seal")
        ? Layout::MENU_PORTRAIT_RIGHT : Layout::MENU_PORTRAIT_CENTER;
    if (assets_.hasTextureFile("city_hall_seal")) {
        drawFittedSprite(window_, assets_.getTexture("city_hall_seal"), Layout::MENU_SEAL_BOX, 0.0f);
    }
    drawPanel(window_, portraitBox, sf::Color(35, 52, 78, 255), COLOR_GOLD_EDGE, 2.0f);
    drawFittedSprite(window_, assets_.getTexture("mayor"), portraitBox, 4.0f);

    // Editorial serif title & tagline
    drawCenteredText(window_, "THE MAYOR'S OFFICE", serifBold, 30, COLOR_GOLD_TEXT, 640.0f, 174.0f);
    drawCenteredText(window_, "Survive 12 months in City Hall. Balance votes, funds, and secrets.",
                     serifItalic, 14, sf::Color(208, 198, 178, 255), 640.0f, 212.0f);
    drawRule(window_, 326.0f, 238.0f, 628.0f, 1.0f, COLOR_BRONZE);

    // 3 clickable Save cards (Save 1, Save 2, Save 3)
    for (int i = 0; i < 3; ++i) {
        const size_t idx = static_cast<size_t>(i);
        const sf::FloatRect& card = slotCardBounds_[idx];
        const SaveSlotSummary& sum = slotSummaries_[idx];
        const bool selected = (selectedSlotId_ == i + 1);
        const bool hovered  = !showTutorial_ && card.contains(mouseWorldPos_);

        const sf::Color fill = selected ? COLOR_PAPER : (hovered ? sf::Color(50, 39, 30, 255) : COLOR_WOOD_BOX);
        const sf::Color edge = selected ? COLOR_RED : (hovered ? sf::Color(228, 190, 102, 255) : COLOR_BRONZE);
        const sf::Color head = selected ? COLOR_RED : COLOR_GOLD_TEXT;
        const sf::Color body = selected ? COLOR_INK : COLOR_LIGHT_TEXT;
        const sf::Color sub  = selected ? COLOR_INK_MUTED : sf::Color(168, 158, 142, 255);

        drawPanel(window_, card, fill, edge, selected ? 2.5f : 1.5f);
        drawText(window_, "Save " + to_string(i + 1), uiBold, 14, head, card.position.x + 12.0f, card.position.y + 8.0f);

        if (sum.occupied) {
            drawRightText(window_, "Mo " + to_string(sum.currentMonth) + "/" + to_string(Constants::MAX_MONTHS),
                          uiBold, 12, selected ? COLOR_GREEN : COLOR_HUD_GREEN,
                          card.position.x + card.size.x - 12.0f, card.position.y + 10.0f);
            drawText(window_, sanitizeMayorName(sum.mayorName),
                     uiBold, 14, body, card.position.x + 12.0f, card.position.y + 33.0f, card.size.x - 24.0f);
            drawText(window_, to_string(sum.popularity) + "%  ·  " + formatShortK(sum.cityReserves / 1000),
                     uiFont, 12, sub, card.position.x + 12.0f, card.position.y + 56.0f, card.size.x - 24.0f);
        } else {
            drawText(window_, "Empty", uiBold, 14, body, card.position.x + 12.0f, card.position.y + 34.0f);
            drawText(window_, selected ? "Ready to play" : "Click to choose",
                     uiFont, 12, sub, card.position.x + 12.0f, card.position.y + 56.0f);
        }
    }

    // Mayor name input box with blinking cursor
    drawPanel(window_, Layout::MENU_NAME_BOX, COLOR_PAPER, sf::Color(92, 74, 52, 255), 1.5f);
    const bool showCursor = !showTutorial_ && (static_cast<int>(elapsedSeconds_ * 2.0f) % 2 == 0);
    drawText(window_, "Mayor Name:  " + mayorNameInput_ + (showCursor ? "|" : ""),
             uiBold, 16, COLOR_INK,
             Layout::MENU_NAME_BOX.position.x + 16.0f, Layout::MENU_NAME_BOX.position.y + 11.0f, 340.0f);
    drawRightText(window_, "Type to edit", uiFont, 12, COLOR_INK_MUTED,
                  Layout::MENU_NAME_BOX.position.x + Layout::MENU_NAME_BOX.size.x - 14.0f,
                  Layout::MENU_NAME_BOX.position.y + 14.0f);

    // Primary action row: Occupied = Resume + New Game; Empty = Play
    const SaveSlotSummary& sel = slotSummaries_[static_cast<size_t>(selectedSlotId_ - 1)];
    if (sel.occupied) {
        btnContinue_.draw(window_, uiBold, 17);
        btnNewTerm_.draw(window_, uiBold, 15);
    } else {
        btnNewTerm_.draw(window_, uiBold, 18);
    }

    if (confirmOverwriteMenu_) {
        drawCenteredText(window_, "Click again to overwrite Save " + to_string(selectedSlotId_) + ".",
                         uiBold, 12, COLOR_HUD_AMBER, 640.0f, 474.0f);
    }

    drawRule(window_, 326.0f, 496.0f, 628.0f, 1.0f, COLOR_BRONZE);
    btnHowToPlay_.draw(window_, uiBold, 13);
    btnTogglePreview_.draw(window_, uiBold, 13);
    btnArchives_.draw(window_, uiBold, 13);
    btnExit_.draw(window_, uiBold, 13);

    const string footer = "F11 Fullscreen  ·  Endings Unlocked: "
                        + to_string(unlockedEndingsCache_.size()) + "/8";
    drawCenteredText(window_, footer, uiFont, 12,
                     sf::Color(186, 176, 158, 255), 640.0f, 590.0f);
}

// Draws the uncluttered icon + number top HUD bar with smoothly animated bars and rolling figures.
void Game::renderHud() {
    const sf::Font& uiFont = assets_.getUiFont();
    const sf::Font& uiBold = assets_.getUiBoldFont();

    drawPanel(window_, Layout::HUD_BAR, COLOR_WOOD_DARK, COLOR_GOLD_EDGE, 2.0f);

    const sf::Color hudLabelCol(204, 194, 174, 255);

    // 1. Mayor name & compact month counter
    drawPanel(window_, Layout::HUD_MAYOR_BOX, COLOR_WOOD_BOX, COLOR_BRONZE, 1.0f);
    drawText(window_, formatMayorTitle(city_.mayorName), uiBold, 15, COLOR_GOLD_TEXT, 32.0f, 20.0f, 184.0f);
    drawRightText(window_, "Save " + to_string(city_.slotId), uiFont, 11, hudLabelCol, 272.0f, 22.0f);
    const string calText = string(monthShortName(city_.currentMonth))
                         + " · Mo " + to_string(min(city_.currentMonth, Constants::MAX_MONTHS))
                         + "/" + to_string(Constants::MAX_MONTHS);
    drawText(window_, calText, uiFont, 13, COLOR_LIGHT_TEXT, 32.0f, 42.0f, 236.0f);

    // 2. Public approval (consistent top label, bottom progress bar)
    drawPanel(window_, Layout::HUD_APPROVAL_BOX, COLOR_WOOD_BOX, COLOR_BRONZE, 1.0f);
    drawFittedSprite(window_, assets_.getTexture("icon_approval"), sf::FloatRect({298.0f, 27.0f}, {28.0f, 28.0f}), 0.0f);
    const int shownPop = static_cast<int>(round(displayApproval_));
    const sf::Color appCol = city_.popularity >= Constants::POPULARITY_REELECTION_MIN ? COLOR_HUD_GREEN
                           : (city_.popularity >= 30 ? COLOR_HUD_AMBER : COLOR_HUD_RED);
    drawText(window_, "Approval", uiFont, 11, hudLabelCol, 334.0f, 20.0f);
    drawRightText(window_, to_string(shownPop) + "%", uiBold, 15, appCol, 542.0f, 18.0f);
    StatBar(Layout::HUD_APPROVAL_BAR, "", displayApproval_, static_cast<float>(Constants::MAX_POPULARITY))
        .draw(window_, uiFont);

    // 3. City treasury (consistent top label + net/mo, bottom balance)
    drawPanel(window_, Layout::HUD_TREASURY_BOX, COLOR_WOOD_BOX, COLOR_BRONZE, 1.0f);
    drawFittedSprite(window_, assets_.getTexture("icon_treasury"), sf::FloatRect({570.0f, 27.0f}, {28.0f, 28.0f}), 0.0f);
    const int shownRes = static_cast<int>(round(displayTreasury_));
    const int netMo = city_.getMonthlyNetBudget();
    drawText(window_, "Treasury", uiFont, 11, hudLabelCol, 606.0f, 20.0f);
    drawRightText(window_, formatShortCurrencyDelta(netMo) + "/mo", uiBold, 12,
                  netMo >= 0 ? COLOR_HUD_GREEN : COLOR_HUD_RED, 846.0f, 20.0f);
    drawText(window_, formatCurrency(shownRes), uiBold, 18,
             city_.cityReserves > Constants::CRISIS_TREASURY_THRESHOLD ? sf::Color(246, 240, 226, 255) : COLOR_HUD_RED,
             606.0f, 38.0f, 236.0f);

    // 4. Personal cash (consistent top label + flight target, bottom balance)
    drawPanel(window_, Layout::HUD_PERSONAL_BOX, COLOR_WOOD_BOX, COLOR_BRONZE, 1.0f);
    drawFittedSprite(window_, assets_.getTexture("icon_personal"), sf::FloatRect({874.0f, 27.0f}, {28.0f, 28.0f}), 0.0f);
    const int shownPers = static_cast<int>(round(displayPersonal_));
    drawText(window_, city_.canFlee() ? "Personal · Flight ready" : "Personal · $120k to flee",
             uiFont, 11, city_.canFlee() ? COLOR_HUD_AMBER : hudLabelCol, 910.0f, 20.0f, 184.0f);
    drawText(window_, formatCurrency(shownPers), uiBold, 18,
             city_.canFlee() ? sf::Color(248, 214, 104, 255) : sf::Color(246, 240, 226, 255),
             910.0f, 38.0f, 184.0f);

    btnHubHelp_.draw(window_, uiBold, 18);
    btnHubMenu_.draw(window_, uiBold, 14);

    renderFloatingPopups();
}

// Draws rising color-coded stat delta badges underneath the HUD boxes.
void Game::renderFloatingPopups() {
    if (popups_.empty()) {
        return;
    }
    const sf::Font& uiBold = assets_.getUiBoldFont();
    for (const FloatingPopup& p : popups_) {
        const float t = clamp(p.age / Constants::POPUP_LIFETIME_SECONDS, 0.0f, 1.0f);
        const float easeOut = 1.0f - (1.0f - t) * (1.0f - t);
        const float yPos = round(p.y + (1.0f - easeOut) * 28.0f); // Quick ease-out rise toward HUD edge
        const float fadeIn  = clamp(t / 0.08f, 0.0f, 1.0f);
        const float fadeOut = (t < 0.7f) ? 1.0f : (1.0f - (t - 0.7f) / 0.3f);
        const uint8_t alpha = static_cast<uint8_t>(clamp(fadeIn * fadeOut * 255.0f, 0.0f, 255.0f));

        sf::Text txt(uiBold, toSfString(p.text), 14);
        const sf::FloatRect tb = txt.getLocalBounds();
        const float boxW = tb.size.x + 38.0f;
        const float boxH = 26.0f;
        const sf::FloatRect box({round(p.x - boxW * 0.5f), yPos}, {round(boxW), boxH});

        drawPanel(window_, box,
                  sf::Color(24, 18, 14, alpha),
                  sf::Color(p.color.r, p.color.g, p.color.b, alpha), 1.5f);

        sf::Sprite icon(assets_.getTexture(p.iconKey));
        const sf::Vector2u isz = assets_.getTexture(p.iconKey).getSize();
        if (isz.x > 0 && isz.y > 0) {
            const float sc = 16.0f / static_cast<float>(max(isz.x, isz.y));
            icon.setScale({sc, sc});
            icon.setPosition({box.position.x + 7.0f, box.position.y + 5.0f});
            icon.setColor(sf::Color(255, 255, 255, alpha));
            window_.draw(icon);
        }

        txt.setFillColor(sf::Color(p.color.r, p.color.g, p.color.b, alpha));
        txt.setPosition({
            round(box.position.x + 28.0f),
            round(box.position.y + (boxH - tb.size.y) * 0.5f - tb.position.y)
        });
        window_.draw(txt);
    }
}

// Draws the office desk: HUD, ringing phone & newspaper, compact desk blotter (tax + rare actions),
// and uncluttered bottom bar (Bond & Flee only appear when unlocked!).
void Game::renderOfficeHub() {
    const sf::Font& uiFont = assets_.getUiFont();
    const sf::Font& uiBold = assets_.getUiBoldFont();

    renderHud();
    phoneHotspot_.draw(window_, assets_, elapsedSeconds_);
    newsHotspot_.draw(window_, assets_, elapsedSeconds_);

    const int totalCalls = targetEventsForCurrentQueue();
    const int remainingCalls = max(0, totalCalls - city_.eventsCompletedInMonth);
    const bool readyToAdvance = (remainingCalls == 0);

    // Compact center desk blotter (solid archival cream)
    drawPanel(window_, Layout::DESK_BLOTTER, COLOR_PAPER,
              readyToAdvance ? COLOR_GREEN : sf::Color(92, 74, 52, 255), readyToAdvance ? 2.5f : 1.5f);

    // 1. Short next-step cue
    string cueText;
    if (!readyToAdvance) {
        cueText = to_string(remainingCalls) + (remainingCalls == 1 ? " call waiting" : " calls waiting")
                + ": Answer Phone (P)";
    } else if (city_.currentMonth < Constants::MAX_MONTHS) {
        cueText = "All calls done: Set Tax or End " + string(monthName(city_.currentMonth));
    } else {
        cueText = "Final calls done: Head to Election Night";
    }
    drawText(window_, cueText, uiBold, 14, readyToAdvance ? COLOR_GREEN : COLOR_RED, 418.0f, 446.0f, 444.0f);
    drawRule(window_, 418.0f, 472.0f, 444.0f, 1.0f, sf::Color(178, 162, 134, 255));

    // 2. Sleek 5-notch Tax selector
    const int appMo = city_.getMonthlyTaxPopularityDelta();
    const int netMo = city_.getMonthlyNetBudget();
    drawText(window_, "Tax Rate: " + string(Constants::TAX_RATE_NAMES[city_.taxRateIndex]),
             uiBold, 13, COLOR_INK, 418.0f, 481.0f);
    const string taxImpact = formatShortCurrencyDelta(netMo) + "/mo  ·  "
                           + (appMo >= 0 ? "+" : "") + to_string(appMo) + "% Approval";
    drawRightText(window_, taxImpact, uiBold, 12, COLOR_INK_MUTED, 862.0f, 482.0f);

    for (size_t i = 0; i < Constants::NUM_TAX_RATES; ++i) {
        const sf::FloatRect& notchRect = taxNotchBounds_[i];
        const bool selected = (static_cast<size_t>(city_.taxRateIndex) == i);
        const bool hovered  = !showTutorial_ && !statementModal_ && notchRect.contains(mouseWorldPos_);

        const sf::Color fill = selected ? COLOR_RED : (hovered ? sf::Color(216, 202, 174, 255) : COLOR_PAPER_ALT);
        const sf::Color edge = selected ? sf::Color(68, 18, 16, 255) : sf::Color(128, 108, 78, 255);
        const sf::Color ink  = selected ? sf::Color(250, 244, 232, 255) : COLOR_INK;
        drawPanel(window_, notchRect, fill, edge, selected ? 2.0f : 1.0f);
        drawCenteredText(window_, Constants::TAX_RATE_SHORT_NAMES[i], uiBold, 11, ink,
                         notchRect.position.x + notchRect.size.x * 0.5f, notchRect.position.y + 9.0f, notchRect.size.x - 8.0f);
    }

    // 3. Rare Strategic Desk Action (3-month cooldown)
    drawRule(window_, 418.0f, 548.0f, 444.0f, 1.0f, sf::Color(178, 162, 134, 255));
    drawText(window_, "Desk Action", uiBold, 13, COLOR_INK, 418.0f, 555.0f);
    if (city_.canUseDeskAction()) {
        drawRightText(window_, "Ready (3-mo cooldown)", uiBold, 12, COLOR_GREEN, 862.0f, 556.0f);
    } else {
        const string cd = "Ready in " + to_string(city_.deskActionCooldown)
                        + (city_.deskActionCooldown == 1 ? " month" : " months");
        drawRightText(window_, cd, uiFont, 12, COLOR_INK_MUTED, 862.0f, 556.0f);
    }
    btnDeskRally_.draw(window_, uiBold, 13);
    btnDeskDeal_.draw(window_, uiBold, 13);

    // Bottom action bar: End Month always centered; Bond & Flee only appear when unlocked!
    if (city_.canIssueEmergencyBond()) {
        btnBond_.draw(window_, uiBold, 14);
    }
    btnAdvanceMonth_.draw(window_, uiBold, 16);
    if (city_.canFlee()) {
        btnFlee_.draw(window_, uiBold, 14);
    }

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
    const sf::Font& uiFont    = assets_.getUiFont();
    const sf::Font& uiBold    = assets_.getUiBoldFont();
    const sf::Font& serifBold = assets_.getSerifBoldFont();

    drawBackdropDim(195);
    drawDoubleFrame(Layout::STATEMENT_MODAL, COLOR_PAPER, COLOR_INK_RULE, sf::Color(136, 118, 90, 255));

    drawCenteredText(window_, string(monthName(st.settledMonth)) + " Summary",
                     serifBold, 24, COLOR_INK, 640.0f, 178.0f);
    drawCenteredText(window_, "Tax Rate: " + string(Constants::TAX_RATE_NAMES[st.taxRateIndex]),
                     uiFont, 13, COLOR_INK_MUTED, 640.0f, 212.0f);
    drawRule(window_, 394.0f, 236.0f, 492.0f, 2.0f, COLOR_INK_RULE);

    auto drawRow = [&](float y, const string& left, const string& right, sf::Color col, bool isBold = false) {
        drawText(window_, left, isBold ? uiBold : uiFont, 15, COLOR_INK, 402.0f, y);
        drawRightText(window_, right, uiBold, 15, col, 878.0f, y);
    };

    drawRow(252.0f, "Taxes Collected", formatCurrency(st.taxCollected, true), COLOR_GREEN);
    drawRow(284.0f, "Monthly City Upkeep", formatCurrency(-st.baseUpkeep, true), COLOR_RED);
    if (st.bondDebtService > 0) {
        drawRow(316.0f, "Emergency Bond Payment", formatCurrency(-st.bondDebtService, true), COLOR_RED);
    } else {
        drawRow(316.0f, "Bond Payment", "$0", COLOR_INK_MUTED);
    }

    drawRule(window_, 394.0f, 350.0f, 492.0f, 1.0f, sf::Color(168, 152, 124, 255));
    drawRow(362.0f, "Net Treasury Change", formatCurrency(st.netBudget, true),
            st.netBudget >= 0 ? COLOR_GREEN : COLOR_RED, true);

    const string popStr = (st.popularityDelta > 0 ? "+" : "") + to_string(st.popularityDelta) + "%";
    drawRow(396.0f, "Tax Approval Change", popStr,
            st.popularityDelta > 0 ? COLOR_GREEN : (st.popularityDelta < 0 ? COLOR_RED : COLOR_INK_MUTED), true);

    drawRule(window_, 394.0f, 430.0f, 492.0f, 2.0f, COLOR_INK_RULE);
    drawCenteredText(window_, "Treasury: " + formatCurrency(st.newReserves)
                              + "   ·   Approval: " + to_string(st.newPopularity) + "%",
                     uiBold, 15, COLOR_INK, 640.0f, 448.0f);

    btnCloseStatement_.draw(window_, uiBold, 15);
}

// Draws the ultra-simple 3-icon visual How to Play card (under 25 words total).
void Game::renderTutorialModal() {
    const sf::Font& uiFont    = assets_.getUiFont();
    const sf::Font& uiBold    = assets_.getUiBoldFont();
    const sf::Font& serifBold = assets_.getSerifBoldFont();

    drawBackdropDim(205);
    drawDoubleFrame(Layout::TUTORIAL_MODAL, COLOR_PAPER, COLOR_INK_RULE, sf::Color(136, 118, 90, 255));

    drawCenteredText(window_, "HOW TO PLAY", serifBold, 26, COLOR_INK, 640.0f, 158.0f);
    drawRule(window_, 266.0f, 198.0f, 748.0f, 2.0f, COLOR_INK_RULE);

    const float colXs[3] = { 266.0f, 522.0f, 778.0f };
    const float colW = 236.0f;
    const float colH = 264.0f;
    const float colY = 220.0f;

    // Column 1: Answer Calls
    drawPanel(window_, sf::FloatRect({colXs[0], colY}, {colW, colH}), COLOR_PAPER_ALT, sf::Color(156, 138, 110, 255), 1.5f);
    drawFittedSprite(window_, assets_.getTexture("phone_ringing"),
                     sf::FloatRect({colXs[0] + 48.0f, colY + 22.0f}, {140.0f, 114.0f}), 4.0f);
    drawCenteredText(window_, "Answer Calls", uiBold, 18, COLOR_RED, colXs[0] + colW * 0.5f, colY + 150.0f);
    drawCenteredWrappedText(window_, "Make choices for the city.", uiFont, 15, COLOR_INK,
                            colXs[0] + colW * 0.5f, colY + 188.0f, colW - 36.0f, 1.25f);

    // Column 2: Balance Stats
    drawPanel(window_, sf::FloatRect({colXs[1], colY}, {colW, colH}), COLOR_PAPER_ALT, sf::Color(156, 138, 110, 255), 1.5f);
    drawFittedSprite(window_, assets_.getTexture("icon_approval"),
                     sf::FloatRect({colXs[1] + 28.0f, colY + 52.0f}, {54.0f, 54.0f}), 2.0f);
    drawFittedSprite(window_, assets_.getTexture("icon_treasury"),
                     sf::FloatRect({colXs[1] + 91.0f, colY + 52.0f}, {54.0f, 54.0f}), 2.0f);
    drawFittedSprite(window_, assets_.getTexture("icon_personal"),
                     sf::FloatRect({colXs[1] + 154.0f, colY + 52.0f}, {54.0f, 54.0f}), 2.0f);
    drawCenteredText(window_, "Balance Stats", uiBold, 18, COLOR_RED, colXs[1] + colW * 0.5f, colY + 150.0f);
    drawCenteredWrappedText(window_, "Keep cash, approval, and secrets safe.", uiFont, 15, COLOR_INK,
                            colXs[1] + colW * 0.5f, colY + 188.0f, colW - 36.0f, 1.25f);

    // Column 3: Survive 12 Months
    drawPanel(window_, sf::FloatRect({colXs[2], colY}, {colW, colH}), COLOR_PAPER_ALT, sf::Color(156, 138, 110, 255), 1.5f);
    drawFittedSprite(window_, assets_.getTexture("newspaper_idle"),
                     sf::FloatRect({colXs[2] + 38.0f, colY + 26.0f}, {160.0f, 108.0f}), 4.0f);
    drawCenteredText(window_, "Survive 12 Months", uiBold, 18, COLOR_RED, colXs[2] + colW * 0.5f, colY + 150.0f);
    drawCenteredWrappedText(window_, "Win re-election or flee rich.", uiFont, 15, COLOR_INK,
                            colXs[2] + colW * 0.5f, colY + 188.0f, colW - 36.0f, 1.25f);

    btnCloseTutorial_.draw(window_, uiBold, 17);
}

// Draws the phone call dialogue with Phoenix Wright / Ren'Py portrait slide + nameplate,
// typewriter serif quote, live 15-second Urgent bar, Suzerain choice cards, and SIGNED stamp!
void Game::renderEventDialogue() {
    if (!currentEvent_) {
        return;
    }

    const sf::Font& uiFont    = assets_.getUiFont();
    const sf::Font& uiBold    = assets_.getUiBoldFont();
    const sf::Font& serifFont = assets_.getSerifFont();

    drawBackdropDim(195);
    drawDoubleFrame(Layout::DIALOGUE_PANEL, COLOR_WOOD_DARK,
                    currentEvent_->isUrgent ? COLOR_RED : COLOR_GOLD_EDGE, COLOR_BRONZE, 2.5f, 8.0f);

    // Timed Urgent Crisis Countdown Bar across the top of the call panel
    if (currentEvent_->isUrgent) {
        const float frac = clamp(urgentTimer_ / Constants::URGENT_CALL_SECONDS, 0.0f, 1.0f);
        const bool critical = (urgentTimer_ <= 5.0f);
        sf::Color fillCol = sf::Color(210, 152, 46, 255);
        if (critical) {
            const bool flash = (static_cast<int>(elapsedSeconds_ * 6.0f) % 2 == 0);
            fillCol = flash ? sf::Color(204, 40, 34, 255) : sf::Color(166, 28, 24, 255);
        } else if (frac < 0.5f) {
            fillCol = sf::Color(204, 104, 38, 255);
        }

        drawPanel(window_, Layout::DIALOGUE_URGENT_BAR, sf::Color(24, 16, 14, 255),
                  critical ? sf::Color(246, 128, 112, 255) : COLOR_RED, 1.5f);
        if (frac > 0.0f) {
            sf::RectangleShape barFill({(Layout::DIALOGUE_URGENT_BAR.size.x - 4.0f) * frac,
                                        Layout::DIALOGUE_URGENT_BAR.size.y - 4.0f});
            barFill.setPosition({Layout::DIALOGUE_URGENT_BAR.position.x + 2.0f,
                                 Layout::DIALOGUE_URGENT_BAR.position.y + 2.0f});
            barFill.setFillColor(fillCol);
            window_.draw(barFill);
        }

        drawFittedSprite(window_, assets_.getTexture("icon_heat"),
                         sf::FloatRect({Layout::DIALOGUE_URGENT_BAR.position.x + 8.0f,
                                        Layout::DIALOGUE_URGENT_BAR.position.y + 3.0f},
                                       {20.0f, 20.0f}), 0.0f);

        ostringstream oss;
        oss << "URGENT CALL  ·  " << fixed << setprecision(1) << urgentTimer_ << "s left";
        drawCenteredText(window_, oss.str(), uiBold, 13, sf::Color(255, 248, 236, 255),
                         640.0f, Layout::DIALOGUE_URGENT_BAR.position.y + 4.0f);
    }

    // Clean, grounded card entrance: whole portrait mount settles upward together (no floating/detaching box).
    const float settleT = clamp(dialogueOpenTimer_ / 0.16f, 0.0f, 1.0f);
    const float easeOut = 1.0f - (1.0f - settleT) * (1.0f - settleT);
    const float settleOffsetY = round((1.0f - easeOut) * 10.0f);

    sf::FloatRect photoMount    = Layout::DIALOGUE_PHOTO_MOUNT;
    sf::FloatRect portraitRect  = Layout::DIALOGUE_PORTRAIT;
    sf::FloatRect nameplateRect = Layout::DIALOGUE_NAMEPLATE;
    photoMount.position.y    += settleOffsetY;
    portraitRect.position.y  += settleOffsetY;
    nameplateRect.position.y += settleOffsetY;

    drawPanel(window_, photoMount, COLOR_PAPER, sf::Color(92, 74, 52, 255), 1.5f);
    drawPanel(window_, portraitRect, sf::Color(45, 71, 107, 255), sf::Color(72, 58, 42, 255), 1.5f);
    drawFittedSprite(window_, assets_.getTexture(currentEvent_->portraitKey), portraitRect, 2.0f);

    // Overlapping nameplate badge at the bottom of the portrait
    drawPanel(window_, nameplateRect, currentEvent_->isUrgent ? COLOR_RED : sf::Color(42, 32, 24, 255),
              COLOR_GOLD_EDGE, 1.5f);
    const bool isSpeaking = (!isTypewriterFinished() && !stampedChoiceIdx_);
    drawCenteredText(window_, currentEvent_->speakerName, uiBold, 15, sf::Color(252, 246, 232, 255),
                     nameplateRect.position.x + nameplateRect.size.x * 0.5f,
                     nameplateRect.position.y + 8.0f, nameplateRect.size.x - (isSpeaking ? 38.0f : 16.0f));

    // Subtle 3-bar audio level indicator on the right edge of the nameplate while the caller speaks
    if (isSpeaking) {
        const float baseX = nameplateRect.position.x + nameplateRect.size.x - 22.0f;
        const float baseY = nameplateRect.position.y + nameplateRect.size.y - 10.0f;
        for (int b = 0; b < 3; ++b) {
            const float wave = 0.5f + 0.5f * sin(elapsedSeconds_ * 14.0f + static_cast<float>(b) * 1.9f);
            const float barH = round(4.0f + wave * 9.0f);
            sf::RectangleShape bar({3.0f, barH});
            bar.setPosition({baseX + static_cast<float>(b) * 5.0f, baseY - barH});
            bar.setFillColor(COLOR_GOLD_TEXT);
            window_.draw(bar);
        }
    }

    // Right dialogue sheet with Editorial Serif typewriter reveal and clean blockquote layout
    drawPanel(window_, Layout::DIALOGUE_MEMO_SHEET, COLOR_PAPER, sf::Color(92, 74, 52, 255), 1.5f);
    string callHeader = string(monthName(city_.currentMonth))
                      + " · Call " + to_string(city_.eventsCompletedInMonth + 1)
                      + " of " + to_string(targetEventsForCurrentQueue());
    if (currentEvent_->requiredFlag && !currentEvent_->requiredFlag->empty()) {
        callHeader += " · Follow-up";
    }
    drawText(window_, callHeader, uiBold, 13, currentEvent_->isUrgent ? COLOR_RED : COLOR_INK_MUTED, 370.0f, 139.0f);
    btnDialoguePreview_.draw(window_, uiBold, 11);

    drawRule(window_, 370.0f, 168.0f, 790.0f, 1.5f, sf::Color(158, 140, 112, 255));

    // Consistent top-aligned editorial blockquote with subtle left accent rule (never floats awkwardly)
    const float quoteX = 386.0f;
    const float quoteY = 186.0f;
    sf::Text fullProbe(serifFont, wrappedDialogueText_, 23);
    fullProbe.setLineSpacing(1.38f);
    const float accentH = clamp(fullProbe.getLocalBounds().size.y + 10.0f, 36.0f, 142.0f);
    drawRule(window_, 370.0f, quoteY + 2.0f, 3.0f, accentH,
             currentEvent_->isUrgent ? COLOR_RED : COLOR_GOLD_EDGE);

    const size_t visibleChars = min(wrappedDialogueText_.getSize(), static_cast<size_t>(typewriterChars_));
    sf::Text quoteText(serifFont, wrappedDialogueText_.substring(0, visibleChars), 23);
    quoteText.setFillColor(COLOR_INK);
    quoteText.setLineSpacing(1.38f);
    quoteText.setPosition({quoteX, quoteY});
    window_.draw(quoteText);

    // Tidy memo footer bar separated by a hairline rule
    drawRule(window_, 370.0f, 342.0f, 790.0f, 1.0f, sf::Color(206, 192, 164, 255));
    const string bottomCue = !isTypewriterFinished()
        ? "Click or press Space to finish line"
        : ("Pick an option (1-" + to_string(max<size_t>(1, choiceCards_.size())) + ")");
    drawText(window_, bottomCue, uiFont, 12, COLOR_INK_MUTED, 370.0f, 351.0f);
    drawRightText(window_, "H: Toggle Blind Mode", uiFont, 12, COLOR_INK_MUTED, 1160.0f, 351.0f);

    // Suzerain-style choice cards
    for (const ChoiceCard& card : choiceCards_) {
        card.draw(window_, assets_, city_, hideChoiceEffects_);
    }

    // Red SIGNED rubber-stamp slam animation over the selected choice card
    if (stampedChoiceIdx_ && *stampedChoiceIdx_ < choiceCards_.size()) {
        const ChoiceCard& stampedCard = choiceCards_[*stampedChoiceIdx_];
        const sf::FloatRect& cardRect = stampedCard.bounds;
        drawPanel(window_, cardRect, sf::Color::Transparent, COLOR_RED, 2.5f);
        const bool hasPopGate = (stampedCard.choice.minPopularity > 0);
        const bool hasResGate = (stampedCard.choice.minReserves > 0);
        const sf::Texture& stampTex = assets_.getTexture("stamp_signed");
        const sf::Vector2u stSz = stampTex.getSize();
        if (stSz.x > 0 && stSz.y > 0) {
            const float slamT = clamp(stampTimer_ / 0.12f, 0.0f, 1.0f);
            const float easeOut = 1.0f - (1.0f - slamT) * (1.0f - slamT) * (1.0f - slamT);
            const float scaleFactor = 1.60f - 0.60f * easeOut;
            const float targetH = cardRect.size.y * 0.76f;
            const float baseScale = targetH / static_cast<float>(stSz.y);
            const float finalScale = baseScale * scaleFactor;

            sf::Sprite stamp(stampTex);
            stamp.setOrigin({static_cast<float>(stSz.x) * 0.5f, static_cast<float>(stSz.y) * 0.5f});
            stamp.setScale({finalScale, finalScale});
            stamp.setRotation(sf::degrees(-8.0f));
            const uint8_t stampAlpha = static_cast<uint8_t>(175 + static_cast<int>(80.0f * easeOut));
            stamp.setColor(sf::Color(255, 255, 255, stampAlpha));
            // Shift left when right-side requirement badges are present so they never overlap.
            const float stampOffsetX = (hasPopGate && hasResGate) ? 268.0f
                                     : ((hasPopGate || hasResGate) ? 224.0f : 132.0f);
            stamp.setPosition({
                round(cardRect.position.x + cardRect.size.x - stampOffsetX),
                round(cardRect.position.y + cardRect.size.y * 0.5f)
            });
            window_.draw(stamp);
        }
    }
}

void Game::renderStatusBanner() {
    const sf::Font& uiFont = assets_.getUiFont();
    const sf::Font& uiBold = assets_.getUiBoldFont();

    if (!statusBanner_.empty()) {
        drawPanel(window_, Layout::STATUS_BANNER, sf::Color(55, 32, 18, 255), sf::Color(220, 165, 80, 255), 1.0f);
        drawText(window_, statusBanner_, uiFont, 12, sf::Color(255, 230, 185, 255), 20.0f, 697.0f, 414.0f);
    }

    if (audio_.isMuted()) {
        drawPanel(window_, Layout::MUTE_BANNER, sf::Color(72, 24, 22, 255), COLOR_GOLD_EDGE, 1.0f);
        drawCenteredText(window_, (screen_ == ScreenState::MAIN_MENU) ? "Audio Muted" : "Audio Muted (M)",
                         uiBold, 11, sf::Color(252, 238, 204, 255), 1195.0f, 697.0f);
    } else if (screen_ == ScreenState::OFFICE_HUB && !showTutorial_ && !statementModal_) {
        drawPanel(window_, sf::FloatRect({1196.0f, 695.0f}, {72.0f, 20.0f}), COLOR_WOOD_DARK, COLOR_BRONZE, 1.0f);
        drawCenteredText(window_, "M: Mute", uiFont, 11, sf::Color(202, 192, 174, 255), 1232.0f, 697.0f);
    }
}
