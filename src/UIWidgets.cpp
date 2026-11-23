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
    sf::Text probe(font, str, size);
    return probe.getLocalBounds().size.x;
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

// Formats a player name into a header like "MAYOR ADAM" (or "OFFICE OF THE MAYOR" if blank).
string formatMayorTitle(const string& rawName) {
    const string cleaned = sanitizeMayorName(rawName);
    if (cleaned.empty() || toUpperAscii(cleaned) == "MAYOR") {
        return "OFFICE OF THE MAYOR";
    }
    return "MAYOR " + toUpperAscii(cleaned);
}

// Formats thousands for chart labels, e.g. 150 -> "$150k", -10 -> "-$10k".
string formatShortK(int amountK) {
    return (amountK < 0) ? ("-$" + to_string(-amountK) + "k") : ("$" + to_string(amountK) + "k");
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
            // A single word wider than the box won't fit on its own line, so break it by character.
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
        string s = text.getString().toAnsiString();
        while (s.size() > 3 && currentWidth() > maxWidth) {
            s.pop_back();
            text.setString(s + "...");
        }
    }
}

void drawText(sf::RenderTarget& target, const string& str,
              const sf::Font& font, unsigned int size, sf::Color color,
              float x, float y, float maxWidth) {
    sf::Text text(font, str, size);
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
    sf::Text text(font, wrapText(str, font, size, maxWidth), size);
    text.setFillColor(color);
    text.setLineSpacing(lineSpacing);
    text.setPosition({round(x), round(y)});
    target.draw(text);
}

