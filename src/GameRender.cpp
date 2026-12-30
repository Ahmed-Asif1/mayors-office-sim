// Draws the core screens: slimmer main menu, editorial noir HUD ribbon, open mahogany desk
// with 4 tactile pixel-art props (phone, brass tax regulator, orders folder, newspaper),
// Executive Orders dossier, end-of-month summary, How to Play guide, and phone call dialogue.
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
    // Keep framebuffer alpha opaque (255) so Windows DWM never treats dimmed pixels as translucent.
    const sf::BlendMode opaqueDim(
        sf::BlendMode::Factor::SrcAlpha, sf::BlendMode::Factor::OneMinusSrcAlpha, sf::BlendMode::Equation::Add,
        sf::BlendMode::Factor::Zero, sf::BlendMode::Factor::One, sf::BlendMode::Equation::Add
    );
    window_.draw(overlay, sf::RenderStates(opaqueDim));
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
// the active screen, floating popups, and status banner, then flips the frame.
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

// Draws the slimmer centered walnut-and-brass title dossier so the office frames both sides.
void Game::renderMainMenu() {
    const sf::Font& uiFont      = assets_.getUiFont();
    const sf::Font& uiBold      = assets_.getUiBoldFont();
    const sf::Font& serifBold   = assets_.getSerifBoldFont();
    const sf::Font& serifItalic = assets_.getSerifItalicFont();

    const sf::FloatRect& panel = Layout::MENU_PANEL;
    const float centerX = panel.position.x + panel.size.x * 0.5f;
    const float innerL  = panel.position.x + 34.0f;
    const float innerW  = panel.size.x - 68.0f;

    drawBackdropDim(135);                                                              // Dim office behind menu (0..255)
    drawDoubleFrame(panel, COLOR_WOOD_DARK, COLOR_GOLD_EDGE, COLOR_BRONZE, 2.5f, 8.0f); // Outer/inner frame + thickness + inset

    // City Hall seal + Mayor portrait
    const sf::FloatRect portraitBox = assets_.hasTextureFile("city_hall_seal")
        ? Layout::MENU_PORTRAIT_RIGHT : Layout::MENU_PORTRAIT_CENTER;
    if (assets_.hasTextureFile("city_hall_seal")) {
        drawFittedSprite(window_, assets_.getTexture("city_hall_seal"), Layout::MENU_SEAL_BOX, 0.0f); // target, texture, box, padding
    }
    drawPanel(window_, portraitBox, sf::Color(45, 71, 107, 255), COLOR_GOLD_EDGE, 2.0f); // portrait bg, gold border, thickness
    drawFittedSprite(window_, assets_.getTexture("mayor"), portraitBox, 3.0f);           // 3px inner padding

    // Title and subtitle at top of menu
    drawCenteredText(window_, "THE MAYOR'S OFFICE", serifBold, 29, COLOR_GOLD_TEXT, centerX, 174.0f); // font, size, color, centerX, y
    drawCenteredText(window_, "Twelve months in City Hall. Every call leaves a paper trail.",
                     serifItalic, 14, sf::Color(208, 198, 178, 255), centerX, 212.0f, innerW);        // centerX, y, maxWidth
    drawRule(window_, innerL, 240.0f, innerW, 1.0f, COLOR_BRONZE);                                    // x, y, width, thickness, color

    // 3 compact Save ledger tabs
    for (int i = 0; i < 3; ++i) {
        const size_t idx = static_cast<size_t>(i);
        const sf::FloatRect& card = slotCardBounds_[idx];
        const SaveSlotSummary& summary = slotSummaries_[idx];
        const bool selected = (selectedSlotId_ == i + 1);
        const bool hovered  = !showTutorial_ && card.contains(mouseWorldPos_);

        const sf::Color fill = selected ? COLOR_PAPER : (hovered ? sf::Color(48, 38, 28, 255) : COLOR_WOOD_BOX);
        const sf::Color edge = selected ? COLOR_RED : (hovered ? sf::Color(228, 190, 102, 255) : COLOR_BRONZE);
        const sf::Color head = selected ? COLOR_RED : COLOR_GOLD_TEXT;
        const sf::Color body = selected ? COLOR_INK : COLOR_LIGHT_TEXT;
        const sf::Color sub  = selected ? COLOR_INK_MUTED : sf::Color(168, 158, 142, 255);

        drawPanel(window_, card, fill, edge, selected ? 2.5f : 1.0f);
        drawText(window_, "Slot " + to_string(i + 1), uiBold, 13, head, card.position.x + 11.0f, card.position.y + 8.0f);

        if (summary.occupied) {
            drawRightText(window_, "Mo " + to_string(summary.currentMonth) + "/" + to_string(Constants::MAX_MONTHS),
                          uiBold, 11, selected ? COLOR_GREEN : COLOR_HUD_GREEN,
                          card.position.x + card.size.x - 11.0f, card.position.y + 9.0f);
            drawText(window_, sanitizeMayorName(summary.mayorName),
                     uiBold, 14, body, card.position.x + 11.0f, card.position.y + 32.0f, card.size.x - 22.0f);
            drawText(window_, to_string(summary.popularity) + "%   " + formatShortK(summary.cityReserves / 1000),
                     uiFont, 12, sub, card.position.x + 11.0f, card.position.y + 55.0f, card.size.x - 22.0f);
        } else {
            drawText(window_, "Empty", uiBold, 14, body, card.position.x + 11.0f, card.position.y + 33.0f);
            drawText(window_, selected ? "Ready to start" : "Click to select",
                     uiFont, 12, sub, card.position.x + 11.0f, card.position.y + 55.0f);
        }
    }

    // Mayor name input box with blinking cursor
    drawPanel(window_, Layout::MENU_NAME_BOX, COLOR_PAPER, sf::Color(92, 74, 52, 255), 1.5f);
    const bool showCursor = !showTutorial_ && (static_cast<int>(elapsedSeconds_ * 2.0f) % 2 == 0);
    drawText(window_, "Mayor:  " + mayorNameInput_ + (showCursor ? "|" : ""),
             uiBold, 16, COLOR_INK,
             Layout::MENU_NAME_BOX.position.x + 16.0f, Layout::MENU_NAME_BOX.position.y + 11.0f, 360.0f);
    drawRightText(window_, "Type name", uiFont, 12, COLOR_INK_MUTED,
                  Layout::MENU_NAME_BOX.position.x + Layout::MENU_NAME_BOX.size.x - 14.0f,
                  Layout::MENU_NAME_BOX.position.y + 14.0f);

    // Primary action row
    const SaveSlotSummary& sel = slotSummaries_[static_cast<size_t>(selectedSlotId_ - 1)];
    if (sel.occupied) {
        btnContinue_.draw(window_, uiBold, 17);
        btnNewTerm_.draw(window_, uiBold, 15);
    } else {
        btnNewTerm_.draw(window_, uiBold, 18);
    }

    if (confirmOverwriteMenu_) {
        drawCenteredText(window_, "Click again to overwrite Slot " + to_string(selectedSlotId_) + ".",
                         uiBold, 12, COLOR_HUD_AMBER, centerX, 475.0f);
    }

    drawRule(window_, innerL, 498.0f, innerW, 1.0f, COLOR_BRONZE);
    btnHowToPlay_.draw(window_, uiBold, 13);
    btnTogglePreview_.draw(window_, uiBold, 13);
    btnArchives_.draw(window_, uiBold, 13);
    btnExit_.draw(window_, uiBold, 13);

    const string footer = "F11 Fullscreen     |     Endings Unlocked: "
                        + to_string(unlockedEndingsCache_.size()) + " / 8";
    drawCenteredText(window_, footer, uiFont, 12,
                     sf::Color(186, 176, 158, 255), centerX, 588.0f);
}

