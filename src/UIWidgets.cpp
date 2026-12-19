// Implementation of shared SFML drawing helpers, text formatting, and clickable UI widgets
// (Button, ChoiceCard, StatBar, Hotspot). Used by Game.cpp, GameRender.cpp, and GameRenderOverlays.cpp.
#include "UIWidgets.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include <vector>

using namespace std;

namespace UIWidgets {

// Measures how wide a string will be in pixels for a given font and size.
static float measureTextWidth(const string& str, const sf::Font& font, unsigned int size) {
    if (str.empty()) {
        return 0.0f;
    }
    sf::Text probe(font, toSfString(str), size);
    const sf::FloatRect b = probe.getLocalBounds();
    return b.size.x + b.position.x;
}

// Centers the text in the box. We subtract the bounds offset because SFML text
// does not start at (0, 0) relative to its position.
static void centerTextInRect(sf::Text& text, sf::FloatRect rect) {
    const sf::FloatRect textBounds = text.getLocalBounds();
    text.setPosition({
        round(rect.position.x + (rect.size.x - textBounds.size.x) * 0.5f - textBounds.position.x),
        round(rect.position.y + (rect.size.y - textBounds.size.y) * 0.5f - textBounds.position.y)
    });
}

string toUpperAscii(const string& s) {
    string out = s;
    for (char& ch : out) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

string toLowerAscii(const string& s) {
    string out = s;
    for (char& ch : out) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

// Turns month 1..12 into "January".."December" (anything past 12 is Election Night).
const char* monthName(int month) {
    static constexpr const char* MONTH_NAMES[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    return (month >= 1 && month <= 12) ? MONTH_NAMES[month - 1] : "Election Night";
}

// Turns month 1..12 into compact HUD labels ("Jan".."Dec").
const char* monthShortName(int month) {
    static constexpr const char* SHORT_NAMES[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    return (month >= 1 && month <= 12) ? SHORT_NAMES[month - 1] : "Vote";
}

// Strips any leading "MAYOR " so typing "Mayor Adam" does not print "MAYOR MAYOR ADAM".
string sanitizeMayorName(const string& rawName) {
    string cleaned = trimText(rawName);
    string upper = toUpperAscii(cleaned);
    while (upper.starts_with("MAYOR ")) {
        cleaned = trimText(cleaned.substr(6));
        upper = toUpperAscii(cleaned);
    }
    return cleaned;
}

// Formats a player name into a clean title like "Mayor Adam" (or "City Hall" if blank).
string formatMayorTitle(const string& rawName) {
    const string cleaned = sanitizeMayorName(rawName);
    if (cleaned.empty() || toUpperAscii(cleaned) == "MAYOR") {
        return "Office of the Mayor";
    }
    return "Mayor " + cleaned;
}

// Formats thousands for chart labels, e.g. 150 -> "$150k", -10 -> "-$10k".
string formatShortK(int amountK) {
    return (amountK < 0) ? ("-$" + to_string(-amountK) + "k") : ("$" + to_string(amountK) + "k");
}

// Compact signed currency for choice pills and floating popups (e.g. "+$18k", "-$40k", "+$3.5k").
string formatShortCurrencyDelta(int amount) {
    if (amount == 0) {
        return "$0";
    }
    const string sign = (amount > 0) ? "+" : "-";
    const int absVal = abs(amount);
    if (absVal >= 1000 && absVal % 1000 == 0) {
        return sign + "$" + to_string(absVal / 1000) + "k";
    }
    if (absVal >= 1000 && absVal % 500 == 0) {
        return sign + "$" + to_string(absVal / 1000) + ".5k";
    }
    return formatCurrency(amount, true);
}

// Wraps text to fit inside maxWidth using actual font widths, preserving '\n' breaks.
// If a single word is wider than maxWidth, it gets split across lines one character at a time.
string wrapText(const string& s, const sf::Font& f, unsigned size, float maxWidth) {
    if (s.empty() || maxWidth <= 10.0f) {
        return s;
    }

    ostringstream result;
    istringstream paragraphStream(s);
    string paragraph;
    bool firstParagraph = true;

    while (getline(paragraphStream, paragraph, '\n')) {
        if (!firstParagraph) {
            result << '\n';
        }
        firstParagraph = false;

        if (paragraph.empty()) {
            continue;
        }

        istringstream wordStream(paragraph);
        string word;
        string currentLine;

        while (wordStream >> word) {
            if (measureTextWidth(word, f, size) > maxWidth) {
                if (!currentLine.empty()) {
                    result << currentLine << '\n';
                    currentLine.clear();
                }
                string chunk;
                for (char ch : word) {
                    string nextChunk = chunk + ch;
                    if (!chunk.empty() && measureTextWidth(nextChunk, f, size) > maxWidth) {
                        result << chunk << '\n';
                        chunk = string(1, ch);
                    } else {
                        chunk = move(nextChunk);
                    }
                }
                currentLine = move(chunk);
                continue;
            }

            if (currentLine.empty()) {
                currentLine = word;
            } else {
                string candidate = currentLine + " " + word;
                if (measureTextWidth(candidate, f, size) <= maxWidth) {
                    currentLine = move(candidate);
                } else {
                    result << currentLine << '\n';
                    currentLine = word;
                }
            }
        }

        if (!currentLine.empty()) {
            result << currentLine;
        }
    }

    return result.str();
}

// Shrinks single-line text down to minSize until it fits, then trims with "..." if needed.
void fitTextToWidth(sf::Text& text, float maxWidth, unsigned int minSize) {
    if (maxWidth <= 0.0f) {
        return;
    }
    auto currentWidth = [&]() {
        const sf::FloatRect b = text.getLocalBounds();
        return b.size.x + b.position.x;
    };

    unsigned int size = text.getCharacterSize();
    while (size > minSize && currentWidth() > maxWidth) {
        --size;
        text.setCharacterSize(size);
    }

    if (currentWidth() > maxWidth) {
        sf::String s = text.getString();
        while (s.getSize() > 3 && currentWidth() > maxWidth) {
            s.erase(s.getSize() - 1);
            text.setString(s + "...");
        }
    }
}

void drawText(sf::RenderTarget& target, const string& str,
              const sf::Font& font, unsigned int size, sf::Color color,
              float x, float y, float maxWidth) {
    sf::Text text(font, toSfString(str), size);
    text.setFillColor(color);
    if (maxWidth > 0.0f) {
        fitTextToWidth(text, maxWidth, 10);
    }
    text.setPosition({round(x), round(y)});
    target.draw(text);
}

void drawWrappedText(sf::RenderTarget& target, const string& str,
                     const sf::Font& font, unsigned int size, sf::Color color,
                     float x, float y, float maxWidth, float lineSpacing) {
    sf::Text text(font, toSfString(wrapText(str, font, size, maxWidth)), size);
    text.setFillColor(color);
    text.setLineSpacing(lineSpacing);
    text.setPosition({round(x), round(y)});
    target.draw(text);
}

void drawCenteredText(sf::RenderTarget& target, const string& str,
                      const sf::Font& font, unsigned int size, sf::Color color,
                      float centerX, float y, float maxWidth) {
    sf::Text text(font, toSfString(str), size);
    text.setFillColor(color);
    if (maxWidth > 0.0f) {
        fitTextToWidth(text, maxWidth, 10);
    }
    const sf::FloatRect b = text.getLocalBounds();
    text.setPosition({
        round(centerX - (b.size.x * 0.5f + b.position.x)),
        round(y)
    });
    target.draw(text);
}

void drawCenteredWrappedText(sf::RenderTarget& target, const string& str,
                             const sf::Font& font, unsigned int size, sf::Color color,
                             float centerX, float y, float maxWidth, float lineSpacing) {
    const string wrapped = wrapText(str, font, size, maxWidth);
    const float stepY = round(font.getLineSpacing(size) * lineSpacing);
    istringstream iss(wrapped);
    string line;
    float curY = y;
    while (getline(iss, line, '\n')) {
        if (!line.empty()) {
            drawCenteredText(target, line, font, size, color, centerX, curY);
        }
        curY += stepY;
    }
}

void drawRightText(sf::RenderTarget& target, const string& str,
                   const sf::Font& font, unsigned int size, sf::Color color,
                   float rightX, float y) {
    sf::Text text(font, toSfString(str), size);
    text.setFillColor(color);
    const sf::FloatRect b = text.getLocalBounds();
    text.setPosition({
        round(rightX - (b.size.x + b.position.x)),
        round(y)
    });
    target.draw(text);
}

// Scales a texture to fit inside frame without stretching, keeping it centered.
void drawFittedSprite(sf::RenderTarget& target, const sf::Texture& tex,
                      sf::FloatRect frame, float padding) {
    const sf::Vector2u texSize = tex.getSize();
    if (texSize.x == 0 || texSize.y == 0) {
        return;
    }

    const float availW = max(1.0f, frame.size.x - padding * 2.0f);
    const float availH = max(1.0f, frame.size.y - padding * 2.0f);
    const float scale = min(availW / static_cast<float>(texSize.x),
                            availH / static_cast<float>(texSize.y));

    sf::Sprite sprite(tex);
    sprite.setScale({scale, scale});
    const float drawW = static_cast<float>(texSize.x) * scale;
    const float drawH = static_cast<float>(texSize.y) * scale;
    sprite.setPosition({
        round(frame.position.x + (frame.size.x - drawW) * 0.5f),
        round(frame.position.y + (frame.size.y - drawH) * 0.5f)
    });
    target.draw(sprite);
}

// Formats a dollar amount with commas, e.g. 150000 -> "$150,000" or "+$150,000".
string formatCurrency(int amount, bool showPlus) {
    const bool negative = (amount < 0);
    const long long absVal = llabs(static_cast<long long>(amount));
    const string digits = to_string(absVal);

    string formatted;
    int count = 0;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
        if (count > 0 && count % 3 == 0) {
            formatted.push_back(',');
        }
        formatted.push_back(digits[static_cast<size_t>(i)]);
        ++count;
    }
    reverse(formatted.begin(), formatted.end());

    if (negative) {
        return "-$" + formatted;
    }
    if (showPlus && amount > 0) {
        return "+$" + formatted;
    }
    return "$" + formatted;
}

void drawPanel(sf::RenderTarget& target, sf::FloatRect rect,
               sf::Color fill, sf::Color outline, float outlineThickness) {
    sf::RectangleShape box({rect.size.x, rect.size.y});
    box.setPosition(rect.position);
    box.setFillColor(fill);
    box.setOutlineColor(outline);
    box.setOutlineThickness(outlineThickness);
    target.draw(box);
}

void drawRule(sf::RenderTarget& target, float x, float y, float width,
              float thickness, sf::Color color) {
    sf::RectangleShape line({width, thickness});
    line.setPosition({round(x), round(y)});
    line.setFillColor(color);
    target.draw(line);
}

// Draws a solid opaque button using either the paper theme (modals/overlays) or walnut theme (menus/desk).
void Button::draw(sf::RenderTarget& target, const sf::Font& font, unsigned int charSize) const {
    sf::Color fill;
    sf::Color outline;
    sf::Color textColor;

    if (isPaperStyle) {
        if (!enabled) {
            fill = sf::Color(220, 212, 192, 255);
            outline = sf::Color(162, 148, 126, 255);
            textColor = sf::Color(142, 132, 114, 255);
        } else if (isReadyAction) {
            fill = hovered ? sf::Color(36, 114, 58, 255) : sf::Color(28, 92, 46, 255);
            outline = hovered ? sf::Color(20, 62, 32, 255) : sf::Color(22, 70, 36, 255);
            textColor = sf::Color(250, 245, 232, 255);
        } else if (isDanger) {
            fill = hovered ? sf::Color(148, 32, 28, 255) : sf::Color(124, 28, 24, 255);
            outline = sf::Color(72, 16, 14, 255);
            textColor = sf::Color(250, 242, 232, 255);
        } else if (hovered) {
            fill = sf::Color(46, 36, 28, 255);
            outline = sf::Color(26, 20, 16, 255);
            textColor = sf::Color(246, 238, 218, 255);
        } else {
            fill = sf::Color(232, 222, 198, 255);
            outline = sf::Color(74, 60, 44, 255);
            textColor = sf::Color(30, 24, 18, 255);
        }
    } else {
        fill = sf::Color(40, 31, 24, 255);
        outline = sf::Color(168, 136, 78, 255);
        textColor = sf::Color(242, 234, 216, 255);

        if (!enabled) {
            fill = sf::Color(32, 27, 23, 255);
            outline = sf::Color(94, 82, 68, 255);
            textColor = sf::Color(148, 140, 128, 255);
        } else if (isReadyAction) {
            fill = hovered ? sf::Color(40, 114, 58, 255) : sf::Color(30, 92, 46, 255);
            outline = hovered ? sf::Color(246, 218, 124, 255) : sf::Color(210, 178, 92, 255);
            textColor = sf::Color(252, 248, 236, 255);
        } else if (isDanger) {
            fill = hovered ? sf::Color(142, 34, 28, 255) : sf::Color(106, 26, 22, 255);
            outline = hovered ? sf::Color(238, 192, 102, 255) : sf::Color(192, 102, 84, 255);
            textColor = sf::Color(252, 242, 234, 255);
        } else if (hovered) {
            fill = sf::Color(58, 44, 34, 255);
            outline = sf::Color(230, 190, 104, 255);
            textColor = sf::Color(255, 248, 232, 255);
        }
    }

    drawPanel(target, bounds, fill, outline, (hovered || isReadyAction) && enabled ? 2.0f : 1.5f);

    const float padX = 12.0f;
    sf::Text text(font, toSfString(label), charSize);
    text.setFillColor(textColor);
    fitTextToWidth(text, bounds.size.x - padX * 2.0f, 10);
    centerTextInRect(text, bounds);
    target.draw(text);
}

// Draws one icon + number stat pill inside a ChoiceCard.
static float drawStatPill(sf::RenderTarget& target, AssetManager& assets,
                          const string& iconKey, const string& label,
                          sf::Color pillFill, sf::Color pillBorder, sf::Color textCol,
                          float x, float y, float height, unsigned int fontSize) {
    const sf::Font& uiBold = assets.getUiBoldFont();
    const float iconSize = height - 6.0f;
    const float textW = measureTextWidth(label, uiBold, fontSize);
    const float pillW = 8.0f + iconSize + 5.0f + textW + 10.0f;

    drawPanel(target, sf::FloatRect({round(x), round(y)}, {round(pillW), height}),
              pillFill, pillBorder, 1.0f);
    drawFittedSprite(target, assets.getTexture(iconKey),
                     sf::FloatRect({round(x + 6.0f), round(y + 3.0f)}, {iconSize, iconSize}), 0.0f);

    sf::Text txt(uiBold, toSfString(label), fontSize);
    txt.setFillColor(textCol);
    const sf::FloatRect tb = txt.getLocalBounds();
    txt.setPosition({
        round(x + 6.0f + iconSize + 5.0f),
        round(y + (height - tb.size.y) * 0.5f - tb.position.y)
    });
    target.draw(txt);
    return pillW;
}

// Draws a Suzerain-style policy choice card: key number strip, crisp choice text,
// icon-pill stat badges underneath, and graceful Blind Mode (omits stat row & centers text).
void ChoiceCard::draw(sf::RenderTarget& target, AssetManager& assets, const CityState& city,
                      bool hideEffects) const {
    const sf::Font& uiFont = assets.getUiFont();
    const sf::Font& uiBold = assets.getUiBoldFont();

    sf::Color paperFill(240, 232, 212, 255);
    sf::Color borderCol(132, 110, 80, 255);
    sf::Color titleInk = COLOR_INK;
    sf::Color marginFill(222, 210, 184, 255);

    if (!enabled) {
        paperFill  = sf::Color(216, 209, 194, 255);
        borderCol  = sf::Color(152, 142, 126, 255);
        titleInk   = sf::Color(118, 110, 98, 255);
        marginFill = sf::Color(202, 194, 178, 255);
    } else if (hovered) {
        paperFill  = sf::Color(250, 245, 228, 255);
        borderCol  = COLOR_RED;
        titleInk   = sf::Color(14, 10, 8, 255);
        marginFill = COLOR_RED;
    }

    drawPanel(target, bounds, paperFill, borderCol, hovered && enabled ? 2.0f : 1.5f);

    // Left key-number strip (1, 2, 3, 4)
    const float indexColW = 48.0f;
    sf::RectangleShape indexBox({indexColW, bounds.size.y - 2.0f});
    indexBox.setPosition({bounds.position.x + 1.0f, bounds.position.y + 1.0f});
    indexBox.setFillColor(marginFill);
    target.draw(indexBox);
    drawRule(target, bounds.position.x + indexColW, bounds.position.y + 1.0f, 1.0f, bounds.size.y - 2.0f, borderCol);

    sf::Text numTxt(uiBold, to_string(optionNumber), 19);
    numTxt.setFillColor(hovered && enabled ? sf::Color(250, 244, 230)
                        : (enabled ? sf::Color(52, 42, 32) : sf::Color(128, 120, 108)));
    centerTextInRect(numTxt, sf::FloatRect(bounds.position, {indexColW, bounds.size.y}));
    target.draw(numTxt);

    // Build concise requirement label if this option is gated or unaffordable (prefix "Needs " once)
    vector<string> reqParts;
    if (choice.minPopularity > 0) reqParts.push_back(to_string(choice.minPopularity) + "%");
    if (choice.minReserves > 0)   reqParts.push_back(formatShortK(choice.minReserves / 1000));

    vector<string> gates;
    if (!reqParts.empty()) {
        string req = "Needs " + reqParts[0];
        for (size_t i = 1; i < reqParts.size(); ++i) {
            req += " · " + reqParts[i];
        }
        gates.push_back(move(req));
    }
    if (city.cityReserves + choice.deltaReserves <= 0 && choice.deltaReserves < 0) {
        gates.push_back("Low Treasury");
    }

    string gateLabel;
    for (size_t i = 0; i < gates.size(); ++i) {
        if (i > 0) gateLabel += " · ";
        gateLabel += gates[i];
    }

    const bool compact = (bounds.size.y <= 72.0f);
    const float textStartX = bounds.position.x + indexColW + 18.0f;
    const float rightPad   = 18.0f;
    const float gateBlockW = gateLabel.empty() ? 0.0f : (measureTextWidth(gateLabel, uiBold, 13) + (enabled ? 24.0f : 42.0f));

    // Graceful Blind Mode: omit stat row completely and vertically center choice text!
    if (hideEffects) {
        const float availW = bounds.size.x - indexColW - 36.0f - gateBlockW;
        sf::Text titleTxt(uiBold, toSfString(choice.choiceText), compact ? 16 : 18);
        titleTxt.setFillColor(titleInk);
        fitTextToWidth(titleTxt, availW, 12);
        const sf::FloatRect tb = titleTxt.getLocalBounds();
        titleTxt.setPosition({
            round(textStartX),
            round(bounds.position.y + (bounds.size.y - tb.size.y) * 0.5f - tb.position.y)
        });
        target.draw(titleTxt);
    } else {
        const float maxTitleW = bounds.size.x - indexColW - 36.0f - gateBlockW;
        drawText(target, choice.choiceText, uiBold, compact ? 16 : 18, titleInk,
                 textStartX, bounds.position.y + (compact ? 8.0f : 12.0f), maxTitleW);

        // Compact icon + number stat pills underneath
        const float pillH = compact ? 22.0f : 24.0f;
        const float pillY = bounds.position.y + (compact ? 38.0f : 48.0f);
        const unsigned int pillFont = compact ? 12 : 13;
        float curX = textStartX;
        bool anyPill = false;

        const sf::Color goodBg(222, 238, 224, 255);
        const sf::Color goodBd(138, 184, 146, 255);
        const sf::Color badBg (244, 224, 220, 255);
        const sf::Color badBd (196, 134, 126, 255);
        const sf::Color goldBg(246, 236, 206, 255);
        const sf::Color goldBd(192, 158, 92, 255);
        const sf::Color goldInk(126, 82, 16, 255);
        const sf::Color muteBg(210, 204, 192, 255);
        const sf::Color muteBd(164, 156, 144, 255);
        const sf::Color muteInk(116, 108, 98, 255);

        if (choice.deltaPopularity != 0) {
            anyPill = true;
            const bool pos = (choice.deltaPopularity > 0);
            const string lbl = (pos ? "+" : "") + to_string(choice.deltaPopularity) + "%";
            curX += drawStatPill(target, assets, "icon_approval", lbl,
                                 enabled ? (pos ? goodBg : badBg) : muteBg,
                                 enabled ? (pos ? goodBd : badBd) : muteBd,
                                 enabled ? (pos ? COLOR_GREEN : COLOR_RED) : muteInk,
                                 curX, pillY, pillH, pillFont) + 8.0f;
        }
        if (choice.deltaReserves != 0) {
            anyPill = true;
            const bool pos = (choice.deltaReserves > 0);
            const string lbl = formatShortCurrencyDelta(choice.deltaReserves);
            curX += drawStatPill(target, assets, "icon_treasury", lbl,
                                 enabled ? (pos ? goodBg : badBg) : muteBg,
                                 enabled ? (pos ? goodBd : badBd) : muteBd,
                                 enabled ? (pos ? COLOR_GREEN : COLOR_RED) : muteInk,
                                 curX, pillY, pillH, pillFont) + 8.0f;
        }
        if (choice.deltaPersonal != 0) {
            anyPill = true;
            const bool pos = (choice.deltaPersonal > 0);
            const string lbl = formatShortCurrencyDelta(choice.deltaPersonal);
            curX += drawStatPill(target, assets, "icon_personal", lbl,
                                 enabled ? (pos ? goldBg : badBg) : muteBg,
                                 enabled ? (pos ? goldBd : badBd) : muteBd,
                                 enabled ? (pos ? goldInk : COLOR_RED) : muteInk,
                                 curX, pillY, pillH, pillFont) + 8.0f;
        }
        if (!anyPill) {
            drawText(target, "No immediate stat change", uiFont, 13, COLOR_INK_MUTED, curX, pillY + 3.0f);
        }
    }

    // Requirement / Lock badge cleanly aligned on the right
    if (!gateLabel.empty()) {
        const float badgeH = 26.0f;
        const float badgeY = round(bounds.position.y + (bounds.size.y - badgeH) * 0.5f);
        const float textW  = measureTextWidth(gateLabel, uiBold, 12);
        const float iconW  = enabled ? 0.0f : 20.0f;
        const float badgeW = 10.0f + iconW + textW + 10.0f;
        const float badgeX = round(bounds.position.x + bounds.size.x - rightPad - badgeW);

        drawPanel(target, sf::FloatRect({badgeX, badgeY}, {badgeW, badgeH}),
                  enabled ? sf::Color(228, 220, 200, 255) : sf::Color(238, 218, 214, 255),
                  enabled ? sf::Color(164, 148, 120, 255) : sf::Color(186, 108, 102, 255), 1.0f);

        if (!enabled) {
            drawFittedSprite(target, assets.getTexture("icon_lock"),
                             sf::FloatRect({badgeX + 6.0f, badgeY + 4.0f}, {18.0f, 18.0f}), 0.0f);
        }
        sf::Text gTxt(uiBold, toSfString(gateLabel), 12);
        gTxt.setFillColor(enabled ? COLOR_INK_MUTED : COLOR_RED);
        const sf::FloatRect gb = gTxt.getLocalBounds();
        gTxt.setPosition({
            round(badgeX + 10.0f + iconW),
            round(badgeY + (badgeH - gb.size.y) * 0.5f - gb.position.y)
        });
        target.draw(gTxt);
    }
}

// Draws a filled horizontal bar (green >= 55%, amber 30-54%, red < 30%).
void StatBar::draw(sf::RenderTarget& target, const sf::Font& font) const {
    drawPanel(target, bounds, sf::Color(20, 16, 13, 255), sf::Color(126, 104, 68, 255), 1.0f);

    const float ratio = (max > 0.0f) ? clamp(value / max, 0.0f, 1.0f) : 0.0f;
    sf::Color barColor(56, 154, 78, 255);
    if (ratio < 0.30f)      barColor = sf::Color(186, 54, 48, 255);
    else if (ratio < 0.55f) barColor = sf::Color(204, 152, 52, 255);

    if (ratio > 0.0f) {
        sf::RectangleShape fill({(bounds.size.x - 4.0f) * ratio, bounds.size.y - 4.0f});
        fill.setPosition({bounds.position.x + 2.0f, bounds.position.y + 2.0f});
        fill.setFillColor(barColor);
        target.draw(fill);
    }

    if (!label.empty()) {
        sf::Text txt(font, label + ": " + to_string(static_cast<int>(round(value))) + "%", 13);
        txt.setFillColor(sf::Color(246, 240, 226, 255));
        centerTextInRect(txt, bounds);
        target.draw(txt);
    }
}

// Draws a clickable desk item (phone or newspaper): shadow, sprite, solid label plate, and alert badge.
void Hotspot::draw(sf::RenderTarget& target, AssetManager& assets, float pulseSeconds) const {
    const sf::Font& uiBold = assets.getUiBoldFont();

    // Contact shadow under the object
    sf::CircleShape shadow(bounds.size.x * 0.44f, 32);
    shadow.setScale({1.0f, 0.22f});
    shadow.setFillColor(hovered ? sf::Color(235, 192, 92, 64) : sf::Color(8, 4, 2, 120));
    shadow.setPosition({bounds.position.x + bounds.size.x * 0.06f, bounds.position.y + bounds.size.y - 25.0f});
    target.draw(shadow);

    // Desk sprite (scales slightly up on hover, shakes periodically when ringing)
    const sf::Texture& tex = assets.getTexture(spriteKey);
    sf::Sprite sprite(tex);
    const sf::Vector2u texSize = tex.getSize();
    if (texSize.x > 0 && texSize.y > 0) {
        const float baseScale = min(bounds.size.x / static_cast<float>(texSize.x),
                                    bounds.size.y / static_cast<float>(texSize.y));
        const float scale = baseScale * (hovered ? 1.05f : 1.0f);
        sprite.setScale({scale, scale});

        float shakeX = 0.0f;
        const bool isPhone = (spriteKey == "phone_ringing" || spriteKey == "phone_idle");
        if (glowing && isPhone && fmod(pulseSeconds, 2.4f) < 0.36f) {
            shakeX = sin(pulseSeconds * 30.0f) * 1.4f;
        }

        sprite.setPosition({
            round(bounds.position.x + (bounds.size.x - static_cast<float>(texSize.x) * scale) * 0.5f + shakeX),
            round(bounds.position.y + (bounds.size.y - static_cast<float>(texSize.y) * scale) * 0.5f)
        });
    }
    target.draw(sprite);

    // Solid label plate below the object
    const sf::FloatRect plateRect({bounds.position.x - 8.0f, bounds.position.y + bounds.size.y + 4.0f},
                                  {bounds.size.x + 16.0f, 28.0f});
    drawPanel(target, plateRect,
              hovered ? sf::Color(54, 40, 30, 255) : COLOR_WOOD_DARK,
              (glowing || hovered) ? sf::Color(228, 188, 96, 255) : COLOR_BRONZE, 1.5f);

    sf::Text capText(uiBold, toSfString(caption), 13);
    capText.setFillColor((glowing || hovered) ? COLOR_GOLD_TEXT : COLOR_LIGHT_TEXT);
    centerTextInRect(capText, plateRect);
    target.draw(capText);

    // Floating alert badge above the object (e.g. "2 Calls" or "URGENT" or "Breaking")
    if (showBadge && !badgeText.empty()) {
        const float bobY = sin(pulseSeconds * (urgentBadge ? 3.8f : 2.2f)) * (urgentBadge ? 2.0f : 1.2f);
        const float badgeW = max(108.0f, measureTextWidth(badgeText, uiBold, 12) + 24.0f);
        const sf::FloatRect badgeRect(
            {round(bounds.position.x + (bounds.size.x - badgeW) * 0.5f), round(bounds.position.y - 22.0f + bobY)},
            {badgeW, 24.0f}
        );
        drawPanel(target, badgeRect,
                  urgentBadge ? sf::Color(156, 26, 22, 255) : COLOR_PAPER,
                  urgentBadge ? sf::Color(246, 214, 126, 255) : COLOR_RED, urgentBadge ? 2.0f : 1.5f);

        sf::Text bText(uiBold, toSfString(badgeText), 12);
        bText.setFillColor(urgentBadge ? sf::Color(252, 246, 232, 255) : COLOR_RED);
        centerTextInRect(bText, badgeRect);
        target.draw(bText);
    }
}

} // namespace UIWidgets
