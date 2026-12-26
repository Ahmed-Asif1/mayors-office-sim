// Draws the full-screen paper overlays: the Newspaper, the Ending Screen + performance chart,
// and the Past Terms Archive. Uses shared colors and drawText/drawWrappedText from UIWidgets.hpp.
#include "Game.hpp"
#include "Layout.hpp"

#include <algorithm>
#include <cmath>
#include <sstream>

using namespace std;
using namespace UIWidgets;

// Draws color-coded stat impact items on a newspaper article with explicit pixel spacing.
static void drawNewsEffects(sf::RenderTarget& target, const NewsEntry& story,
                            const sf::Font& font, const sf::Font& bold, const sf::Font& italic,
                            float startX, float y) {
    float curX = startX;
    auto drawSeg = [&](const string& text, sf::Color col, const sf::Font& fnt, float gapAfter = 0.0f) {
        sf::Text seg = makeCrispText(fnt, text, 13, col);
        seg.setPosition({round(curX), round(y)});
        target.draw(seg);
        const sf::FloatRect segBounds = seg.getLocalBounds();
        curX += (segBounds.size.x + segBounds.position.x) * seg.getScale().x + gapAfter;
    };

    const sf::Color inkGold(124, 82, 18);
    drawSeg("Impact:", COLOR_INK_MUTED, bold, 10.0f);

    bool any = false;
    if (story.deltaPopularity != 0) {
        any = true;
        const bool pos = (story.deltaPopularity > 0);
        drawSeg(string("Approval ") + (pos ? "+" : "") + to_string(story.deltaPopularity) + "%",
                pos ? COLOR_GREEN : COLOR_RED, bold);
    }
    if (story.deltaReserves != 0) {
        if (any) { curX += 10.0f; drawSeg("|", COLOR_INK_MUTED, font, 10.0f); }
        any = true;
        drawSeg("Treasury " + formatCurrency(story.deltaReserves, true),
                story.deltaReserves > 0 ? COLOR_GREEN : COLOR_RED, bold);
    }
    if (story.deltaPersonal != 0) {
        if (any) { curX += 10.0f; drawSeg("|", COLOR_INK_MUTED, font, 10.0f); }
        any = true;
        drawSeg("Personal " + formatCurrency(story.deltaPersonal, true),
                story.deltaPersonal > 0 ? inkGold : COLOR_RED, bold);
    }
    if (!any) {
        drawSeg("No immediate money or approval change", COLOR_INK_MUTED, italic);
    }
}

// Returns an in-world editorial note + compact UI gameplay warning tag for each heat rumor tier.
static pair<const char*, const char*> rumorWarningNotes(int eventId) {
    switch (eventId) {
        case -20: return { "Editorial: Back-channel deals are drawing quiet hallway talk.", "Heat 20+  |  Rising Scrutiny" };
        case -40: return { "Editorial: Chronicle auditors have pulled City Hall's ledgers.", "Heat 40+  |  No Clean Win" };
        case -60: return { "Editorial: Federal agents are building a live case file.", "Heat 60+  |  Raid Risk" };
        case -75: return { "Editorial: Grand jury seated; feds now watch every charter runway.", "Heat 75+  |  Airport Watched" };
        default:  return { "Editorial: Investigators are watching City Hall closely.", "High Scrutiny" };
    }
}