// Draws the seamless Editorial Noir top HUD ribbon (no nested boxes, hairline dividers, 55% win tick).
void Game::renderHud() {
    const sf::Font& uiFont = assets_.getUiFont();
    const sf::Font& uiBold = assets_.getUiBoldFont();

    // Full-width walnut strip with a single antique-brass bottom trim
    sf::RectangleShape barBg(Layout::HUD_BAR.size);
    barBg.setPosition(Layout::HUD_BAR.position);
    barBg.setFillColor(sf::Color(22, 17, 13, 250));
    window_.draw(barBg);
    drawRule(window_, 0.0f, Layout::HUD_BAR.size.y - 2.0f, Layout::HUD_BAR.size.x, 2.0f, COLOR_GOLD_EDGE);

    const sf::Color labelCol(190, 178, 156, 255);
    const sf::Color divCol(88, 70, 44, 255);

    // 1. Month & Mayor Identity (far left of top HUD)
    const int shownMonth = min(city_.currentMonth, Constants::MAX_MONTHS);
    drawText(window_, toUpperAscii(monthName(city_.currentMonth)), uiBold, 15, COLOR_GOLD_TEXT, 18.0f, 10.0f, 144.0f); // font, size, color, x, y, maxW
    drawRightText(window_, "Mo " + to_string(shownMonth) + "/" + to_string(Constants::MAX_MONTHS),
                  uiFont, 12, labelCol, 244.0f, 12.0f);                                                                // font, size, color, rightX, y
    drawText(window_, formatMayorTitle(city_.mayorName), uiFont, 13, COLOR_LIGHT_TEXT, 18.0f, 34.0f, 166.0f);          // mayor name label
    drawRightText(window_, "Slot " + to_string(city_.slotId), uiFont, 11, sf::Color(156, 146, 128, 255), 244.0f, 36.0f);
    drawVerticalRule(window_, 254.0f, 12.0f, 36.0f, 1.0f, divCol);                                                     // x, y, height, thickness, color

    // 2. Public Approval with subtle 55% re-election goal tick
    drawFittedSprite(window_, assets_.getTexture("icon_approval"), sf::FloatRect({266.0f, 13.0f}, {32.0f, 32.0f}), 0.0f); // {x, y}, {w, h}, padding
    const int shownPop = static_cast<int>(round(displayApproval_));
    const sf::Color appCol = city_.popularity >= Constants::POPULARITY_REELECTION_MIN ? COLOR_HUD_GREEN
                           : (city_.popularity >= 30 ? COLOR_HUD_AMBER : COLOR_HUD_RED);
    drawText(window_, "Approval", uiFont, 12, labelCol, 306.0f, 11.0f);                // label at (306, 11)
    drawRightText(window_, to_string(shownPop) + "%", uiBold, 16, appCol, 510.0f, 9.0f); // percentage lined up to x=510
    StatBar(Layout::HUD_APPROVAL_BAR, "", displayApproval_,
            static_cast<float>(Constants::MAX_POPULARITY),
            static_cast<float>(Constants::POPULARITY_REELECTION_MIN))
        .draw(window_, uiFont);
    drawVerticalRule(window_, 528.0f, 12.0f, 36.0f, 1.0f, divCol);

    // 3. City Treasury + Monthly Net Forecast
    drawFittedSprite(window_, assets_.getTexture("icon_treasury"), sf::FloatRect({542.0f, 13.0f}, {32.0f, 32.0f}), 0.0f); // {x, y}, {w, h}, padding
    const int shownRes = static_cast<int>(round(displayTreasury_));
    const int netMo = city_.getMonthlyNetBudget();
    drawText(window_, "Treasury", uiFont, 12, labelCol, 582.0f, 11.0f);
    drawRightText(window_, formatShortCurrencyDelta(netMo) + "/mo", uiBold, 12,
                  netMo >= 0 ? COLOR_HUD_GREEN : COLOR_HUD_RED, 810.0f, 12.0f);        // green if surplus, red if deficit
    drawText(window_, formatCurrency(shownRes), uiBold, 18,
             city_.cityReserves > Constants::CRISIS_TREASURY_THRESHOLD ? sf::Color(246, 240, 226, 255) : COLOR_HUD_RED,
             582.0f, 30.0f, 228.0f);                                                   // x, y, maxWidth
    drawVerticalRule(window_, 824.0f, 12.0f, 36.0f, 1.0f, divCol);

    // 4. Personal Cash (clickable shortcut to Orders/Escape once $120k is reached)
    const bool modalOpen = showTutorial_ || statementModal_.has_value() || showOrdersModal_;
    const bool personalHovered = city_.canFlee() && !modalOpen && Layout::HUD_PERSONAL_BOX.contains(mouseWorldPos_);
    if (city_.canFlee()) {
        drawPanel(window_, Layout::HUD_PERSONAL_BOX,
                  personalHovered ? sf::Color(58, 42, 22, 255) : sf::Color(36, 27, 16, 210), // fill color (brighter on hover)
                  personalHovered ? sf::Color(246, 214, 118, 255) : COLOR_GOLD_EDGE,         // border color
                  personalHovered ? 1.5f : 1.0f);                                            // border thickness
    }
    drawFittedSprite(window_, assets_.getTexture("icon_personal"), sf::FloatRect({838.0f, 13.0f}, {32.0f, 32.0f}), 0.0f); // {x, y}, {w, h}, padding
    const int shownPers = static_cast<int>(round(displayPersonal_));
    drawText(window_, city_.canFlee() ? "Personal (Flee!)" : "Personal",
             uiFont, 12, city_.canFlee() ? COLOR_HUD_AMBER : labelCol, 876.0f, 11.0f, 132.0f); // font, size, color, x, y, maxW
    drawText(window_, formatCurrency(shownPers), uiBold, 18,
             city_.canFlee() ? sf::Color(248, 214, 104, 255) : sf::Color(246, 240, 226, 255),  // gold when flee unlocked, else white
             876.0f, 30.0f, 132.0f);                                                           // x, y, maxWidth
    drawVerticalRule(window_, 1018.0f, 12.0f, 36.0f, 1.0f, divCol);

    // Top-right HUD utility buttons (font size is the last argument)
    btnHubHelp_.draw(window_, uiBold, 16);       // '?' tutorial button
    btnHubMute_.draw(window_, uiBold, 12);       // Mute button
    btnHubFullscreen_.draw(window_, uiBold, 12); // Full / Window toggle
    btnHubMenu_.draw(window_, uiBold, 13);       // Back to Main Menu
}

