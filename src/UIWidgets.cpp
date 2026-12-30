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

// Creates an sf::Text rasterized at 2x font size scaled down by 0.5x so text stays
// razor-sharp in 1080p/1440p fullscreen while keeping 1280x720 virtual coordinates.
sf::Text makeCrispText(const sf::Font& font, const string& str,
                       unsigned int size, sf::Color color) {
    sf::Text text(font, toSfString(str), size * 2);
    text.setScale({0.5f, 0.5f});
    text.setFillColor(color);
    return text;
}

// Measures how wide a string will be in virtual 1280x720 pixels for a given font and size.
static float measureTextWidth(const string& str, const sf::Font& font, unsigned int size) {
    if (str.empty()) {
        return 0.0f;
    }
    const sf::Text probe = makeCrispText(font, str, size);
    const sf::FloatRect b = probe.getLocalBounds();
    return (b.size.x + b.position.x) * probe.getScale().x;
}

// Centers the text in the box. We subtract the scaled bounds offset because SFML text
// does not start at (0, 0) relative to its position, and crisp text uses a 0.5x scale.
static void centerTextInRect(sf::Text& text, sf::FloatRect rect) {
    const sf::FloatRect textBounds = text.getLocalBounds();
    const sf::Vector2f scale       = text.getScale();
    text.setPosition({
        round(rect.position.x + (rect.size.x - textBounds.size.x * scale.x) * 0.5f - textBounds.position.x * scale.x),
        round(rect.position.y + (rect.size.y - textBounds.size.y * scale.y) * 0.5f - textBounds.position.y * scale.y)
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

// Strips the internal "[INVESTIGATIVE DESK] " prefix stored on rumor headlines.
string stripRumorPrefix(const string& headline) {
    const string prefix = "[INVESTIGATIVE DESK] ";
    if (headline.starts_with(prefix)) {
        return headline.substr(prefix.size());
    }
    return headline;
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
    const float scaleX = text.getScale().x;
    const unsigned int step = (scaleX < 0.75f) ? 2u : 1u;
    const unsigned int scaledMin = (scaleX < 0.75f) ? (minSize * 2u) : minSize;
    auto currentWidth = [&]() {
        const sf::FloatRect b = text.getLocalBounds();
        return (b.size.x + b.position.x) * scaleX;
    };

    unsigned int size = text.getCharacterSize();
    while (size > scaledMin && currentWidth() > maxWidth) {
        size = (size > step) ? (size - step) : scaledMin;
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
    sf::Text text = makeCrispText(font, str, size, color);
    if (maxWidth > 0.0f) {
        fitTextToWidth(text, maxWidth, 10);
    }
    text.setPosition({round(x), round(y)});
    target.draw(text);
}

void drawWrappedText(sf::RenderTarget& target, const string& str,
                     const sf::Font& font, unsigned int size, sf::Color color,
                     float x, float y, float maxWidth, float lineSpacing) {
    sf::Text text = makeCrispText(font, wrapText(str, font, size, maxWidth), size, color);
    text.setLineSpacing(lineSpacing);
    text.setPosition({round(x), round(y)});
    target.draw(text);
}

void drawCenteredText(sf::RenderTarget& target, const string& str,
                      const sf::Font& font, unsigned int size, sf::Color color,
                      float centerX, float y, float maxWidth) {
    sf::Text text = makeCrispText(font, str, size, color);
    if (maxWidth > 0.0f) {
        fitTextToWidth(text, maxWidth, 10);
    }
    const sf::FloatRect bounds = text.getLocalBounds();
    const float scaleX = text.getScale().x;
    text.setPosition({
        round(centerX - (bounds.size.x * 0.5f + bounds.position.x) * scaleX),
        round(y)
    });
    target.draw(text);
}

void drawCenteredWrappedText(sf::RenderTarget& target, const string& str,
                             const sf::Font& font, unsigned int size, sf::Color color,
                             float centerX, float y, float maxWidth, float lineSpacing) {
    const string wrapped = wrapText(str, font, size, maxWidth);
    const float stepY = round(font.getLineSpacing(size * 2) * 0.5f * lineSpacing);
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
    sf::Text text = makeCrispText(font, str, size, color);
    const sf::FloatRect bounds = text.getLocalBounds();
    const float scaleX = text.getScale().x;
    text.setPosition({
        round(rightX - (bounds.size.x + bounds.position.x) * scaleX),
        round(y)
    });
    target.draw(text);
}

// Scales a texture to fit inside frame without stretching, keeping it centered.
void drawFittedSprite(sf::RenderTarget& target, const sf::Texture& tex,
                      sf::FloatRect frame, float padding, float rotationDegrees) {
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

    if (rotationDegrees != 0.0f) {
        sprite.setOrigin({static_cast<float>(texSize.x) * 0.5f, static_cast<float>(texSize.y) * 0.5f});
        sprite.setRotation(sf::degrees(rotationDegrees));
        sprite.setPosition({
            round(frame.position.x + frame.size.x * 0.5f),
            round(frame.position.y + frame.size.y * 0.5f)
        });
    } else {
        sprite.setPosition({
            round(frame.position.x + (frame.size.x - drawW) * 0.5f),
            round(frame.position.y + (frame.size.y - drawH) * 0.5f)
        });
    }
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

void drawVerticalRule(sf::RenderTarget& target, float x, float y, float height,
                      float thickness, sf::Color color) {
    sf::RectangleShape line({thickness, height});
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
        } else if (isActive) {
            fill = hovered ? sf::Color(60, 44, 34, 255) : sf::Color(46, 34, 26, 255);
            outline = COLOR_RED;
            textColor = COLOR_GOLD_TEXT;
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

    if (customFill)      fill      = *customFill;
    if (customOutline)   outline   = *customOutline;
    if (customTextColor) textColor = *customTextColor;

    drawPanel(target, bounds, fill, outline, (hovered || isReadyAction || isActive) && enabled ? 2.0f : 1.5f);

    const float padX = 12.0f;
    sf::Text text = makeCrispText(font, label, charSize, textColor);
    fitTextToWidth(text, bounds.size.x - padX * 2.0f, 10);
    centerTextInRect(text, bounds);
    target.draw(text);
}

// Draws one clean inline icon + colored number cue inside a ChoiceCard (no nested border box).
static float drawInlineStat(sf::RenderTarget& target, AssetManager& assets,
                            const string& iconKey, const string& label,
                            sf::Color textCol, float x, float y, float rowHeight,
                            unsigned int fontSize, bool muted) {
    const sf::Font& uiBold = assets.getUiBoldFont();
    const float iconDim = rowHeight - 2.0f;
    const sf::Texture& tex = assets.getTexture(iconKey);
    const sf::Vector2u texSize = tex.getSize();
    if (texSize.x > 0 && texSize.y > 0) {
        const float iconScale = iconDim / static_cast<float>(max(texSize.x, texSize.y));
        sf::Sprite spr(tex);
        spr.setScale({iconScale, iconScale});
        spr.setPosition({round(x), round(y + (rowHeight - static_cast<float>(texSize.y) * iconScale) * 0.5f)});
        if (muted) {
            spr.setColor(sf::Color(180, 174, 162, 165));
        }
        target.draw(spr);
    }

    sf::Text txt = makeCrispText(uiBold, label, fontSize, textCol);
    const sf::FloatRect textBounds = txt.getLocalBounds();
    const sf::Vector2f textScale   = txt.getScale();
    txt.setPosition({
        round(x + iconDim + 5.0f),
        round(y + (rowHeight - textBounds.size.y * textScale.y) * 0.5f - textBounds.position.y * textScale.y)
    });
    target.draw(txt);
    return iconDim + 5.0f + (textBounds.size.x + textBounds.position.x) * textScale.x;
}

// Builds a short requirement or affordability tag for a ChoiceCard's right-hand badge.
string buildChoiceGateLabel(const ChoiceData& choice, const CityState& city) {
    vector<string> reqParts;
    if (choice.minPopularity > 0) reqParts.push_back(to_string(choice.minPopularity) + "% Approval");
    if (choice.minReserves > 0)   reqParts.push_back(formatShortK(choice.minReserves / 1000) + " Treasury");

    const bool requirementsMet = city.meetsRequirements(choice);
    vector<string> gates;
    if (!reqParts.empty()) {
        string req = (requirementsMet ? "Min: " : "Needs ") + reqParts[0];
        for (size_t i = 1; i < reqParts.size(); ++i) {
            req += ", " + reqParts[i];
        }
        gates.push_back(move(req));
    }
    if (city.cityReserves + choice.deltaReserves <= 0 && choice.deltaReserves < 0) {
        gates.push_back("Too costly");
    }

    string gateLabel;
    for (size_t i = 0; i < gates.size(); ++i) {
        if (i > 0) gateLabel += "  |  ";
        gateLabel += gates[i];
    }
    return gateLabel;
}

// Draws the inline stat delta row (approval, treasury, personal cash) under a ChoiceCard's title.
static void drawChoiceStatRow(sf::RenderTarget& target, AssetManager& assets,
                              const ChoiceData& choice, bool enabled,
                              float startX, float rowY, bool compact) {
    const sf::Font& uiFont = assets.getUiFont();
    const float statH = compact ? 20.0f : 22.0f;
    const unsigned int statFont = compact ? 13 : 14;
    const float statGap = 20.0f;
    float curX = startX;
    bool anyStat = false;

    const sf::Color goldInk(134, 84, 14, 255);
    const sf::Color muteInk(122, 114, 102, 255);

    if (choice.deltaPopularity != 0) {
        anyStat = true;
        const bool pos = (choice.deltaPopularity > 0);
        const string lbl = (pos ? "+" : "") + to_string(choice.deltaPopularity) + "%";
        curX += drawInlineStat(target, assets, "icon_approval", lbl,
                               enabled ? (pos ? COLOR_GREEN : COLOR_RED) : muteInk,
                               curX, rowY, statH, statFont, !enabled) + statGap;
    }
    if (choice.deltaReserves != 0) {
        anyStat = true;
        const bool pos = (choice.deltaReserves > 0);
        const string lbl = formatShortCurrencyDelta(choice.deltaReserves);
        curX += drawInlineStat(target, assets, "icon_treasury", lbl,
                               enabled ? (pos ? COLOR_GREEN : COLOR_RED) : muteInk,
                               curX, rowY, statH, statFont, !enabled) + statGap;
    }
    if (choice.deltaPersonal != 0) {
        anyStat = true;
        const bool pos = (choice.deltaPersonal > 0);
        const string lbl = formatShortCurrencyDelta(choice.deltaPersonal);
        curX += drawInlineStat(target, assets, "icon_personal", lbl,
                               enabled ? (pos ? goldInk : COLOR_RED) : muteInk,
                               curX, rowY, statH, statFont, !enabled) + statGap;
    }
    if (!anyStat) {
        drawText(target, "No immediate stat change", uiFont, 13, COLOR_INK_MUTED, curX, rowY + 2.0f);
    }
}

// Draws the requirement / lock pill aligned to the right edge of a ChoiceCard.
static void drawChoiceGateBadge(sf::RenderTarget& target, AssetManager& assets,
                                sf::FloatRect bounds, const string& gateLabel, bool enabled) {
    const sf::Font& uiBold = assets.getUiBoldFont();
    const float rightPad = 18.0f;
    const float badgeH = 26.0f;
    const float badgeY = round(bounds.position.y + (bounds.size.y - badgeH) * 0.5f);
    const float textW  = measureTextWidth(gateLabel, uiBold, 12);
    const float iconW  = enabled ? 0.0f : 20.0f;
    const float badgeW = 10.0f + iconW + textW + 10.0f;
    const float badgeX = round(bounds.position.x + bounds.size.x - rightPad - badgeW);

    drawPanel(target, sf::FloatRect({badgeX, badgeY}, {badgeW, badgeH}),
              enabled ? sf::Color(232, 224, 204, 255) : sf::Color(240, 220, 216, 255),
              enabled ? sf::Color(168, 152, 122, 255) : sf::Color(186, 108, 102, 255), 1.0f);

    if (!enabled) {
        drawFittedSprite(target, assets.getTexture("icon_lock"),
                         sf::FloatRect({badgeX + 6.0f, badgeY + 4.0f}, {18.0f, 18.0f}), 0.0f);
    }
    sf::Text gTxt = makeCrispText(uiBold, gateLabel, 12, enabled ? COLOR_INK_MUTED : COLOR_RED);
    const sf::FloatRect gateBounds = gTxt.getLocalBounds();
    const float scaleY = gTxt.getScale().y;
    gTxt.setPosition({
        round(badgeX + 10.0f + iconW),
        round(badgeY + (badgeH - gateBounds.size.y * scaleY) * 0.5f - gateBounds.position.y * scaleY)
    });
    target.draw(gTxt);
}

// Draws a 1950s typed policy memo strip: numbered tab, crisp choice text,
// clean inline stat cues underneath, and Blind Mode (omits stat row & centers text).
void ChoiceCard::draw(sf::RenderTarget& target, AssetManager& assets, const CityState& city,
                      bool hideEffects) const {
    const sf::Font& uiBold = assets.getUiBoldFont();

    sf::Color paperFill(242, 234, 214, 255);
    sf::Color borderCol(142, 122, 92, 255);
    sf::Color titleInk = COLOR_INK;
    sf::Color marginFill(226, 214, 188, 255);

    if (!enabled) {
        paperFill  = sf::Color(218, 211, 196, 255);
        borderCol  = sf::Color(156, 146, 130, 255);
        titleInk   = sf::Color(122, 114, 102, 255);
        marginFill = sf::Color(204, 196, 180, 255);
    } else if (hovered) {
        paperFill  = sf::Color(251, 246, 230, 255);
        borderCol  = COLOR_RED;
        titleInk   = sf::Color(14, 10, 8, 255);
        marginFill = COLOR_RED;
    }

    drawPanel(target, bounds, paperFill, borderCol, hovered && enabled ? 2.0f : 1.0f);

    // Left key-number tab (1, 2, 3, 4)
    const float indexColW = 46.0f;
    sf::RectangleShape indexBox({indexColW, bounds.size.y - 2.0f});
    indexBox.setPosition({bounds.position.x + 1.0f, bounds.position.y + 1.0f});
    indexBox.setFillColor(marginFill);
    target.draw(indexBox);
    drawVerticalRule(target, bounds.position.x + indexColW, bounds.position.y + 1.0f,
                     bounds.size.y - 2.0f, 1.0f, borderCol);

    sf::Text numTxt = makeCrispText(
        uiBold, to_string(optionNumber), 19,
        hovered && enabled ? sf::Color(250, 244, 230)
                           : (enabled ? sf::Color(52, 42, 32) : sf::Color(132, 124, 112))
    );
    centerTextInRect(numTxt, sf::FloatRect(bounds.position, {indexColW, bounds.size.y}));
    target.draw(numTxt);

    const string gateLabel = buildChoiceGateLabel(choice, city);
    const bool compact = (bounds.size.y <= 72.0f);
    const float textStartX = bounds.position.x + indexColW + 18.0f;
    const float gateBlockW = gateLabel.empty()
        ? 0.0f
        : (measureTextWidth(gateLabel, uiBold, 12) + (enabled ? 24.0f : 44.0f));
    const float maxTitleW = bounds.size.x - indexColW - 36.0f - gateBlockW;

    if (hideEffects) {
        sf::Text titleTxt = makeCrispText(uiBold, choice.choiceText, compact ? 16 : 18, titleInk);
        fitTextToWidth(titleTxt, maxTitleW, 12);
        const sf::FloatRect textBounds = titleTxt.getLocalBounds();
        const float scaleY = titleTxt.getScale().y;
        titleTxt.setPosition({
            round(textStartX),
            round(bounds.position.y + (bounds.size.y - textBounds.size.y * scaleY) * 0.5f - textBounds.position.y * scaleY)
        });
        target.draw(titleTxt);
    } else {
        drawText(target, choice.choiceText, uiBold, compact ? 16 : 18, titleInk,
                 textStartX, bounds.position.y + (compact ? 9.0f : 13.0f), maxTitleW);
        drawChoiceStatRow(target, assets, choice, enabled,
                          textStartX, bounds.position.y + (compact ? 38.0f : 48.0f), compact);
    }

    if (!gateLabel.empty()) {
        drawChoiceGateBadge(target, assets, bounds, gateLabel, enabled);
    }
}

// Draws a filled horizontal bar (green >= 55%, amber 30-54%, red < 30%) with optional goal tick.
void StatBar::draw(sf::RenderTarget& target, const sf::Font& font) const {
    drawPanel(target, bounds, sf::Color(18, 14, 11, 255), sf::Color(116, 94, 60, 255), 1.0f);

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

    // Subtle brass tick showing a target threshold (e.g. 55% re-election line)
    if (targetMark > 0.0f && max > 0.0f) {
        const float markRatio = clamp(targetMark / max, 0.0f, 1.0f);
        const float markX = round(bounds.position.x + 2.0f + (bounds.size.x - 4.0f) * markRatio);
        drawVerticalRule(target, markX, bounds.position.y - 2.0f, bounds.size.y + 4.0f,
                         2.0f, COLOR_GOLD_TEXT);
    }

    if (!label.empty()) {
        sf::Text txt = makeCrispText(
            font, label + ": " + to_string(static_cast<int>(round(value))) + "%",
            13, sf::Color(246, 240, 226, 255)
        );
        centerTextInRect(txt, bounds);
        target.draw(txt);
    }
}

// Draws a clickable desk prop (phone, orders folder, or newspaper): grounded contact shadow,
// smooth hover lift, crisp walnut-and-brass nameplate, and optional floating alert tag.
void Hotspot::draw(sf::RenderTarget& target, AssetManager& assets, float pulseSeconds) const {
    const sf::Font& uiBold = assets.getUiBoldFont();

    // Grounded contact shadow on the mahogany desk
    sf::CircleShape shadow(bounds.size.x * 0.44f, 32);
    shadow.setScale({1.0f, 0.20f});
    shadow.setFillColor(hovered ? sf::Color(235, 192, 92, 74) : sf::Color(8, 4, 2, 132));
    shadow.setPosition({bounds.position.x + bounds.size.x * 0.06f, bounds.position.y + bounds.size.y - 20.0f});
    target.draw(shadow);

    // Desk sprite (gentle lift & scale on hover, periodic ring shake for active phone)
    const sf::Texture& tex = assets.getTexture(spriteKey);
    sf::Sprite sprite(tex);
    const sf::Vector2u texSize = tex.getSize();
    if (texSize.x > 0 && texSize.y > 0) {
        const float baseScale = min(bounds.size.x / static_cast<float>(texSize.x),
                                    bounds.size.y / static_cast<float>(texSize.y));
        const float scale = baseScale * (hovered ? 1.045f : 1.0f);
        sprite.setScale({scale, scale});

        float shakeX = 0.0f;
        const bool isPhone = (spriteKey == "phone_ringing" || spriteKey == "phone_idle");
        if (glowing && isPhone && fmod(pulseSeconds, 2.4f) < 0.36f) {
            shakeX = sin(pulseSeconds * 30.0f) * 1.5f;
        }
        const float hoverLiftY = hovered ? -4.0f : 0.0f;
        const float drawW = static_cast<float>(texSize.x) * scale;
        const float drawH = static_cast<float>(texSize.y) * scale;
        const float leftX = round(bounds.position.x + (bounds.size.x - drawW) * 0.5f + shakeX);
        const float topY  = round(bounds.position.y + bounds.size.y - drawH - 8.0f + hoverLiftY);

        sprite.setColor(tint);
        if (rotationDegrees != 0.0f) {
            sprite.setOrigin({static_cast<float>(texSize.x) * 0.5f, static_cast<float>(texSize.y) * 0.5f});
            sprite.setRotation(sf::degrees(rotationDegrees));
            sprite.setPosition({leftX + drawW * 0.5f, topY + drawH * 0.5f});
        } else {
            // Anchor each prop near the bottom of its footprint so shorter objects (like the newspaper)
            // rest directly on their contact shadow instead of floating in mid-air.
            sprite.setPosition({leftX, topY});
        }
    }
    target.draw(sprite);

    // Sleek walnut-and-brass nameplate directly under the prop
    const sf::FloatRect plateRect({bounds.position.x - 4.0f, bounds.position.y + bounds.size.y + 4.0f},
                                  {bounds.size.x + 8.0f, 28.0f});
    drawPanel(target, plateRect,
              hovered ? sf::Color(54, 40, 28, 255) : sf::Color(24, 18, 14, 245),
              (glowing || hovered) ? sf::Color(228, 188, 96, 255) : COLOR_BRONZE,
              hovered ? 1.8f : 1.2f);

    sf::Text capText = makeCrispText(uiBold, caption, 13, (glowing || hovered) ? COLOR_GOLD_TEXT : COLOR_LIGHT_TEXT);
    fitTextToWidth(capText, plateRect.size.x - 14.0f, 10);
    centerTextInRect(capText, plateRect);
    target.draw(capText);

    // Floating alert tag above the prop (e.g. "2 Calls", "URGENT", "Ready", "Breaking!")
    if (showBadge && !badgeText.empty()) {
        const float bobY = sin(pulseSeconds * (urgentBadge ? 3.8f : 2.2f)) * (urgentBadge ? 2.0f : 1.2f);
        const float badgeW = max(98.0f, measureTextWidth(badgeText, uiBold, 12) + 22.0f);
        const sf::FloatRect badgeRect(
            {round(bounds.position.x + (bounds.size.x - badgeW) * 0.5f), round(bounds.position.y - 24.0f + bobY)},
            {badgeW, 24.0f}
        );
        drawPanel(target, badgeRect,
                  urgentBadge ? sf::Color(156, 26, 22, 255) : COLOR_PAPER,
                  urgentBadge ? sf::Color(246, 214, 126, 255) : COLOR_RED, urgentBadge ? 2.0f : 1.5f);

        sf::Text bText = makeCrispText(uiBold, badgeText, 12,
                                       urgentBadge ? sf::Color(252, 246, 232, 255) : COLOR_RED);
        centerTextInRect(bText, badgeRect);
        target.draw(bText);
    }
}

} // namespace UIWidgets