void drawCenteredText(sf::RenderTarget& target, const string& str,
                      const sf::Font& font, unsigned int size, sf::Color color,
                      float centerX, float y, float maxWidth) {
    sf::Text text(font, str, size);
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

void drawRightText(sf::RenderTarget& target, const string& str,
                   const sf::Font& font, unsigned int size, sf::Color color,
                   float rightX, float y) {
    sf::Text text(font, str, size);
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

    // Insert commas from right to left every 3 digits, then reverse.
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

// Draws a button using either the paper theme (overlays) or dark wood theme (menus/desk).
void Button::draw(sf::RenderTarget& target, const sf::Font& font, unsigned int charSize) const {
    sf::Color fill;
    sf::Color outline;
    sf::Color textColor;

    if (isPaperStyle) {
        if (!enabled) {
            fill = sf::Color(222, 214, 194, 180);
            outline = sf::Color(155, 142, 120);
            textColor = sf::Color(145, 134, 116);
        } else if (hovered) {
            fill = sf::Color(44, 36, 28, 255);
            outline = sf::Color(24, 18, 14);
            textColor = sf::Color(246, 238, 218);
        } else {
            fill = sf::Color(232, 222, 198, 255);
            outline = sf::Color(58, 48, 36);
            textColor = sf::Color(32, 26, 20);
        }
    } else {
        fill = sf::Color(34, 26, 22, 245);
        outline = sf::Color(172, 140, 82);
        textColor = sf::Color(242, 234, 214);

        if (!enabled) {
            fill = sf::Color(28, 24, 22, 220);
            outline = sf::Color(108, 96, 80);
            textColor = sf::Color(172, 164, 150);
        } else if (isReadyAction) {
            fill = hovered ? sf::Color(36, 98, 52, 255) : sf::Color(26, 76, 40, 250);
            outline = hovered ? sf::Color(250, 222, 128) : sf::Color(224, 186, 94);
            textColor = sf::Color(252, 246, 226);
        } else if (isDanger) {
            fill = hovered ? sf::Color(128, 32, 28, 250) : sf::Color(86, 24, 22, 242);
            outline = hovered ? sf::Color(235, 188, 98) : sf::Color(185, 96, 82);
            textColor = sf::Color(250, 238, 225);
        } else if (hovered) {
            fill = sf::Color(56, 42, 32, 252);
            outline = sf::Color(228, 188, 102);
            textColor = sf::Color(255, 248, 228);
        }
    }

    drawPanel(target, bounds, fill, outline, (hovered || isReadyAction) && enabled ? 2.5f : 1.5f);

    const float padX = 14.0f;
    const string wrapped = wrapText(label, font, charSize, bounds.size.x - padX * 2.0f);
    sf::Text text(font, wrapped, charSize);
    text.setFillColor(textColor);
    centerTextInRect(text, bounds);
    target.draw(text);
}

// Draws a policy option card during a phone call: Roman numeral on the left,
// choice text on top, stat previews on the bottom, and a [LOCKED] tag if unaffordable.
void ChoiceCard::draw(sf::RenderTarget& target, AssetManager& assets, const CityState& city,
                      bool hideEffects) const {
    const sf::Font& font   = assets.getSerifFont();
    const sf::Font& bold   = assets.getSerifBoldFont();
    const sf::Font& italic = assets.getSerifItalicFont();

    sf::Color paperFill(236, 228, 206, 255);
    sf::Color borderCol(118, 98, 72);
    sf::Color titleInk = COLOR_INK;
    sf::Color marginFill(218, 206, 178, 255);

    if (!enabled) {
        paperFill  = sf::Color(212, 205, 190, 225);
        borderCol  = sf::Color(145, 136, 122);
        titleInk   = sf::Color(118, 110, 98);
        marginFill = sf::Color(198, 190, 175, 225);
    } else if (hovered) {
        paperFill  = sf::Color(248, 242, 224, 255);
        borderCol  = COLOR_RED;
        titleInk   = sf::Color(14, 10, 8);
        marginFill = COLOR_RED;
    }

    drawPanel(target, bounds, paperFill, borderCol, hovered && enabled ? 2.0f : 1.0f);

    // Left strip showing option number (I, II, III, IV)
    const float indexColW = 52.0f;
    sf::RectangleShape indexBox({indexColW, bounds.size.y - 2.0f});
    indexBox.setPosition({bounds.position.x + 1.0f, bounds.position.y + 1.0f});
    indexBox.setFillColor(marginFill);
    target.draw(indexBox);
    drawRule(target, bounds.position.x + indexColW, bounds.position.y + 1.0f, 1.0f, bounds.size.y - 2.0f, borderCol);

    static constexpr const char* ROMAN_NUMERALS[] = { "I", "II", "III", "IV" };
    const string numStr = (optionNumber >= 1 && optionNumber <= 4)
        ? string(ROMAN_NUMERALS[optionNumber - 1]) : to_string(optionNumber);

    sf::Text numTxt(bold, numStr, 20);
    numTxt.setFillColor(hovered && enabled ? sf::Color(248, 240, 224)
                        : (enabled ? sf::Color(48, 38, 28) : sf::Color(125, 116, 104)));
    centerTextInRect(numTxt, sf::FloatRect(bounds.position, {indexColW, bounds.size.y}));
    target.draw(numTxt);

    // Choice text on the top row (slightly tighter layout when 4 choices are shown)
    const bool compact = (bounds.size.y <= 70.0f);
    const float textStartX = bounds.position.x + indexColW + 18.0f;
    const float maxTitleW  = bounds.size.x - indexColW - 34.0f;
    drawText(target, choice.choiceText, bold, compact ? 16 : 18, titleInk,
             textStartX, bounds.position.y + (compact ? 7.0f : 10.0f), maxTitleW);
    drawRule(target, textStartX, bounds.position.y + (compact ? 34.0f : 42.0f),
             maxTitleW, 1.0f, sf::Color(188, 174, 148));

    // Stat preview line on the bottom row (hidden in Blind Mode)
    float curX = textStartX;
    const float ledgerY = bounds.position.y + (compact ? 39.0f : 48.0f);
    auto drawSeg = [&](const string& text, sf::Color col, const sf::Font& fnt) {
        sf::Text seg(fnt, text, compact ? 13 : 14);
        seg.setFillColor(enabled ? col : sf::Color(125, 118, 108));
        seg.setPosition({round(curX), round(ledgerY)});
        target.draw(seg);
        const sf::FloatRect segBounds = seg.getLocalBounds();
        curX += segBounds.size.x + segBounds.position.x;
    };

    const sf::Color inkGold(124, 82, 18);
    drawSeg("Effects:  ", COLOR_INK_MUTED, bold);

    if (hideEffects) {
        drawSeg("[Hidden in Blind Mode]", COLOR_INK_MUTED, italic);
    } else {
        bool any = false;
        if (choice.deltaPopularity != 0) {
            any = true;
            const bool pos = (choice.deltaPopularity > 0);
            drawSeg(string("Approval ") + (pos ? "+" : "") + to_string(choice.deltaPopularity) + "%",
                    pos ? COLOR_GREEN : COLOR_RED, bold);
        }
        if (choice.deltaReserves != 0) {
            if (any) drawSeg("   |   ", COLOR_INK_MUTED, font);
            any = true;
            drawSeg("Treasury " + formatCurrency(choice.deltaReserves, true),
                    choice.deltaReserves > 0 ? COLOR_GREEN : COLOR_RED, bold);
        }
        if (choice.deltaPersonal != 0) {
            if (any) drawSeg("   |   ", COLOR_INK_MUTED, font);
            any = true;
            drawSeg("Personal " + formatCurrency(choice.deltaPersonal, true),
                    choice.deltaPersonal > 0 ? inkGold : COLOR_RED, bold);
        }
        if (!any) {
            drawSeg("No immediate money or approval change", COLOR_INK_MUTED, italic);
        }
    }

    // Requirement or [LOCKED] tag on the right; moves to the top row if the bottom row is too wide.
    vector<string> gates;
    if (choice.minPopularity > 0) gates.push_back("Needs " + to_string(choice.minPopularity) + "% Approval");
    if (choice.minReserves > 0)   gates.push_back("Needs " + formatCurrency(choice.minReserves) + " Treasury");
    if (city.cityReserves + choice.deltaReserves <= 0 && choice.deltaReserves < 0) {
        gates.push_back("Not enough Treasury");
    }

    if (!gates.empty()) {
        string gateText = enabled ? "[" : "[LOCKED: ";
        for (size_t i = 0; i < gates.size(); ++i) {
            if (i > 0) gateText += ", ";
            gateText += gates[i];
        }
        gateText += "]";

        const float rightX = bounds.position.x + bounds.size.x - 16.0f;
        const float gateW  = measureTextWidth(gateText, bold, 13);
        const float gateY  = (rightX - gateW > curX + 16.0f) ? (ledgerY + 1.0f) : (bounds.position.y + 11.0f);
        drawRightText(target, gateText, bold, 13, enabled ? COLOR_INK_MUTED : COLOR_RED, rightX, gateY);
    }
}

// Draws a filled horizontal bar (green >= 55%, amber 30-54%, red < 30%).
void StatBar::draw(sf::RenderTarget& target, const sf::Font& font) const {
    drawPanel(target, bounds, sf::Color(18, 14, 12, 240), sf::Color(128, 106, 68), 1.0f);

    const float ratio = (max > 0) ? clamp(static_cast<float>(value) / static_cast<float>(max), 0.0f, 1.0f) : 0.0f;
    sf::Color barColor(62, 148, 78);
    if (ratio < 0.30f)      barColor = sf::Color(178, 52, 48);
    else if (ratio < 0.55f) barColor = sf::Color(192, 144, 52);

    if (ratio > 0.0f) {
        sf::RectangleShape fill({(bounds.size.x - 4.0f) * ratio, bounds.size.y - 4.0f});
        fill.setPosition({bounds.position.x + 2.0f, bounds.position.y + 2.0f});
        fill.setFillColor(barColor);
        target.draw(fill);
    }

    if (!label.empty()) {
        sf::Text txt(font, label + ": " + to_string(value) + "%", 14);
        txt.setFillColor(sf::Color(244, 238, 224));
        centerTextInRect(txt, bounds);
        target.draw(txt);
    }
}

// Draws a clickable desk item (phone or newspaper): shadow, sprite, label plate, and floating badge.
void Hotspot::draw(sf::RenderTarget& target, AssetManager& assets, float pulseSeconds) const {
    // Contact shadow under the object (turns golden when hovered)
    sf::CircleShape shadow(bounds.size.x * 0.44f, 32);
    shadow.setScale({1.0f, 0.22f});
    shadow.setFillColor(hovered ? sf::Color(235, 192, 92, 48) : sf::Color(8, 4, 2, 110));
    shadow.setPosition({bounds.position.x + bounds.size.x * 0.06f, bounds.position.y + bounds.size.y - 25.0f});
    target.draw(shadow);

    // Desk sprite (scales slightly up on hover, and shakes briefly when the phone rings)
    const sf::Texture& tex = assets.getTexture(spriteKey);
    sf::Sprite sprite(tex);
    const sf::Vector2u texSize = tex.getSize();
    if (texSize.x > 0 && texSize.y > 0) {
        const float baseScale = min(bounds.size.x / static_cast<float>(texSize.x),
                                    bounds.size.y / static_cast<float>(texSize.y));
        const float scale = baseScale * (hovered ? 1.045f : 1.0f);
        sprite.setScale({scale, scale});

        float shakeX = 0.0f;
        if (glowing && spriteKey == "phone_idle" && fmod(pulseSeconds, 2.8f) < 0.35f) {
            shakeX = sin(pulseSeconds * 26.0f) * 0.8f;
        }

        sprite.setPosition({
            round(bounds.position.x + (bounds.size.x - static_cast<float>(texSize.x) * scale) * 0.5f + shakeX),
            round(bounds.position.y + (bounds.size.y - static_cast<float>(texSize.y) * scale) * 0.5f)
        });
    }
    target.draw(sprite);

    // Label plate below the object
    const sf::FloatRect plateRect({bounds.position.x - 8.0f, bounds.position.y + bounds.size.y + 4.0f},
                                  {bounds.size.x + 16.0f, 28.0f});
    drawPanel(target, plateRect,
              hovered ? sf::Color(52, 38, 28, 248) : sf::Color(26, 20, 16, 238),
              (glowing || hovered) ? sf::Color(224, 184, 92) : sf::Color(142, 116, 68), 1.5f);

    sf::Text capText(assets.getSerifBoldFont(), caption, 13);
    capText.setFillColor((glowing || hovered) ? sf::Color(250, 234, 184) : COLOR_LIGHT_TEXT);
    centerTextInRect(capText, plateRect);
    target.draw(capText);

    // Floating alert badge above the object (e.g. "RINGING (2)" or "BREAKING!")
    if (showBadge && !badgeText.empty()) {
        const float bobY = sin(pulseSeconds * (urgentBadge ? 3.4f : 2.0f)) * (urgentBadge ? 1.8f : 1.0f);
        const float badgeW = max(112.0f, measureTextWidth(badgeText, assets.getSerifBoldFont(), 12) + 24.0f);
        const sf::FloatRect badgeRect(
            {round(bounds.position.x + (bounds.size.x - badgeW) * 0.5f), round(bounds.position.y - 20.0f + bobY)},
            {badgeW, 24.0f}
        );
        drawPanel(target, badgeRect,
                  urgentBadge ? sf::Color(156, 24, 22, 252) : COLOR_PAPER,
                  urgentBadge ? sf::Color(248, 214, 128) : COLOR_RED, urgentBadge ? 2.0f : 1.5f);

        sf::Text bText(assets.getSerifBoldFont(), badgeText, 12);
        bText.setFillColor(urgentBadge ? sf::Color(252, 244, 224) : COLOR_RED);
        centerTextInRect(bText, badgeRect);
        target.draw(bText);
    }
}

} // namespace UIWidgets