// Draws helpful hover tooltips under Approval and Personal Cash HUD sections.
void Game::renderHudTooltips() {
    const sf::Font& uiBold = assets_.getUiBoldFont();
    if (Layout::HUD_APPROVAL_BOX.contains(mouseWorldPos_)) {
        const float tipW = 224.0f;                                                                      // tooltip box width
        const float tipX = round(Layout::HUD_APPROVAL_BOX.position.x + (Layout::HUD_APPROVAL_BOX.size.x - tipW) * 0.5f); // centered under Approval
        const sf::FloatRect tipRect({tipX, 64.0f}, {tipW, 26.0f});                                      // {x, y}, {w, h} just below 60px HUD
        drawPanel(window_, tipRect, COLOR_PAPER, COLOR_GOLD_EDGE, 1.5f);                                // cream fill, gold border, thickness
        drawCenteredText(window_, "55%+ needed on Election Night", uiBold, 12, COLOR_INK,               // text, font, size, color
                         tipX + tipW * 0.5f, tipRect.position.y + 5.0f, tipW - 14.0f);                  // centerX, y, maxWidth
    } else if (!city_.canFlee() && Layout::HUD_PERSONAL_BOX.contains(mouseWorldPos_)) {
        const float tipW = 278.0f;                                                                      // tooltip box width
        const float tipX = min(round(Layout::HUD_PERSONAL_BOX.position.x + (Layout::HUD_PERSONAL_BOX.size.x - tipW) * 0.5f),
                               1266.0f - tipW);                                                         // clamp so it stays inside right edge
        const sf::FloatRect tipRect({tipX, 64.0f}, {tipW, 26.0f});                                      // {x, y}, {w, h} just below 60px HUD
        drawPanel(window_, tipRect, COLOR_PAPER, COLOR_GOLD_EDGE, 1.5f);                                // cream fill, gold border, thickness
        drawCenteredText(window_, "Reach $120k to unlock Midnight Charter", uiBold, 12, COLOR_INK,      // text, font, size, color
                         tipX + tipW * 0.5f, tipRect.position.y + 5.0f, tipW - 14.0f);                  // centerX, y, maxWidth
    }
}

// Draws rising color-coded stat delta badges underneath the HUD ribbon.
void Game::renderFloatingPopups() {
    if (popups_.empty()) {
        return;
    }
    const sf::Font& uiBold = assets_.getUiBoldFont();
    for (const FloatingPopup& p : popups_) {
        const float t = clamp(p.age / Constants::POPUP_LIFETIME_SECONDS, 0.0f, 1.0f);
        const float easeOut = 1.0f - (1.0f - t) * (1.0f - t);
        const float yPos = round(p.y + (1.0f - easeOut) * 26.0f);
        const float fadeIn  = clamp(t / 0.08f, 0.0f, 1.0f);
        const float fadeOut = (t < 0.7f) ? 1.0f : (1.0f - (t - 0.7f) / 0.3f);
        const uint8_t alpha = static_cast<uint8_t>(clamp(fadeIn * fadeOut * 255.0f, 0.0f, 255.0f));

        sf::Text txt = makeCrispText(uiBold, p.text, 14, sf::Color(p.color.r, p.color.g, p.color.b, alpha));
        const sf::FloatRect textBounds = txt.getLocalBounds();
        const sf::Vector2f textScale   = txt.getScale();
        const float boxW = textBounds.size.x * textScale.x + 38.0f;
        const float boxH = 26.0f;
        const sf::FloatRect box({round(p.x - boxW * 0.5f), yPos}, {round(boxW), boxH});

        drawPanel(window_, box,
                  sf::Color(24, 18, 14, alpha),
                  sf::Color(p.color.r, p.color.g, p.color.b, alpha), 1.5f);

        sf::Sprite icon(assets_.getTexture(p.iconKey));
        const sf::Vector2u iconSize = assets_.getTexture(p.iconKey).getSize();
        if (iconSize.x > 0 && iconSize.y > 0) {
            const float iconScale = 16.0f / static_cast<float>(max(iconSize.x, iconSize.y));
            icon.setScale({iconScale, iconScale});
            icon.setPosition({box.position.x + 7.0f, box.position.y + 5.0f});
            icon.setColor(sf::Color(255, 255, 255, alpha));
            window_.draw(icon);
        }

        txt.setPosition({
            round(box.position.x + 28.0f),
            round(box.position.y + (boxH - textBounds.size.y * textScale.y) * 0.5f - textBounds.position.y * textScale.y)
        });
        window_.draw(txt);
    }
}

// Draws a brief archival newsprint strip across the upper desk right after a choice or unlock.
void Game::renderDeskToast() {
    if (toastTimer_ <= 0.0f || toastText_.empty() ||
        showTutorial_ || statementModal_ || showOrdersModal_) {
        return;
    }

    const sf::Font& uiFont    = assets_.getUiFont();
    const sf::Font& uiBold    = assets_.getUiBoldFont();
    const sf::Font& serifBold = assets_.getSerifBoldFont();

    const float elapsed = toastDuration_ - toastTimer_;
    const float fadeIn  = clamp(elapsed / 0.16f, 0.0f, 1.0f);
    const float fadeOut = clamp(toastTimer_ / 0.45f, 0.0f, 1.0f);
    const float alphaF  = min(fadeIn, fadeOut);
    const uint8_t a     = static_cast<uint8_t>(clamp(alphaF * 255.0f, 0.0f, 255.0f));
    const float slideY  = round((1.0f - fadeIn) * -8.0f);

    sf::FloatRect bar = Layout::DESK_TOAST;
    bar.position.y += slideY;
    const bool hovered = bar.contains(mouseWorldPos_);

    const sf::Color bgCol = toastUrgent_
        ? (hovered ? sf::Color(252, 240, 224, a) : sf::Color(246, 232, 214, a))
        : (hovered ? sf::Color(250, 244, 226, a) : sf::Color(242, 234, 214, a));
    const sf::Color edgeCol = hovered
        ? (toastUrgent_ ? sf::Color(186, 36, 30, a) : sf::Color(184, 148, 82, a))
        : (toastUrgent_ ? sf::Color(156, 30, 26, a) : sf::Color(148, 118, 66, a));
    drawPanel(window_, bar, bgCol, edgeCol, (toastUrgent_ || hovered) ? 2.0f : 1.5f);

    // Left ink/crimson tag badge
    const float tagW = 148.0f;
    const sf::FloatRect tagRect({bar.position.x + 6.0f, bar.position.y + 6.0f}, {tagW, bar.size.y - 12.0f});
    drawPanel(window_, tagRect,
              toastUrgent_ ? sf::Color(148, 30, 26, a) : sf::Color(36, 28, 22, a),
              sf::Color::Transparent, 0.0f);
    drawCenteredText(window_, toastTag_, uiBold, 11, sf::Color(250, 244, 230, a),
                     tagRect.position.x + tagW * 0.5f, tagRect.position.y + 6.0f, tagW - 10.0f);

    // Headline text beside the tag (leaving room on the right for the dismiss hint)
    const float dismissHintW = 114.0f;
    const float textX = tagRect.position.x + tagW + 14.0f;
    const float textW = bar.size.x - tagW - dismissHintW - 34.0f;
    const sf::Color inkCol = toastUrgent_ ? sf::Color(138, 26, 22, a) : sf::Color(24, 18, 14, a);
    drawText(window_, toastText_, serifBold, 14, inkCol, textX, bar.position.y + 10.0f, textW);

    const sf::Color hintCol = hovered
        ? sf::Color(inkCol.r, inkCol.g, inkCol.b, a)
        : sf::Color(COLOR_INK_MUTED.r, COLOR_INK_MUTED.g, COLOR_INK_MUTED.b, a);
    drawRightText(window_, "Click to dismiss  [x]", hovered ? uiBold : uiFont, 11, hintCol,
                  bar.position.x + bar.size.x - 14.0f, bar.position.y + 11.0f);
}