// Draws the paginated Newspaper overlay using clean broadsheet rules (only Breaking Rumors get a crimson box).
void Game::renderNewspaperView() {
    const sf::Font& font   = assets_.getSerifFont();
    const sf::Font& bold   = assets_.getSerifBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();
    const sf::Font& uiBold = assets_.getUiBoldFont();

    drawBackdropDim(215);
    drawDoubleFrame(Layout::NEWSPAPER_SHEET, COLOR_PAPER, COLOR_INK_RULE, sf::Color(118, 102, 78));

    // Newspaper masthead (weather reacts to City Hall crisis state)
    const string weatherLine = city_.isCrisisState() ? "CITY EDITION\nWeather: Storm Watch" : "CITY EDITION\nWeather: Fair";
    drawPanel(window_, Layout::NEWSPAPER_EAR_LEFT, COLOR_PAPER_ALT, COLOR_INK_RULE, 1.0f);
    drawText(window_, weatherLine, font, 11, city_.isCrisisState() ? COLOR_RED : COLOR_INK,
             Layout::NEWSPAPER_EAR_LEFT.position.x + 10.0f, Layout::NEWSPAPER_EAR_LEFT.position.y + 5.0f);
    drawPanel(window_, Layout::NEWSPAPER_EAR_RIGHT, COLOR_PAPER_ALT, COLOR_INK_RULE, 1.0f);
    drawText(window_, "PRICE: 5 CENTS\nCity Hall Desk", font, 11, COLOR_INK,
             Layout::NEWSPAPER_EAR_RIGHT.position.x + 12.0f, Layout::NEWSPAPER_EAR_RIGHT.position.y + 5.0f);

    drawCenteredText(window_, "THE METROPOLITAN CHRONICLE", bold, 26, COLOR_INK, 640.0f, 44.0f);
    drawCenteredText(window_, "\"Your City's Daily News & Politics\"", italic, 11, COLOR_INK_MUTED, 640.0f, 76.0f);
    drawRule(window_, 196.0f, 98.0f, 888.0f, 2.0f, COLOR_INK_RULE);
    drawRule(window_, 196.0f, 102.0f, 888.0f, 1.0f, COLOR_INK_RULE);

    drawText(window_, "VOL. CXIV  No. " + to_string(41 + city_.currentMonth), bold, 12, COLOR_INK, 202.0f, 107.0f);
    drawCenteredText(window_, "CITY HALL  |  " + toUpperAscii(monthName(city_.currentMonth)) + "  |  YEAR 1",
                     bold, 12, COLOR_INK, 640.0f, 107.0f);
    drawRightText(window_, "PAGE " + to_string(newspaperPage_ + 1) + " OF " + to_string(maxNewspaperPage() + 1),
                  bold, 12, COLOR_INK, 1080.0f, 107.0f);
    drawRule(window_, 196.0f, 126.0f, 888.0f, 2.0f, COLOR_INK_RULE);

    if (newsCache_.empty()) {
        drawCenteredText(window_, "NO NEWS YET", bold, 22, COLOR_INK, 640.0f, 290.0f);
        drawCenteredText(window_, "No decisions have been printed yet this term.", italic, 18, COLOR_INK_MUTED, 640.0f, 336.0f);
        drawCenteredText(window_, "Pick up the phone on your desk to take your first call.", italic, 18, COLOR_INK_MUTED, 640.0f, 364.0f);
    } else {
        const int startIdx = newspaperPage_ * NEWS_PER_PAGE;
        const int endIdx = min(static_cast<int>(newsCache_.size()), startIdx + NEWS_PER_PAGE);

        // Count regular (non-rumor) stories so story numbers never skip over investigative boxes.
        int regularCount = 0;
        for (const NewsEntry& n : newsCache_) {
            if (n.eventId >= 0) ++regularCount;
        }
        int regularBeforePage = 0;
        for (int i = 0; i < startIdx; ++i) {
            if (newsCache_[static_cast<size_t>(i)].eventId >= 0) {
                ++regularBeforePage;
            }
        }
        int nextStoryNum = regularCount - regularBeforePage;

        float curY = 138.0f;
        for (int i = startIdx; i < endIdx; ++i) {
            const NewsEntry& story = newsCache_[static_cast<size_t>(i)];
            const bool isRumor = (story.eventId < 0);
            const sf::FloatRect cardRect({198.0f, curY}, {884.0f, 134.0f});

            // Only Breaking Rumor alerts get a framed crimson box; regular articles read like clean newsprint.
            const bool prevWasRumor = (i > startIdx) &&
                (newsCache_[static_cast<size_t>(i - 1)].eventId < 0);
            if (isRumor) {
                drawDoubleFrame(cardRect, COLOR_PAPER_ALT, COLOR_RED, COLOR_RED, 2.0f, 4.0f);
            } else if (i > startIdx && !prevWasRumor) {
                drawRule(window_, 204.0f, curY - 4.0f, 872.0f, 1.0f, sf::Color(178, 162, 136));
            }

            const float leftX  = isRumor ? 216.0f : 204.0f;
            const float rightX = isRumor ? 1064.0f : 1076.0f;
            const float textW  = rightX - leftX;
            const string monthUpper = toUpperAscii(monthName(story.month));

            drawText(window_, isRumor ? ("BREAKING RUMOR  |  " + monthUpper) : ("CITY NEWS  |  " + monthUpper),
                     bold, 12, isRumor ? COLOR_RED : COLOR_INK_MUTED, leftX, curY + 8.0f);
            drawRightText(window_, isRumor ? "INVESTIGATIVE DESK" : ("STORY #" + to_string(nextStoryNum--)),
                          bold, 11, isRumor ? COLOR_RED : COLOR_INK_MUTED, rightX, curY + 9.0f);

            const string headline = stripRumorPrefix(story.headline);

            drawText(window_, headline, bold, 21, isRumor ? COLOR_RED : COLOR_INK, leftX, curY + 25.0f, textW);
            drawRule(window_, leftX, curY + 53.0f, textW, 1.0f, isRumor ? COLOR_RED : sf::Color(196, 182, 156));
            drawWrappedText(window_, story.articleBody, font, 16, COLOR_INK, leftX, curY + 60.0f, textW, 1.24f);

            if (isRumor) {
                const auto [editorialNote, heatTag] = rumorWarningNotes(story.eventId);
                drawText(window_, editorialNote, italic, 13, COLOR_RED, leftX, curY + 106.0f, 610.0f);
                drawRightText(window_, heatTag, uiBold, 11, COLOR_RED, rightX, curY + 108.0f);
            } else {
                drawNewsEffects(window_, story, font, bold, italic, leftX, curY + 106.0f);
            }

            curY += 146.0f;
        }
    }

    // Live City Hall footer ledger
    drawRule(window_, 196.0f, 582.0f, 888.0f, 1.0f, sf::Color(168, 152, 124));
    const string ledger = "CITY HALL BRIEF:   Approval " + to_string(city_.popularity) + "%"
                        + "   |   Treasury " + formatCurrency(city_.cityReserves)
                        + "   |   Tax: " + string(Constants::TAX_RATE_NAMES[city_.taxRateIndex])
                        + "   |   Printed Stories: " + to_string(newsCache_.size());
    drawCenteredText(window_, ledger, bold, 12, COLOR_INK_MUTED, 640.0f, 594.0f, 860.0f);

    drawRule(window_, 196.0f, 624.0f, 888.0f, 2.0f, COLOR_INK_RULE);
    btnNewsPrev_.draw(window_, uiBold, 14);
    btnCloseNewspaper_.draw(window_, uiBold, 14);
    btnNewsNext_.draw(window_, uiBold, 14);
}

