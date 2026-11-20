#include "UIWidgets.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include <vector>

using namespace std;

namespace UIWidgets {

namespace {
    // Measures the pixel width of a string using real glyph metrics for the chosen font and size.
    float measureTextWidth(const string& str, const sf::Font& font, unsigned int size) {
        if (str.empty()) {
            return 0.0f;
        }
        sf::Text probe(font, str, size);
        return probe.getLocalBounds().size.x;
    }

    // Positions an sf::Text so its visual bounding box sits dead-center inside `rect`.
    void centerTextInRect(sf::Text& text, sf::FloatRect rect) {
        const sf::FloatRect tb = text.getLocalBounds();
        text.setPosition({
            round(rect.position.x + (rect.size.x - tb.size.x) * 0.5f - tb.position.x),
            round(rect.position.y + (rect.size.y - tb.size.y) * 0.5f - tb.position.y)
        });
    }
} // namespace

// Inserts line breaks so text fits inside `maxWidth` pixels using real glyph widths
// rather than guessing a fixed character limit. Preserves explicit '\n' paragraphs.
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
            // Split an extra-long single word character-by-character if it alone exceeds maxWidth.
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

// Shrinks a single-line sf::Text down to `minSize` until it fits inside `maxWidth`,
// and trims with "..." as a last resort so titles never overflow their box.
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

// Scales a texture proportionally inside `frame` (preserving aspect ratio) and centers it.
void drawFittedSprite(sf::RenderTarget& target, const sf::Texture& tex,
                      sf::FloatRect frame, float padding) {
    const sf::Vector2u sz = tex.getSize();
    if (sz.x == 0 || sz.y == 0) {
        return;
    }

    const float availW = max(1.0f, frame.size.x - padding * 2.0f);
    const float availH = max(1.0f, frame.size.y - padding * 2.0f);
    const float scale = min(availW / static_cast<float>(sz.x),
                            availH / static_cast<float>(sz.y));

    sf::Sprite sprite(tex);
    sprite.setScale({scale, scale});
    const float drawW = static_cast<float>(sz.x) * scale;
    const float drawH = static_cast<float>(sz.y) * scale;
    sprite.setPosition({
        round(frame.position.x + (frame.size.x - drawW) * 0.5f),
        round(frame.position.y + (frame.size.y - drawH) * 0.5f)
    });
    target.draw(sprite);
}

// Formats an integer dollar amount with commas (e.g., 150000 -> "$150,000", -4000 -> "-$4,000").
string formatCurrency(int amount, bool showPlus) {
    const bool negative = (amount < 0);
    const long long absVal = llabs(static_cast<long long>(amount));
    const string digits = to_string(absVal);

    // Walk digits right-to-left so commas land cleanly every 3 digits, then reverse.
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

void Button::draw(sf::RenderTarget& target, const sf::Font& font, unsigned int charSize) const {
    sf::Color fill;
    sf::Color outline;
    sf::Color textColor;

    if (isPaperStyle) {
        // Editorial newsprint / parchment button style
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
        // Warm mahogany / brass executive desk button style
        fill = sf::Color(34, 26, 22, 245);
        outline = sf::Color(172, 140, 82);
        textColor = sf::Color(242, 234, 214);

        if (!enabled) {
            fill = sf::Color(26, 23, 22, 210);
            outline = sf::Color(86, 78, 68);
            textColor = sf::Color(132, 126, 116);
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

// Draws one policy choice slip in EVENT_DIALOGUE with Roman numeral index, narrative text,
// ledger stat projections (or Blind Mode placeholder), and non-overlapping gate stamps.
void ChoiceCard::draw(sf::RenderTarget& target, AssetManager& assets, const CityState& city,
                      bool hideEffects) const {
    const sf::Font& serifFont   = assets.getSerifFont();
    const sf::Font& serifBold   = assets.getSerifBoldFont();
    const sf::Font& serifItalic = assets.getSerifItalicFont();

    // Editorial paper memorandum slip colors (cream parchment, deep ink text)
    sf::Color paperFill(236, 228, 206, 255);
    sf::Color borderCol(118, 98, 72);
    sf::Color titleInk(26, 20, 16);
    sf::Color marginFill(218, 206, 178, 255);

    if (!enabled) {
        paperFill  = sf::Color(212, 205, 190, 225);
        borderCol  = sf::Color(145, 136, 122);
        titleInk   = sf::Color(118, 110, 98);
        marginFill = sf::Color(198, 190, 175, 225);
    } else if (hovered) {
        paperFill  = sf::Color(248, 242, 224, 255);
        borderCol  = sf::Color(138, 36, 28); // Burgundy editorial seal highlight
        titleInk   = sf::Color(14, 10, 8);
        marginFill = sf::Color(138, 36, 28, 255);
    }

    drawPanel(target, bounds, paperFill, borderCol, hovered && enabled ? 2.0f : 1.0f);

    // Left index column (like a printed policy docket)
    const float indexColW = 52.0f;
    sf::RectangleShape indexBox({indexColW, bounds.size.y - 2.0f});
    indexBox.setPosition({bounds.position.x + 1.0f, bounds.position.y + 1.0f});
    indexBox.setFillColor(marginFill);
    target.draw(indexBox);

    drawRule(target, bounds.position.x + indexColW, bounds.position.y + 1.0f,
             1.0f, bounds.size.y - 2.0f, borderCol);

    static const char* kRoman[] = { "I", "II", "III", "IV" };
    const string numStr = (optionNumber >= 1 && optionNumber <= 4)
        ? string(kRoman[optionNumber - 1])
        : to_string(optionNumber);

    sf::Text numTxt(serifBold, numStr, 20);
    numTxt.setFillColor(hovered && enabled ? sf::Color(248, 240, 224)
                        : (enabled ? sf::Color(48, 38, 28) : sf::Color(125, 116, 104)));
    centerTextInRect(numTxt, sf::FloatRect(bounds.position, {indexColW, bounds.size.y}));
    target.draw(numTxt);

    // Top row: Narrative policy directive (auto-fit so it never spills outside the card)
    const bool compact = (bounds.size.y <= 70.0f);
    const float textStartX = bounds.position.x + indexColW + 18.0f;
    const float maxTitleW  = bounds.size.x - indexColW - 34.0f;
    sf::Text titleTxt(serifBold, choice.choiceText, compact ? 16 : 18);
    titleTxt.setFillColor(titleInk);
    fitTextToWidth(titleTxt, maxTitleW, 12);
    titleTxt.setPosition({round(textStartX), round(bounds.position.y + (compact ? 7.0f : 10.0f))});
    target.draw(titleTxt);

    drawRule(target, textStartX, bounds.position.y + (compact ? 34.0f : 42.0f),
             bounds.size.x - indexColW - 34.0f, 1.0f, sf::Color(188, 174, 148));

    // Bottom row: Editorial ledger projection line
    float curX = textStartX;
    const float ledgerY = bounds.position.y + (compact ? 39.0f : 48.0f);

    auto drawLedgerSegment = [&](const string& text, sf::Color col, const sf::Font& fnt) {
        sf::Text seg(fnt, text, compact ? 13 : 14);
        seg.setFillColor(enabled ? col : sf::Color(125, 118, 108));
        seg.setPosition({round(curX), round(ledgerY)});
        target.draw(seg);
        const sf::FloatRect sb = seg.getLocalBounds();
        curX += sb.size.x + sb.position.x;
    };

    const sf::Color inkNeutral(82, 70, 56);
    const sf::Color inkPositive(26, 98, 46);
    const sf::Color inkNegative(148, 32, 28);
    const sf::Color inkGold(124, 82, 18);

    drawLedgerSegment("Ledger:  ", inkNeutral, serifBold);

    if (hideEffects) {
        drawLedgerSegment("[CLASSIFIED -- Fiscal & approval projections hidden in Blind Mode]",
                          inkNeutral, serifItalic);
    } else {
        bool anyEffect = false;
        if (choice.deltaPopularity != 0) {
            anyEffect = true;
            const bool pos = (choice.deltaPopularity > 0);
            const string s = string("Approval ") + (pos ? "+" : "") + to_string(choice.deltaPopularity) + "%";
            drawLedgerSegment(s, pos ? inkPositive : inkNegative, serifBold);
        }

        if (choice.deltaReserves != 0) {
            if (anyEffect) {
                drawLedgerSegment("   |   ", inkNeutral, serifFont);
            }
            anyEffect = true;
            const bool pos = (choice.deltaReserves > 0);
            const string s = "Treasury " + formatCurrency(choice.deltaReserves, true);
            drawLedgerSegment(s, pos ? inkPositive : inkNegative, serifBold);
        }

        if (choice.deltaPersonal != 0) {
            if (anyEffect) {
                drawLedgerSegment("   |   ", inkNeutral, serifFont);
            }
            anyEffect = true;
            const bool pos = (choice.deltaPersonal > 0);
            const string s = "Personal " + formatCurrency(choice.deltaPersonal, true);
            drawLedgerSegment(s, pos ? inkGold : inkNegative, serifBold);
        }

        if (!anyEffect) {
            drawLedgerSegment("No immediate budget or approval change", inkNeutral, serifItalic);
        }
    }

    // Right-aligned gate requirement stamp: stays on the ledger row if it fits,
    // or shifts cleanly onto the top row if the ledger text is wide.
    vector<string> gates;
    if (choice.minPopularity > 0) {
        gates.push_back("Requires " + to_string(choice.minPopularity) + "% Approval");
    }
    if (choice.minReserves > 0) {
        gates.push_back("Requires " + formatCurrency(choice.minReserves) + " Treasury");
    }
    if (city.cityReserves + choice.deltaReserves <= 0 && choice.deltaReserves < 0) {
        gates.push_back("Insufficient Treasury Reserves");
    }

    if (!gates.empty()) {
        ostringstream gateOss;
        gateOss << (enabled ? "[" : "[LOCKED: ");
        for (size_t i = 0; i < gates.size(); ++i) {
            if (i > 0) gateOss << ", ";
            gateOss << gates[i];
        }
        gateOss << "]";

        const sf::Color gateCol = enabled ? inkNeutral : sf::Color(156, 28, 24);
        const float rightX = bounds.position.x + bounds.size.x - 16.0f;
        const float gateW = measureTextWidth(gateOss.str(), serifBold, 13);
        const float gateY = (rightX - gateW > curX + 16.0f) ? (ledgerY + 1.0f)
                                                            : (bounds.position.y + 11.0f);
        drawRightText(target, gateOss.str(), serifBold, 13, gateCol, rightX, gateY);
    }
}

void StatBar::draw(sf::RenderTarget& target, const sf::Font& font) const {
    drawPanel(target, bounds, sf::Color(18, 14, 12, 240), sf::Color(128, 106, 68), 1.0f);

    const float ratio = (max > 0)
        ? clamp(static_cast<float>(value) / static_cast<float>(max), 0.0f, 1.0f)
        : 0.0f;

    sf::Color barColor(62, 148, 78);
    if (ratio < 0.30f) {
        barColor = sf::Color(178, 52, 48);
    } else if (ratio < 0.55f) {
        barColor = sf::Color(192, 144, 52);
    }

    if (ratio > 0.0f) {
        sf::RectangleShape fill({(bounds.size.x - 4.0f) * ratio, bounds.size.y - 4.0f});
        fill.setPosition({bounds.position.x + 2.0f, bounds.position.y + 2.0f});
        fill.setFillColor(barColor);
        target.draw(fill);
    }

    if (!label.empty()) {
        ostringstream oss;
        oss << label << ": " << value << "%";
        sf::Text txt(font, oss.str(), 14);
        txt.setFillColor(sf::Color(244, 238, 224));
        centerTextInRect(txt, bounds);
        target.draw(txt);
    }
}

// Draws a clickable desk prop (Telephone or Newspaper) with a desk shadow,
// hover zoom, subtle phone ringing shake, brass nameplate, and floating status slip.
void Hotspot::draw(sf::RenderTarget& target, AssetManager& assets, float pulseSeconds) const {
    // 1. Elliptical contact shadow on the mahogany desk surface
    sf::CircleShape shadow(bounds.size.x * 0.44f, 32);
    shadow.setScale({1.0f, 0.22f});
    shadow.setFillColor(hovered ? sf::Color(235, 192, 92, 48) : sf::Color(8, 4, 2, 110));
    shadow.setPosition({
        bounds.position.x + bounds.size.x * 0.06f,
        bounds.position.y + bounds.size.y - 25.0f
    });
    target.draw(shadow);

    // 2. Desk object sprite (gentle hover lift + subtle periodic ringing tremor for phone)
    const sf::Texture& tex = assets.getTexture(spriteKey);
    sf::Sprite sprite(tex);
    const sf::Vector2u texSize = tex.getSize();
    if (texSize.x > 0 && texSize.y > 0) {
        const float baseScale = min(
            bounds.size.x / static_cast<float>(texSize.x),
            bounds.size.y / static_cast<float>(texSize.y)
        );
        const float hoverBoost = hovered ? 1.045f : 1.0f;
        const float scale = baseScale * hoverBoost;
        sprite.setScale({scale, scale});

        float shakeX = 0.0f;
        if (glowing && spriteKey == "phone_idle") {
            const float cycle = fmod(pulseSeconds, 2.8f);
            if (cycle < 0.35f) {
                shakeX = sin(pulseSeconds * 26.0f) * 0.8f;
            }
        }

        const float drawW = static_cast<float>(texSize.x) * scale;
        const float drawH = static_cast<float>(texSize.y) * scale;
        sprite.setPosition({
            round(bounds.position.x + (bounds.size.x - drawW) * 0.5f + shakeX),
            round(bounds.position.y + (bounds.size.y - drawH) * 0.5f)
        });
    }
    target.draw(sprite);

    // 3. Brass-and-mahogany nameplate below the desk object
    const sf::FloatRect plateRect(
        {bounds.position.x - 8.0f, bounds.position.y + bounds.size.y + 4.0f},
        {bounds.size.x + 16.0f, 28.0f}
    );
    drawPanel(target, plateRect,
              hovered ? sf::Color(52, 38, 28, 248) : sf::Color(26, 20, 16, 238),
              (glowing || hovered) ? sf::Color(224, 184, 92) : sf::Color(142, 116, 68),
              1.5f);

    sf::Text capText(assets.getSerifBoldFont(), caption, 13);
    capText.setFillColor((glowing || hovered) ? sf::Color(250, 234, 184) : sf::Color(220, 210, 190));
    centerTextInRect(capText, plateRect);
    target.draw(capText);

    // 4. Floating status slip above the object ("LINE RINGING (1)", "NEW EDITION", or "BREAKING!")
    if (showBadge && !badgeText.empty()) {
        const float bobY = sin(pulseSeconds * (urgentBadge ? 3.4f : 2.0f)) * (urgentBadge ? 1.8f : 1.0f);
        const float badgeW = max(112.0f, measureTextWidth(badgeText, assets.getSerifBoldFont(), 12) + 24.0f);
        const float badgeH = 24.0f;
        const sf::FloatRect badgeRect(
            {round(bounds.position.x + (bounds.size.x - badgeW) * 0.5f),
             round(bounds.position.y - 20.0f + bobY)},
            {badgeW, badgeH}
        );
        const sf::Color bgCol = urgentBadge ? sf::Color(156, 24, 22, 252) : sf::Color(242, 234, 212, 250);
        const sf::Color brCol = urgentBadge ? sf::Color(248, 214, 128) : sf::Color(138, 32, 28);
        const sf::Color txCol = urgentBadge ? sf::Color(252, 244, 224) : sf::Color(138, 28, 24);
        drawPanel(target, badgeRect, bgCol, brCol, urgentBadge ? 2.0f : 1.5f);

        sf::Text bText(assets.getSerifBoldFont(), badgeText, 12);
        bText.setFillColor(txCol);
        centerTextInRect(bText, badgeRect);
        target.draw(bText);
    }
}

} // namespace UIWidgets