// Draws the tactile 1950s Brass Tax Regulator prop directly on the mahogany desk,
// with a smoothly sliding brass-and-crimson handle across the 5 recessed notches.
void Game::renderDeskTaxRegulator() {
    const sf::Font& uiBold = assets_.getUiBoldFont();
    const sf::FloatRect& box = Layout::DESK_TAX_PROP;
    const bool blocked = showTutorial_ || statementModal_.has_value() || showOrdersModal_;
    const int hoveredNotch = blocked ? -1 : hitTestTaxNotch(mouseWorldPos_);
    const bool hovered = (hoveredNotch >= 0);

    // Grounded contact shadow on the mahogany desk
    sf::CircleShape shadow(box.size.x * 0.45f, 32);
    shadow.setScale({1.0f, 0.20f});
    shadow.setFillColor(hovered ? sf::Color(235, 192, 92, 72) : sf::Color(8, 4, 2, 134));
    shadow.setPosition({box.position.x + box.size.x * 0.05f, box.position.y + box.size.y - 20.0f});
    window_.draw(shadow);

    // Draw the walnut-and-brass pixel-art tax regulator box
    const sf::Texture& tex = assets_.getTexture("desk_tax_plate");
    const sf::Vector2u texSize = tex.getSize();
    float drawX = box.position.x;
    float drawY = box.position.y;
    float drawW = box.size.x;
    float drawH = box.size.y;

    if (texSize.x > 0 && texSize.y > 0) {
        const float baseScale = min(box.size.x / static_cast<float>(texSize.x),
                                    box.size.y / static_cast<float>(texSize.y));
        const float scale = baseScale * (hovered ? 1.035f : 1.0f);
        drawW = static_cast<float>(texSize.x) * scale;
        drawH = static_cast<float>(texSize.y) * scale;
        const float hoverLiftY = hovered ? -3.0f : 0.0f;
        drawX = round(box.position.x + (box.size.x - drawW) * 0.5f);
        drawY = round(box.position.y + (box.size.y - drawH) * 0.5f + hoverLiftY);

        sf::Sprite sprite(tex);
        sprite.setScale({scale, scale});
        sprite.setPosition({drawX, drawY});
        window_.draw(sprite);
    }

    // The brass faceplate sits left of the 3D wooden side panel and tilts slightly down toward the right,
    // so normalized slot coordinates run u: 0.218..0.656 and v: 0.530..0.574 along the recessed groove.
    auto notchPoint = [&](float t) -> sf::Vector2f {
        const float frac = clamp(t / 4.0f, 0.0f, 1.0f);
        const float u = 0.218f + frac * 0.438f;
        const float v = 0.530f + frac * 0.044f;
        return {round(drawX + drawW * u), round(drawY + drawH * v)};
    };

    // Subtle brass hover highlight on the notch under the mouse cursor
    if (hovered && hoveredNotch != city_.taxRateIndex) {
        const sf::Vector2f hp = notchPoint(static_cast<float>(hoveredNotch));
        sf::CircleShape dot(5.0f);
        dot.setFillColor(sf::Color(246, 214, 120, 155));
        dot.setPosition({hp.x - 5.0f, hp.y - 5.0f});
        window_.draw(dot);
    }

    // Sliding brass-and-crimson mechanical lever knob inside the track
    const sf::Vector2f knobPos = notchPoint(displayTaxNotch_);
    sf::RectangleShape stemShadow({10.0f, 18.0f});
    stemShadow.setFillColor(sf::Color(12, 8, 6, 170));
    stemShadow.setPosition({knobPos.x - 4.0f, knobPos.y - 8.0f});
    window_.draw(stemShadow);

    drawPanel(window_, sf::FloatRect({knobPos.x - 5.0f, knobPos.y - 10.0f}, {10.0f, 18.0f}),
              sf::Color(214, 174, 88, 255), sf::Color(42, 28, 16, 255), 1.5f);
    drawPanel(window_, sf::FloatRect({knobPos.x - 8.0f, knobPos.y - 14.0f}, {16.0f, 9.0f}),
              COLOR_RED, sf::Color(248, 220, 140, 255), 1.5f);

    // Compact brass nameplate directly under the regulator (gently highlights once calls finish)
    const bool readyToReviewTax = !blocked && !hasPendingCalls();
    const int shownIdx = hovered ? hoveredNotch : city_.taxRateIndex;
    const int shownPopDelta = Constants::TAX_POPULARITY_DELTAS[shownIdx];
    const string popStr = (shownPopDelta > 0 ? "+" : "") + to_string(shownPopDelta) + "% Pop";
    const string plateLabel = "Tax: " + string(Constants::TAX_RATE_NAMES[shownIdx]) + " (" + popStr + ")";

    drawPanel(window_, Layout::DESK_TAX_PLATE,
              hovered ? sf::Color(54, 40, 28, 255) : sf::Color(24, 18, 14, 245),
              hovered ? sf::Color(228, 188, 96, 255)
                      : (readyToReviewTax ? COLOR_GOLD_EDGE : COLOR_BRONZE),
              hovered ? 1.8f : (readyToReviewTax ? 1.5f : 1.2f));
    drawCenteredText(window_, plateLabel, uiBold, 13,
                     (hovered || readyToReviewTax) ? COLOR_GOLD_TEXT : COLOR_LIGHT_TEXT,
                     Layout::DESK_TAX_PLATE.position.x + Layout::DESK_TAX_PLATE.size.x * 0.5f,
                     Layout::DESK_TAX_PLATE.position.y + 6.0f, Layout::DESK_TAX_PLATE.size.x - 14.0f);

    // Hover preview tooltip above the regulator showing exact monthly budget impact for that notch
    if (hovered) {
        const int previewNet = city_.previewMonthlyNetBudget(hoveredNotch);
        const string tip = string(Constants::TAX_RATE_NAMES[hoveredNotch])
                         + ": " + formatShortCurrencyDelta(previewNet) + "/mo  |  " + popStr;
        const float tipW = 228.0f;
        const sf::FloatRect tipRect(
            {round(box.position.x + (box.size.x - tipW) * 0.5f), round(box.position.y - 26.0f)},
            {tipW, 24.0f}
        );
        drawPanel(window_, tipRect, COLOR_PAPER, COLOR_GOLD_EDGE, 1.5f);
        drawCenteredText(window_, tip, uiBold, 12, COLOR_INK,
                         tipRect.position.x + tipW * 0.5f, tipRect.position.y + 4.0f, tipW - 14.0f);
    }
}