// Picks the broadsheet banner label and accent color for each ending.
static pair<const char*, sf::Color> endingBannerStyle(EndingType ending) {
    const sf::Color goldInk(128, 86, 20);
    switch (ending) {
        case EndingType::HONEST_REELECTION:  return { "ELECTION EXTRA   |   HONEST RE-ELECTION", COLOR_GREEN };
        case EndingType::CORRUPT_REELECTION: return { "ELECTION EXTRA   |   TAINTED RE-ELECTION", goldInk };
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
    const sf::Font& uiBold = assets_.getUiBoldFont();
    const EndingInfo& info = endingInfo(ending_);
    const auto [bannerLabel, accentCol] = endingBannerStyle(ending_);

    drawBackdropDim(225);
    drawDoubleFrame(Layout::ENDING_SHEET, COLOR_PAPER, COLOR_INK_RULE, sf::Color(118, 102, 78));

    // Newspaper masthead + optional New Trophy pill + outcome banner + oversized front-page headline
    drawCenteredText(window_, "THE METROPOLITAN CHRONICLE", bold, 26, COLOR_INK, 640.0f, 38.0f);
    if (newTrophyUnlocked_) {
        const sf::FloatRect trophyPill({942.0f, 40.0f}, {194.0f, 24.0f});
        drawPanel(window_, trophyPill, COLOR_WOOD_DARK, COLOR_GOLD_EDGE, 1.5f);
        drawFittedSprite(window_, assets_.getTexture("trophy_gold"),
                         sf::FloatRect({trophyPill.position.x + 6.0f, trophyPill.position.y + 3.0f}, {18.0f, 18.0f}), 0.0f);
        drawText(window_, "NEW TROPHY UNLOCKED", uiBold, 11, COLOR_GOLD_TEXT,
                 trophyPill.position.x + 28.0f, trophyPill.position.y + 5.0f, trophyPill.size.x - 34.0f);
    }

    drawPanel(window_, Layout::ENDING_BANNER, accentCol, COLOR_INK_RULE, 1.5f);
    drawCenteredText(window_, bannerLabel, bold, 13, sf::Color(248, 242, 226), 640.0f, 79.0f, 960.0f);

    drawCenteredText(window_, info.title, bold, 30, accentCol, 640.0f, 108.0f, Layout::ENDING_BANNER.size.x);
    drawRule(window_, Layout::ENDING_BANNER.position.x, 148.0f, Layout::ENDING_BANNER.size.x, 2.0f, COLOR_INK_RULE);
    drawRule(window_, Layout::ENDING_BANNER.position.x, 152.0f, Layout::ENDING_BANNER.size.x, 1.0f, COLOR_INK_RULE);

    // Left top: contextual story epilogue + prominent front-page photo with editorial caption
    const string epilogueText = buildContextualEpilogue(
        ending_, city_.popularity, city_.cityReserves,
        city_.personalBalance, city_.corruptionHeat, city_.flags
    );
    const string photoKey = "ending_" + toLowerAscii(info.code);
    if (assets_.hasTextureFile(photoKey)) {
        drawWrappedText(window_, epilogueText, font, 14, COLOR_INK, 144.0f, 162.0f, 354.0f, 1.24f);
        drawDoubleFrame(Layout::ENDING_PHOTO, sf::Color(28, 24, 20), COLOR_INK_RULE, sf::Color(168, 148, 112), 2.0f, 3.0f);
        drawFittedSprite(window_, assets_.getTexture(photoKey), Layout::ENDING_PHOTO, 4.0f);
        drawCenteredText(window_, info.photoCaption, italic, 11, COLOR_INK_MUTED,
                         Layout::ENDING_PHOTO.position.x + Layout::ENDING_PHOTO.size.x * 0.5f,
                         Layout::ENDING_PHOTO.position.y + Layout::ENDING_PHOTO.size.y + 4.0f, 240.0f);
    } else {
        drawWrappedText(window_, epilogueText, font, 15, COLOR_INK, 144.0f, 162.0f, 602.0f, 1.24f);
    }

    renderEndingChart(Layout::ENDING_CHART);
    renderEndingHeadlines();
    renderEndingAuditPanel();

    drawRule(window_, Layout::ENDING_BANNER.position.x, 624.0f, Layout::ENDING_BANNER.size.x, 2.0f, COLOR_INK_RULE);
    btnEndingMenu_.draw(window_, uiBold, 14);
    btnEndingArchives_.draw(window_, uiBold, 14);
}

// Draws the key news headlines recorded during this term on the bottom-left of the Ending Screen.
void Game::renderEndingHeadlines() {
    const sf::Font& bold   = assets_.getSerifBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();

    drawRule(window_, 144.0f, 476.0f, 602.0f, 1.0f, sf::Color(168, 152, 124));
    drawText(window_, "KEY HEADLINES FROM YOUR TERM", bold, 13, COLOR_RED, 144.0f, 483.0f);
    if (newsCache_.empty()) {
        drawText(window_, "No headlines were recorded before the term ended.", italic, 14, COLOR_INK_MUTED, 144.0f, 506.0f);
        return;
    }

    float hY = 504.0f;
    for (const NewsEntry& n : newsCache_) {
        const bool isRumor = (n.eventId < 0);
        const string headline = stripRumorPrefix(n.headline);
        const string line = string(monthShortName(n.month)) + "  |  " + headline;
        sf::Text hTxt = makeCrispText(bold, wrapText(line, bold, 13, 598.0f), 13, isRumor ? COLOR_RED : COLOR_INK);
        const sf::FloatRect headlineBounds = hTxt.getLocalBounds();
        const float hScaled = (headlineBounds.size.y + headlineBounds.position.y) * hTxt.getScale().y;
        if (hY + hScaled > 612.0f) break;
        hTxt.setPosition({144.0f, hY});
        window_.draw(hTxt);
        hY += hScaled + 8.0f;
    }
}

// Draws the right-column End-of-Term Summary and Hidden Corruption Report on the Ending Screen.
void Game::renderEndingAuditPanel() {
    const sf::Font& font   = assets_.getSerifFont();
    const sf::Font& bold   = assets_.getSerifBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();
    const EndingInfo& info = endingInfo(ending_);
    const sf::Color accentCol = endingBannerStyle(ending_).second;

    const sf::FloatRect& audit = Layout::ENDING_AUDIT_BOX;
    const float auditCenterX = audit.position.x + audit.size.x * 0.5f;
    const float auditLeftX   = audit.position.x + 20.0f;
    const float auditRightX  = audit.position.x + audit.size.x - 20.0f;
    const float auditInnerW  = auditRightX - auditLeftX;

    drawVerticalRule(window_, 758.0f, audit.position.y, audit.size.y, 1.5f, COLOR_INK_RULE);
    drawPanel(window_, audit, COLOR_PAPER_ALT, COLOR_INK_RULE, 1.5f);
    drawCenteredText(window_, "END-OF-TERM SUMMARY", bold, 16, COLOR_INK, auditCenterX, audit.position.y + 12.0f);
    drawRule(window_, auditLeftX, audit.position.y + 38.0f, auditInnerW, 1.0f, COLOR_INK_RULE);

    auto drawStatRow = [&](float y, const string& label, const string& val, sf::Color valCol) {
        drawText(window_, label, font, 14, COLOR_INK_MUTED, auditLeftX, y);
        drawRightText(window_, val, bold, 14, valCol, auditRightX, y);
        drawRule(window_, auditLeftX, y + 23.0f, auditInnerW, 1.0f, sf::Color(186, 172, 146));
    };

    drawStatRow(206.0f, "Verdict:", info.verdictStamp, accentCol);
    drawStatRow(238.0f, "Mayor:", formatMayorTitle(city_.mayorName), COLOR_INK);
    drawStatRow(270.0f, "Months in Office:", to_string(endingMonthsSurvived_) + " of " + to_string(Constants::MAX_MONTHS), COLOR_INK);
    drawStatRow(302.0f, "Final Approval:", to_string(city_.popularity) + "%",
                city_.popularity >= Constants::POPULARITY_REELECTION_MIN ? COLOR_GREEN : COLOR_RED);
    drawStatRow(334.0f, "Final Treasury:", formatCurrency(city_.cityReserves),
                city_.cityReserves > 0 ? COLOR_GREEN : COLOR_RED);
    drawStatRow(366.0f, "Personal Cash:", formatCurrency(city_.personalBalance), COLOR_INK);

    const sf::Color heatCol = (city_.corruptionHeat >= Constants::HEAT_CORRUPT_ELECTION_MIN) ? COLOR_RED : COLOR_GREEN;
    drawDoubleFrame(Layout::ENDING_HEAT_BOX, COLOR_PAPER, heatCol, heatCol, 2.0f, 4.0f);
    // Measure heading width so the investigative warning icon never touches the title.
    const string heatTitle = "HIDDEN CORRUPTION REPORT";
    if (city_.corruptionHeat >= Constants::HEAT_CORRUPT_ELECTION_MIN) {
        const sf::Text probe = makeCrispText(bold, heatTitle, 13);
        const float titleW = probe.getLocalBounds().size.x * probe.getScale().x;
        const float totalW = 22.0f + 6.0f + titleW;
        const float startX = round(auditCenterX - totalW * 0.5f);
        drawFittedSprite(window_, assets_.getTexture("icon_heat"),
                         sf::FloatRect({startX, 416.0f}, {22.0f, 22.0f}), 0.0f);
        drawText(window_, heatTitle, bold, 13, heatCol, startX + 28.0f, 420.0f);
    } else {
        drawCenteredText(window_, heatTitle, bold, 13, heatCol, auditCenterX, 420.0f);
    }
    drawCenteredText(window_, "CORRUPTION HEAT: " + to_string(city_.corruptionHeat) + "%", bold, 22, heatCol, auditCenterX, 449.0f);

    // Visual heat bar with centered 85% raid threshold tick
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
    drawVerticalRule(window_, raidTickX, Layout::ENDING_HEAT_BAR.position.y - 2.0f, Layout::ENDING_HEAT_BAR.size.y + 4.0f, 2.0f, COLOR_INK);
    drawCenteredText(window_, "85% Raid", font, 11, COLOR_INK_MUTED, min(raidTickX, 1072.0f), Layout::ENDING_HEAT_BAR.position.y + 20.0f);

    string heatVerdict;
    if (city_.corruptionHeat >= Constants::HEAT_HOUSE_RAID_THRESHOLD) {
        heatVerdict = "Federal raid triggered (crossed " + to_string(Constants::HEAT_HOUSE_RAID_THRESHOLD) + "%).";
    } else if (city_.corruptionHeat >= Constants::HEAT_CRISIS_MUSIC_THRESHOLD) {
        heatVerdict = "Under active federal investigation.";
    } else if (city_.corruptionHeat >= Constants::HEAT_CORRUPT_ELECTION_MIN) {
        heatVerdict = "Heavy corruption scrutiny around City Hall.";
    } else {
        heatVerdict = "Clean record (stayed under " + to_string(Constants::HEAT_CORRUPT_ELECTION_MIN) + "% heat).";
    }
    drawCenteredWrappedText(window_, heatVerdict, italic, 14, COLOR_INK, auditCenterX, 536.0f, 292.0f, 1.24f);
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
    drawRule(window_, chartRect.position.x + 344.0f, chartRect.position.y + 14.0f, 14.0f, 3.0f, colApproval);
    drawText(window_, "Approval %", bold, 12, colApproval, chartRect.position.x + 362.0f, chartRect.position.y + 7.0f);
    drawRule(window_, chartRect.position.x + 456.0f, chartRect.position.y + 14.0f, 14.0f, 3.0f, colTreasury);
    drawText(window_, "Treasury ($k)", bold, 12, colTreasury, chartRect.position.x + 474.0f, chartRect.position.y + 7.0f);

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
    // Faint dashed 55% re-election threshold reference line across the chart
    const float goalFrac = static_cast<float>(Constants::POPULARITY_REELECTION_MIN) / 100.0f;
    const float y55 = round(plotB - goalFrac * plotH);
    const sf::Color refCol(24, 118, 54, 115);
    for (float dashX = plotL + 2.0f; dashX < plotR - 2.0f; dashX += 10.0f) {
        const float segW = min(6.0f, (plotR - 2.0f) - dashX);
        drawRule(window_, dashX, y55, segW, 1.0f, refCol);
    }
    drawRightText(window_, "55% goal", font, 10, sf::Color(24, 118, 54, 185), plotR - 4.0f, y55 - 13.0f);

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

// Draws the Past Terms Archive & Endings Trophy Gallery screen.
void Game::renderArchivesView() {
    const sf::Font& uiFont    = assets_.getUiFont();
    const sf::Font& uiBold    = assets_.getUiBoldFont();
    const sf::Font& serifBold = assets_.getSerifBoldFont();
    const sf::Font& italic    = assets_.getSerifItalicFont();

    drawBackdropDim(215);
    drawDoubleFrame(Layout::ARCHIVES_SHEET, COLOR_PAPER, COLOR_INK_RULE, sf::Color(118, 102, 78, 255));

    drawCenteredText(window_, "CITY HALL ARCHIVES", serifBold, 24, COLOR_INK, 640.0f, 44.0f);
    btnArchivesTabRuns_.draw(window_, uiBold, 13);
    btnArchivesTabTrophies_.draw(window_, uiBold, 13);
    drawRule(window_, 132.0f, 126.0f, 1016.0f, 2.0f, COLOR_INK_RULE);
    drawRule(window_, 132.0f, 130.0f, 1016.0f, 1.0f, COLOR_INK_RULE);

    if (showTrophyTab_) {
        renderTrophyGallery();
    } else if (pastRunsCache_.empty()) {
        drawCenteredText(window_, "No finished terms saved yet.", italic, 19, COLOR_INK_MUTED, 640.0f, 330.0f);
        drawCenteredText(window_, "Finish a 12-month term (or an early ending) to see it here.", italic, 19, COLOR_INK_MUTED, 640.0f, 360.0f);
    } else {
        // Career Summary Strip across the top of Past Terms
        int reElections  = 0;
        int bestApproval = 0;
        int topStash     = 0;
        for (const RunRecord& r : pastRunsCache_) {
            const EndingType et = endingTypeFromCode(r.endingCode);
            if (et == EndingType::HONEST_REELECTION || et == EndingType::CORRUPT_REELECTION) {
                ++reElections;
            }
            bestApproval = max(bestApproval, r.finalPopularity);
            topStash     = max(topStash, r.finalPersonal);
        }

        const sf::FloatRect& cbar = Layout::ARCHIVES_CAREER_BAR;
        drawPanel(window_, cbar, COLOR_PAPER_ALT, COLOR_INK_RULE, 1.2f);
        const float cellW = cbar.size.x / 5.0f;
        const pair<string, string> careerStats[5] = {
            { "TERMS PLAYED",   to_string(pastRunsCache_.size()) },
            { "RE-ELECTIONS",   to_string(reElections) },
            { "BEST APPROVAL",  to_string(bestApproval) + "%" },
            { "TOP STASH",      formatCurrency(topStash) },
            { "ENDINGS",        to_string(unlockedEndingsCache_.size()) + " / 8" }
        };
        for (int c = 0; c < 5; ++c) {
            const float cx = cbar.position.x + static_cast<float>(c) * cellW + cellW * 0.5f;
            if (c > 0) {
                drawVerticalRule(window_, cbar.position.x + static_cast<float>(c) * cellW,
                                 cbar.position.y + 8.0f, cbar.size.y - 16.0f, 1.0f, sf::Color(178, 162, 134));
            }
            drawCenteredText(window_, careerStats[c].first, uiFont, 10, COLOR_INK_MUTED, cx, cbar.position.y + 5.0f);
            drawCenteredText(window_, careerStats[c].second, uiBold, 14,
                             (c == 1 && reElections > 0) ? COLOR_GREEN : COLOR_INK,
                             cx, cbar.position.y + 21.0f, cellW - 14.0f);
        }

        const int startIdx = archivesPage_ * RUNS_PER_PAGE;
        const int endIdx = min(static_cast<int>(pastRunsCache_.size()), startIdx + RUNS_PER_PAGE);

        float curY = Layout::ARCHIVES_ROW_START_Y;
        for (int i = startIdx; i < endIdx; ++i) {
            const RunRecord& r  = pastRunsCache_[static_cast<size_t>(i)];
            const EndingType et = endingTypeFromCode(r.endingCode);
            const EndingInfo& eInfo = endingInfo(et);
            const sf::Color accentCol = endingBannerStyle(et).second;

            drawPanel(window_, sf::FloatRect({Layout::ARCHIVES_ROW_X, curY}, {Layout::ARCHIVES_ROW_W, Layout::ARCHIVES_ROW_H}),
                      COLOR_PAPER_ALT, sf::Color(128, 110, 82, 255), 1.0f);

            // Color-coded Verdict Stamp Pill on the left
            const sf::FloatRect stampRect({Layout::ARCHIVES_ROW_X + 12.0f, curY + 10.0f}, {116.0f, 24.0f});
            drawPanel(window_, stampRect, accentCol, COLOR_INK_RULE, 1.0f);
            drawCenteredText(window_, eInfo.verdictStamp, uiBold, 11, sf::Color(250, 245, 232, 255),
                             stampRect.position.x + stampRect.size.x * 0.5f, stampRect.position.y + 5.0f, 108.0f);

            const string title = "#" + to_string(r.runId) + " · " + formatMayorTitle(r.mayorName) + "  |  " + r.endingTitle;
            drawText(window_, title, uiBold, 15, COLOR_INK, Layout::ARCHIVES_ROW_X + 140.0f, curY + 12.0f, 748.0f);

            const string stats = "Term: " + to_string(r.monthsSurvived) + "/" + to_string(Constants::MAX_MONTHS) + " Mo"
                               + "  ·  Approval: " + to_string(r.finalPopularity) + "%"
                               + "  ·  Treasury: " + formatCurrency(r.finalReserves)
                               + "  ·  Personal: " + formatCurrency(r.finalPersonal)
                               + "  ·  Heat: " + to_string(r.finalHeat) + "%"
                               + "  ·  " + r.completedAt;
            drawText(window_, stats, uiFont, 13, COLOR_INK_MUTED, Layout::ARCHIVES_ROW_X + 14.0f, curY + 44.0f, 986.0f);
            curY += Layout::ARCHIVES_ROW_STEP_Y;
        }

        for (const auto& [runId, btn] : archiveDeleteButtons_) {
            btn.draw(window_, uiBold, 12);
        }
    }

    drawRule(window_, 132.0f, 622.0f, 1016.0f, 2.0f, COLOR_INK_RULE);
    if (!showTrophyTab_) {
        btnArchivesPrev_.draw(window_, uiBold, 13);
        btnArchivesClear_.draw(window_, uiBold, 13);
        btnArchivesNext_.draw(window_, uiBold, 13);
    }
    btnArchivesBack_.draw(window_, uiBold, 13);

    if (inspectedTrophy_) {
        renderTrophyDetailModal();
    }
}

// Draws the 8-Ending Trophy Shelf (4x2 grid) inside Archives.
// Unlocked trophies open their front page; locked trophies open a classified hint sheet on click.
void Game::renderTrophyGallery() {
    const sf::Font& uiBold = assets_.getUiBoldFont();
    const sf::Font& italic = assets_.getSerifItalicFont();

    const string header = "Endings Unlocked: " + to_string(unlockedEndingsCache_.size())
                        + " / 8  ·  Click unlocked trophies for front pages, or locked ones for hints.";
    drawCenteredText(window_, header, uiBold, 13, COLOR_INK_MUTED, 640.0f, 142.0f);

    for (size_t i = 0; i < 8; ++i) {
        const EndingType endingType = ALL_ENDINGS[i];
        const EndingInfo& info = endingInfo(endingType);
        const bool unlocked = unlockedEndingsCache_.contains(info.code);
        const sf::FloatRect& card = trophyCardBounds_[i];
        const bool hovered = !inspectedTrophy_ && card.contains(mouseWorldPos_);
        const sf::Color accentCol = endingBannerStyle(endingType).second;

        const sf::Color fill = unlocked
            ? (hovered ? sf::Color(250, 245, 228, 255) : COLOR_PAPER_ALT)
            : (hovered ? sf::Color(232, 224, 204, 255) : sf::Color(222, 214, 194, 255));
        const sf::Color edge = unlocked
            ? (hovered ? accentCol : COLOR_GOLD_EDGE)
            : (hovered ? COLOR_RED : sf::Color(156, 144, 122, 255));
        drawPanel(window_, card, fill, edge, hovered ? 2.5f : 1.5f);

        const float centerX = card.position.x + card.size.x * 0.5f;
        const sf::FloatRect iconBox({centerX - 30.0f, card.position.y + 12.0f}, {60.0f, 60.0f});
        drawFittedSprite(window_, assets_.getTexture(unlocked ? "trophy_gold" : "trophy_locked"), iconBox, 0.0f);

        // Verdict pill (or "LOCKED")
        const sf::FloatRect pillRect({centerX - 66.0f, card.position.y + 78.0f}, {132.0f, 22.0f});
        drawPanel(window_, pillRect,
                  unlocked ? accentCol : sf::Color(138, 128, 112, 255),
                  unlocked ? COLOR_INK_RULE : sf::Color(108, 98, 84, 255), 1.0f);
        drawCenteredText(window_, unlocked ? info.verdictStamp : "LOCKED",
                         uiBold, 11, sf::Color(250, 245, 232, 255), centerX, pillRect.position.y + 4.0f, 124.0f);

        if (unlocked) {
            drawCenteredWrappedText(window_, info.title, uiBold, 13, COLOR_INK,
                                    centerX, card.position.y + 112.0f, card.size.x - 24.0f, 1.22f);
            drawCenteredText(window_, hovered ? "Open Front Page" : "Click to inspect",
                             italic, 11, hovered ? accentCol : COLOR_INK_MUTED, centerX, card.position.y + 184.0f);
        } else {
            drawCenteredText(window_, info.category, uiBold, 14, COLOR_INK,
                             centerX, card.position.y + 120.0f, card.size.x - 24.0f);
            drawCenteredText(window_, "Classified File #" + to_string(i + 1), italic, 12, COLOR_INK_MUTED,
                             centerX, card.position.y + 144.0f, card.size.x - 24.0f);
            drawCenteredText(window_, hovered ? "Open Hint Dossier" : "Click for hint",
                             italic, 11, hovered ? COLOR_RED : COLOR_INK_MUTED, centerX, card.position.y + 184.0f);
        }
    }
}

// Draws either the full newspaper front-page modal (unlocked) or a Classified Hint Dossier (locked).
void Game::renderTrophyDetailModal() {
    if (!inspectedTrophy_) {
        return;
    }

    const sf::Font& font      = assets_.getSerifFont();
    const sf::Font& serifBold = assets_.getSerifBoldFont();
    const sf::Font& italic    = assets_.getSerifItalicFont();
    const sf::Font& uiBold    = assets_.getUiBoldFont();
    const EndingInfo& info    = endingInfo(*inspectedTrophy_);
    const bool unlocked       = unlockedEndingsCache_.contains(info.code);
    const auto [bannerLabel, accentCol] = endingBannerStyle(*inspectedTrophy_);

    drawBackdropDim(195);
    drawDoubleFrame(Layout::TROPHY_MODAL, COLOR_PAPER, COLOR_INK_RULE, sf::Color(136, 118, 90, 255));

    if (!unlocked) {
        drawCenteredText(window_, "CLASSIFIED CITY HALL FILE", serifBold, 22, COLOR_INK, 640.0f, 108.0f);
        drawPanel(window_, Layout::TROPHY_MODAL_BANNER, sf::Color(86, 74, 60, 255), COLOR_INK_RULE, 1.5f);
        drawCenteredText(window_, toUpperAscii(info.category) + "   |   LOCKED ENDING",
                         serifBold, 12, sf::Color(250, 244, 230, 255), 640.0f, 143.0f, 700.0f);

        drawFittedSprite(window_, assets_.getTexture("trophy_locked"),
                         sf::FloatRect({580.0f, 198.0f}, {120.0f, 120.0f}), 0.0f);
        drawCenteredText(window_, "ENDING NOT YET DISCOVERED", serifBold, 20, COLOR_RED, 640.0f, 336.0f, 700.0f);
        drawRule(window_, 320.0f, 376.0f, 640.0f, 1.0f, sf::Color(168, 152, 124));

        drawCenteredText(window_, "HOW TO UNLOCK", uiBold, 12, COLOR_INK_MUTED, 640.0f, 396.0f);
        drawCenteredWrappedText(window_, info.unlockHint, font, 18, COLOR_INK, 640.0f, 426.0f, 620.0f, 1.32f);
        drawCenteredText(window_, "Finish a term meeting this condition to add its front page to your shelf.",
                         italic, 13, COLOR_INK_MUTED, 640.0f, 514.0f, 660.0f);

        btnCloseTrophyModal_.draw(window_, uiBold, 14);
        return;
    }

    drawCenteredText(window_, "THE METROPOLITAN CHRONICLE", serifBold, 22, COLOR_INK, 640.0f, 102.0f);
    drawPanel(window_, Layout::TROPHY_MODAL_BANNER, accentCol, COLOR_INK_RULE, 1.5f);
    drawCenteredText(window_, bannerLabel, serifBold, 12, sf::Color(250, 244, 230, 255), 640.0f, 143.0f, 700.0f);

    drawCenteredText(window_, info.title, serifBold, 24, accentCol, 640.0f, 172.0f, 720.0f);

    const string photoKey = "ending_" + toLowerAscii(info.code);
    drawDoubleFrame(Layout::TROPHY_MODAL_PHOTO, sf::Color(28, 24, 20), COLOR_INK_RULE, sf::Color(168, 148, 112), 2.0f, 3.0f);
    if (assets_.hasTextureFile(photoKey)) {
        drawFittedSprite(window_, assets_.getTexture(photoKey), Layout::TROPHY_MODAL_PHOTO, 4.0f);
    }
    drawCenteredText(window_, info.photoCaption, italic, 12, COLOR_INK_MUTED, 640.0f, 414.0f, 700.0f);

    drawRule(window_, 290.0f, 438.0f, 700.0f, 1.0f, sf::Color(168, 152, 124));
    drawWrappedText(window_, info.epilogue, font, 15, COLOR_INK, 290.0f, 450.0f, 700.0f, 1.28f);

    btnCloseTrophyModal_.draw(window_, uiBold, 14);
}