// Draws the open mahogany office desk: top HUD ribbon, 4 grounded pixel-art props
// (Phone, Brass Tax Regulator, Executive Orders Folder, Newspaper), and context-driven bottom bar.
void Game::renderOfficeHub() {
    const sf::Font& uiBold = assets_.getUiBoldFont();

    renderHud();

    // Four tactile pixel-art props across the mahogany desk, keeping the sunset/storm window open
    phoneHotspot_.draw(window_, assets_, elapsedSeconds_);
    renderDeskTaxRegulator();
    ordersHotspot_.draw(window_, assets_, elapsedSeconds_);
    newsHotspot_.draw(window_, assets_, elapsedSeconds_);

    const bool readyToAdvance = !hasPendingCalls();

    // Bottom desk lip: Bond & Flee (when unlocked) flanking the clickable End Month / Answer Phone button
    if (city_.canIssueEmergencyBond()) {
        btnBond_.draw(window_, uiBold, 13);
    }

    btnAdvanceMonth_.draw(window_, uiBold, readyToAdvance ? 16 : 14);

    if (city_.canFlee()) {
        btnFlee_.draw(window_, uiBold, 13);
    }

    renderDeskToast();
    // Draw floating stat popups after the desk toast so rising deltas always sit cleanly on top.
    renderFloatingPopups();

    if (showOrdersModal_) {
        renderOrdersModal();
    } else if (statementModal_) {
        renderMonthlyStatementModal();
    } else if (!showTutorial_) {
        renderHudTooltips();
    }
}

// Draws the Executive Orders manila dossier overlay (Public Rally, Backroom Deal, Emergency Bond, Midnight Charter).
void Game::renderOrdersModal() {
    const sf::Font& uiFont    = assets_.getUiFont();
    const sf::Font& uiBold    = assets_.getUiBoldFont();
    const sf::Font& serifBold = assets_.getSerifBoldFont();
    const sf::FloatRect& modal = Layout::ORDERS_MODAL;
    const float centerX = modal.position.x + modal.size.x * 0.5f;
    const float innerL  = modal.position.x + 36.0f;
    const float innerW  = modal.size.x - 72.0f;

    drawBackdropDim(195);
    drawDoubleFrame(modal, COLOR_PAPER, COLOR_INK_RULE, sf::Color(136, 118, 90, 255));

    drawCenteredText(window_, "EXECUTIVE ORDERS", serifBold, 24, COLOR_INK, centerX, modal.position.y + 18.0f);
    if (city_.canUseDeskAction()) {
        const string readyLine = "Desk actions ready (share a "
                               + to_string(Constants::DESK_ACTION_COOLDOWN_MONTHS) + "-month cooldown)";
        drawCenteredText(window_, readyLine, uiBold, 12, COLOR_GREEN, centerX, modal.position.y + 52.0f);
    } else {
        const string cd = "Desk actions on cooldown: ready in " + to_string(city_.deskActionCooldown)
                        + (city_.deskActionCooldown == 1 ? " month" : " months");
        drawCenteredText(window_, cd, uiBold, 12, COLOR_INK_MUTED, centerX, modal.position.y + 52.0f);
    }
    drawRule(window_, innerL, modal.position.y + 76.0f, innerW, 2.0f, COLOR_INK_RULE);

    const sf::Color goldInk(134, 84, 14, 255);

    // Card 1: Public Rally
    {
        const sf::FloatRect& c = Layout::ORDERS_CARD_RALLY;
        drawPanel(window_, c, COLOR_PAPER_ALT, sf::Color(156, 138, 110, 255), 1.2f);
        drawFittedSprite(window_, assets_.getTexture("icon_rally"),
                         sf::FloatRect({c.position.x + 16.0f, c.position.y + 16.0f}, {44.0f, 44.0f}), 0.0f);
        drawText(window_, "Public Rally", uiBold, 17, COLOR_INK, c.position.x + 70.0f, c.position.y + 18.0f);
        const string costPart = formatShortCurrencyDelta(-Constants::RALLY_COST) + " Treasury";
        const string gainPart = "+" + to_string(Constants::RALLY_POPULARITY_GAIN) + "% Approval";
        drawText(window_, costPart, uiBold, 12, COLOR_RED, c.position.x + 70.0f, c.position.y + 42.0f);
        drawText(window_, "|   " + gainPart, uiBold, 12, COLOR_GREEN, c.position.x + 168.0f, c.position.y + 42.0f);
        drawWrappedText(window_, "Address crowds on the City Hall steps to lift public approval before tough votes.",
                        uiFont, 13, COLOR_INK_MUTED, c.position.x + 18.0f, c.position.y + 70.0f, c.size.x - 36.0f, 1.24f);
        btnOrdersRally_.draw(window_, uiBold, 14);
    }

    // Card 2: Backroom Deal
    {
        const sf::FloatRect& c = Layout::ORDERS_CARD_DEAL;
        drawPanel(window_, c, COLOR_PAPER_ALT, sf::Color(156, 138, 110, 255), 1.2f);
        drawFittedSprite(window_, assets_.getTexture("icon_deal"),
                         sf::FloatRect({c.position.x + 16.0f, c.position.y + 16.0f}, {44.0f, 44.0f}), 0.0f);
        drawText(window_, "Backroom Deal", uiBold, 17, COLOR_RED, c.position.x + 70.0f, c.position.y + 18.0f);
        const string persPart = formatShortCurrencyDelta(Constants::DEAL_PERSONAL_GAIN) + " Personal";
        const string popPart  = to_string(Constants::DEAL_POPULARITY_PENALTY) + "% Approval";
        drawText(window_, persPart, uiBold, 12, goldInk, c.position.x + 70.0f, c.position.y + 42.0f);
        drawText(window_, "|   " + popPart, uiBold, 12, COLOR_RED, c.position.x + 170.0f, c.position.y + 42.0f);
        drawWrappedText(window_, "Take quiet contractor cash into your personal account. Draws hidden federal scrutiny.",
                        uiFont, 13, COLOR_INK_MUTED, c.position.x + 18.0f, c.position.y + 70.0f, c.size.x - 36.0f, 1.24f);
        btnOrdersDeal_.draw(window_, uiBold, 14);
    }

    drawRule(window_, innerL, 388.0f, innerW, 1.0f, sf::Color(178, 162, 134, 255));

    // Emergency Slot 1: Emergency Bond
    {
        const sf::FloatRect& c = Layout::ORDERS_EMERGENCY_BOND;
        drawPanel(window_, c, COLOR_PAPER_ALT, city_.canIssueEmergencyBond() ? COLOR_RED : sf::Color(172, 156, 130, 255),
                  city_.canIssueEmergencyBond() ? 1.8f : 1.0f);
        drawText(window_, "Emergency Bond", uiBold, 15, city_.canIssueEmergencyBond() ? COLOR_RED : COLOR_INK,
                 c.position.x + 16.0f, c.position.y + 12.0f);
        const string bondDesc = city_.bondIssued
            ? ("Already issued this term (" + formatShortCurrencyDelta(Constants::BOND_EXTRA_UPKEEP) + "/mo upkeep).")
            : (city_.canIssueEmergencyBond()
                ? (formatShortCurrencyDelta(Constants::BOND_CASH_INJECTION) + " Treasury ("
                   + to_string(Constants::BOND_POPULARITY_PENALTY) + "% Pop, "
                   + formatShortCurrencyDelta(Constants::BOND_EXTRA_UPKEEP) + "/mo).")
                : ("Unlocks if Treasury drops below " + formatCurrency(Constants::BOND_TRIGGER_THRESHOLD) + "."));
        drawText(window_, bondDesc, uiFont, 12, COLOR_INK_MUTED,
                 c.position.x + 16.0f, c.position.y + 36.0f, c.size.x - 32.0f);
        btnOrdersBond_.draw(window_, uiBold, 13);
    }

    // Emergency Slot 2: Midnight Charter (Flee Country)
    {
        const sf::FloatRect& c = Layout::ORDERS_EMERGENCY_FLEE;
        drawPanel(window_, c, COLOR_PAPER_ALT, city_.canFlee() ? COLOR_RED : sf::Color(172, 156, 130, 255),
                  city_.canFlee() ? 1.8f : 1.0f);
        drawText(window_, "Midnight Charter", uiBold, 15, city_.canFlee() ? COLOR_RED : COLOR_INK,
                 c.position.x + 16.0f, c.position.y + 12.0f);
        const string fleeDesc = city_.canFlee()
            ? "Charter fueled! Escape now if heat stays low."
            : ("Unlocks at " + formatShortK(Constants::FLEE_MIN_BALANCE / 1000) + " Personal ("
               + formatShortK(city_.personalBalance / 1000) + " saved).");
        drawText(window_, fleeDesc, uiFont, 12, COLOR_INK_MUTED,
                 c.position.x + 16.0f, c.position.y + 36.0f, c.size.x - 32.0f);
        btnOrdersFlee_.draw(window_, uiBold, 13);
    }

    btnCloseOrders_.draw(window_, uiBold, 14);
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
    const sf::FloatRect& modal = Layout::STATEMENT_MODAL;
    const float centerX = modal.position.x + modal.size.x * 0.5f;
    const float leftX   = modal.position.x + 38.0f;
    const float rightX  = modal.position.x + modal.size.x - 38.0f;
    const float ruleW   = rightX - leftX;

    drawBackdropDim(195);
    drawDoubleFrame(modal, COLOR_PAPER, COLOR_INK_RULE, sf::Color(136, 118, 90, 255));

    drawCenteredText(window_, string(monthName(st.settledMonth)) + " Ledger",
                     serifBold, 24, COLOR_INK, centerX, modal.position.y + 22.0f);
    drawCenteredText(window_, "Tax Rate: " + string(Constants::TAX_RATE_NAMES[st.taxRateIndex]),
                     uiFont, 13, COLOR_INK_MUTED, centerX, modal.position.y + 56.0f);
    drawRule(window_, leftX, modal.position.y + 82.0f, ruleW, 2.0f, COLOR_INK_RULE);

    auto drawRow = [&](float y, const string& left, const string& right, sf::Color col, bool isBold = false) {
        drawText(window_, left, isBold ? uiBold : uiFont, 15, COLOR_INK, leftX + 4.0f, y);
        drawRightText(window_, right, uiBold, 15, col, rightX - 4.0f, y);
    };

    const float baseY = modal.position.y + 98.0f;
    drawRow(baseY,          "Taxes Collected", formatCurrency(st.taxCollected, true), COLOR_GREEN);
    drawRow(baseY + 32.0f,  "Monthly City Upkeep", formatCurrency(-st.baseUpkeep, true), COLOR_RED);
    if (st.bondDebtService > 0) {
        drawRow(baseY + 64.0f, "Emergency Bond Payment", formatCurrency(-st.bondDebtService, true), COLOR_RED);
    } else {
        drawRow(baseY + 64.0f, "Bond Payment", "$0", COLOR_INK_MUTED);
    }

    drawRule(window_, leftX, baseY + 98.0f, ruleW, 1.0f, sf::Color(168, 152, 124, 255));
    drawRow(baseY + 110.0f, "Net Treasury Change", formatCurrency(st.netBudget, true),
            st.netBudget >= 0 ? COLOR_GREEN : COLOR_RED, true);

    const string popStr = (st.popularityDelta > 0 ? "+" : "") + to_string(st.popularityDelta) + "%";
    drawRow(baseY + 144.0f, "Tax Approval Change", popStr,
            st.popularityDelta > 0 ? COLOR_GREEN : (st.popularityDelta < 0 ? COLOR_RED : COLOR_INK_MUTED), true);

    drawRule(window_, leftX, baseY + 178.0f, ruleW, 2.0f, COLOR_INK_RULE);
    drawCenteredText(window_, "Treasury: " + formatCurrency(st.newReserves)
                              + "     |     Approval: " + to_string(st.newPopularity) + "%",
                     uiBold, 15, COLOR_INK, centerX, baseY + 196.0f);

    btnCloseStatement_.draw(window_, uiBold, 15);
}

// Draws the polished 1950s editorial How to Play dossier (kept on New Game and via '?').
void Game::renderTutorialModal() {
    const sf::Font& uiFont    = assets_.getUiFont();
    const sf::Font& uiBold    = assets_.getUiBoldFont();
    const sf::Font& serifBold = assets_.getSerifBoldFont();
    const sf::FloatRect& modal = Layout::TUTORIAL_MODAL;
    const float centerX = modal.position.x + modal.size.x * 0.5f;
    const float innerL  = modal.position.x + 38.0f;
    const float innerW  = modal.size.x - 76.0f;

    drawBackdropDim(205);
    drawDoubleFrame(modal, COLOR_PAPER, COLOR_INK_RULE, sf::Color(136, 118, 90, 255));

    drawCenteredText(window_, "MAYOR'S BRIEFING", serifBold, 26, COLOR_INK, centerX, modal.position.y + 22.0f);
    drawCenteredText(window_, "Three steps to survive twelve months in City Hall",
                     uiFont, 13, COLOR_INK_MUTED, centerX, modal.position.y + 56.0f);
    drawRule(window_, innerL, modal.position.y + 82.0f, innerW, 2.0f, COLOR_INK_RULE);

    const float colW = innerW / 3.0f;
    const float colTop = modal.position.y + 102.0f;

    // Subtle vertical ink rules between the 3 briefing steps (no heavy nested boxes)
    drawVerticalRule(window_, innerL + colW,        colTop + 10.0f, 262.0f, 1.0f, sf::Color(186, 170, 142, 255));
    drawVerticalRule(window_, innerL + colW * 2.0f, colTop + 10.0f, 262.0f, 1.0f, sf::Color(186, 170, 142, 255));

    // Step 1: Answer Calls
    const float c1X = innerL + colW * 0.5f;
    drawFittedSprite(window_, assets_.getTexture("phone_ringing"),
                     sf::FloatRect({c1X - 64.0f, colTop + 8.0f}, {128.0f, 108.0f}), 2.0f);
    drawCenteredText(window_, "1. Answer Calls", uiBold, 17, COLOR_RED, c1X, colTop + 132.0f);
    drawCenteredWrappedText(window_, "Take two calls each month and stamp a policy. Your choices echo in later months.",
                            uiFont, 14, COLOR_INK, c1X, colTop + 166.0f, colW - 34.0f, 1.28f);

    // Step 2: Run Your Desk
    const float c2X = innerL + colW * 1.5f;
    drawFittedSprite(window_, assets_.getTexture("desk_tax_plate"),
                     sf::FloatRect({c2X - 96.0f, colTop + 20.0f}, {92.0f, 78.0f}), 0.0f);
    drawFittedSprite(window_, assets_.getTexture("desk_folder_ready"),
                     sf::FloatRect({c2X + 4.0f, colTop + 14.0f}, {92.0f, 88.0f}), 0.0f);
    drawCenteredText(window_, "2. Run Your Desk", uiBold, 17, COLOR_RED, c2X, colTop + 132.0f);
    drawCenteredWrappedText(window_, "Slide the brass tax lever to balance cash and votes. Open Orders for rallies or deals.",
                            uiFont, 14, COLOR_INK, c2X, colTop + 166.0f, colW - 34.0f, 1.28f);

    // Step 3: Win or Escape
    const float c3X = innerL + colW * 2.5f;
    drawFittedSprite(window_, assets_.getTexture("newspaper_idle"),
                     sf::FloatRect({c3X - 70.0f, colTop + 14.0f}, {140.0f, 96.0f}), 2.0f);
    drawCenteredText(window_, "3. Survive 12 Months", uiBold, 17, COLOR_RED, c3X, colTop + 132.0f);
    drawCenteredWrappedText(window_, "Hit 55% approval for re-election, avoid bankruptcy, and read the paper for federal heat.",
                            uiFont, 14, COLOR_INK, c3X, colTop + 166.0f, colW - 34.0f, 1.28f);

    drawRule(window_, innerL, modal.position.y + 382.0f, innerW, 1.0f, sf::Color(186, 170, 142, 255));
    btnCloseTutorial_.draw(window_, uiBold, 16);
}

// Draws the phone call dialogue with caller portrait, memo sheet, choices, and SIGNED stamp.
void Game::renderEventDialogue() {
    if (!currentEvent_) {
        return;
    }

    drawBackdropDim(195);
    drawDoubleFrame(Layout::DIALOGUE_PANEL, COLOR_WOOD_DARK,
                    currentEvent_->isUrgent ? COLOR_RED : COLOR_GOLD_EDGE, COLOR_BRONZE, 2.5f, 8.0f);

    if (currentEvent_->isUrgent) {
        renderDialogueUrgentBar();
    }
    renderDialogueCallerPanel();
    renderDialogueMemoSheet();

    for (const ChoiceCard& card : choiceCards_) {
        card.draw(window_, assets_, city_, hideChoiceEffects_);
    }

    if (stampedChoiceIdx_ && *stampedChoiceIdx_ < choiceCards_.size()) {
        renderChoiceStampOverlay();
    }
}

// Draws the 15-second Urgent crisis countdown bar with a smooth pulse in the final 5 seconds.
void Game::renderDialogueUrgentBar() {
    const sf::Font& uiBold = assets_.getUiBoldFont();
    const float frac = clamp(urgentTimer_ / Constants::URGENT_CALL_SECONDS, 0.0f, 1.0f);
    const bool critical = (urgentTimer_ <= 5.0f);
    sf::Color fillCol(210, 152, 46, 255);
    if (critical) {
        const float pulse = 0.5f + 0.5f * sin(elapsedSeconds_ * 8.0f);
        fillCol = sf::Color(
            static_cast<uint8_t>(166.0f + pulse * 46.0f),
            static_cast<uint8_t>(26.0f + pulse * 18.0f),
            static_cast<uint8_t>(22.0f + pulse * 14.0f),
            255
        );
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
    oss << "URGENT CALL   |   " << fixed << setprecision(1) << urgentTimer_ << "s remaining";
    drawCenteredText(window_, oss.str(), uiBold, 13, sf::Color(255, 248, 236, 255),
                     640.0f, Layout::DIALOGUE_URGENT_BAR.position.y + 4.0f);
}

// Draws the left caller photo mount, portrait, nameplate, and speaking audio bars.
void Game::renderDialogueCallerPanel() {
    const sf::Font& uiBold = assets_.getUiBoldFont();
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

    drawPanel(window_, nameplateRect, currentEvent_->isUrgent ? COLOR_RED : sf::Color(42, 32, 24, 255),
              COLOR_GOLD_EDGE, 1.5f);
    const bool isSpeaking = (!isTypewriterFinished() && !stampedChoiceIdx_);
    drawCenteredText(window_, currentEvent_->speakerName, uiBold, 15, sf::Color(252, 246, 232, 255),
                     nameplateRect.position.x + nameplateRect.size.x * 0.5f,
                     nameplateRect.position.y + 8.0f, nameplateRect.size.x - (isSpeaking ? 38.0f : 16.0f));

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
}

// Draws the right memo sheet with call counter, follow-up tag, serif typewriter quote, and bottom cue.
void Game::renderDialogueMemoSheet() {
    const sf::Font& uiFont    = assets_.getUiFont();
    const sf::Font& uiBold    = assets_.getUiBoldFont();
    const sf::Font& serifFont = assets_.getSerifFont();
    const sf::FloatRect& memo = Layout::DIALOGUE_MEMO_SHEET;
    const float memoL = memo.position.x + 24.0f;
    const float memoW = memo.size.x - 48.0f;

    drawPanel(window_, memo, COLOR_PAPER, sf::Color(92, 74, 52, 255), 1.5f);
    const string callHeader = string(monthName(city_.currentMonth))
                            + "  |  Call " + to_string(city_.eventsCompletedInMonth + 1)
                            + " of " + to_string(targetEventsForCurrentQueue());
    drawText(window_, callHeader, uiBold, 13, currentEvent_->isUrgent ? COLOR_RED : COLOR_INK_MUTED,
             memoL, memo.position.y + 15.0f);

    if (currentEvent_->requiredFlag && !currentEvent_->requiredFlag->empty()) {
        const sf::Text headerProbe = makeCrispText(uiBold, callHeader, 13);
        const float headerW = (headerProbe.getLocalBounds().size.x + headerProbe.getLocalBounds().position.x)
                            * headerProbe.getScale().x;
        const sf::FloatRect tagRect({round(memoL + headerW + 14.0f), memo.position.y + 13.0f}, {86.0f, 20.0f});
        drawPanel(window_, tagRect, COLOR_RED, COLOR_GOLD_EDGE, 1.0f);
        drawCenteredText(window_, "FOLLOW-UP", uiBold, 10, sf::Color(250, 244, 230, 255),
                         tagRect.position.x + tagRect.size.x * 0.5f, tagRect.position.y + 4.0f);
    }
    btnDialoguePreview_.draw(window_, uiBold, 11);

    drawRule(window_, memoL, memo.position.y + 44.0f, memoW, 1.5f, sf::Color(158, 140, 112, 255));

    const float quoteX = memoL + 16.0f;
    const float quoteY = memo.position.y + 62.0f;
    sf::Text fullProbe(serifFont, wrappedDialogueText_, 46);
    fullProbe.setScale({0.5f, 0.5f});
    fullProbe.setLineSpacing(1.38f);
    const float accentH = clamp(fullProbe.getLocalBounds().size.y * 0.5f + 10.0f, 36.0f, 140.0f);
    drawVerticalRule(window_, memoL, quoteY + 2.0f, accentH, 3.0f,
                     currentEvent_->isUrgent ? COLOR_RED : COLOR_GOLD_EDGE);

    const size_t visibleChars = min(wrappedDialogueText_.getSize(), static_cast<size_t>(typewriterChars_));
    sf::Text quoteText(serifFont, wrappedDialogueText_.substring(0, visibleChars), 46);
    quoteText.setScale({0.5f, 0.5f});
    quoteText.setFillColor(COLOR_INK);
    quoteText.setLineSpacing(1.38f);
    quoteText.setPosition({quoteX, quoteY});
    window_.draw(quoteText);

    drawRule(window_, memoL, memo.position.y + memo.size.y - 36.0f, memoW, 1.0f, sf::Color(206, 192, 164, 255));
    const string bottomCue = !isTypewriterFinished()
        ? "Click or press Space to finish line"
        : ("Choose an order (keys 1-" + to_string(max<size_t>(1, choiceCards_.size())) + ", or Up/Down + Enter)");
    drawText(window_, bottomCue, uiFont, 12, COLOR_INK_MUTED, memoL, memo.position.y + memo.size.y - 26.0f);
}

// Draws the red SIGNED rubber-stamp slam animation cleanly to the left of any requirement pill.
void Game::renderChoiceStampOverlay() {
    const ChoiceCard& stampedCard = choiceCards_[*stampedChoiceIdx_];
    const sf::FloatRect& cardRect = stampedCard.bounds;
    drawPanel(window_, cardRect, sf::Color::Transparent, COLOR_RED, 2.5f);

    const sf::Texture& stampTex = assets_.getTexture("stamp_signed");
    const sf::Vector2u stampSize = stampTex.getSize();
    if (stampSize.x == 0 || stampSize.y == 0) {
        return;
    }

    const float slamT = clamp(stampTimer_ / 0.12f, 0.0f, 1.0f);
    const float stampEase = 1.0f - (1.0f - slamT) * (1.0f - slamT) * (1.0f - slamT);
    const float scaleFactor = 1.60f - 0.60f * stampEase;
    const float targetH = cardRect.size.y * 0.76f;
    const float baseScale = targetH / static_cast<float>(stampSize.y);
    const float finalScale = baseScale * scaleFactor;
    const float stampDrawW = static_cast<float>(stampSize.x) * baseScale;

    // Measure any right-side requirement pill so the SIGNED stamp sits cleanly to its left without overlapping it.
    const string gateLabel = buildChoiceGateLabel(stampedCard.choice, city_);

    float rightReserve = 18.0f;
    if (!gateLabel.empty()) {
        const sf::Text gateProbe = makeCrispText(assets_.getUiBoldFont(), gateLabel, 12);
        const float gateTextW = (gateProbe.getLocalBounds().size.x + gateProbe.getLocalBounds().position.x)
                              * gateProbe.getScale().x;
        rightReserve += (10.0f + gateTextW + 10.0f) + 18.0f;
    }
    const float stampOffsetX = min(cardRect.size.x - 100.0f, rightReserve + stampDrawW * 0.5f + 16.0f);

    sf::Sprite stamp(stampTex);
    stamp.setOrigin({static_cast<float>(stampSize.x) * 0.5f, static_cast<float>(stampSize.y) * 0.5f}); // rotate around center
    stamp.setScale({finalScale, finalScale});                                                          // shrinks 1.6x -> 1.0x on slam
    stamp.setRotation(sf::degrees(-8.0f));                                                             // slight tilted stamp angle
    const uint8_t stampAlpha = static_cast<uint8_t>(175 + static_cast<int>(80.0f * stampEase));        // fades in 175 -> 255
    stamp.setColor(sf::Color(255, 255, 255, stampAlpha));                                              // white tint keeps PNG colors
    stamp.setPosition({
        round(cardRect.position.x + cardRect.size.x - stampOffsetX),
        round(cardRect.position.y + cardRect.size.y * 0.5f)
    });
    window_.draw(stamp);
}

void Game::renderStatusBanner() {
    if (statusBanner_.empty()) {
        return;
    }
    const sf::Font& uiFont = assets_.getUiFont();
    drawPanel(window_, Layout::STATUS_BANNER, sf::Color(55, 32, 18, 255), sf::Color(220, 165, 80, 255), 1.0f);
    drawText(window_, statusBanner_, uiFont, 12, sf::Color(255, 230, 185, 255),
             Layout::STATUS_BANNER.position.x + 8.0f, Layout::STATUS_BANNER.position.y + 3.0f,
             Layout::STATUS_BANNER.size.x - 16.0f);
}
