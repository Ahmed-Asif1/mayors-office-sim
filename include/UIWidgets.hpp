#ifndef UI_WIDGETS_HPP
#define UI_WIDGETS_HPP

// Reusable SFML drawing helpers, solid indie theme colors, and clickable UI widgets
// (Button, ChoiceCard, StatBar, Hotspot). Used by Game.cpp, GameRender.cpp, and GameRenderOverlays.cpp.
// Everything lives in namespace UIWidgets so SFML helper names stay grouped and easy to spot.

#include "AssetManager.hpp"
#include "CityState.hpp"
#include "EventModels.hpp"

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

namespace UIWidgets {

    // Theme colors (R, G, B, Alpha 0..255)
    inline const sf::Color COLOR_WOOD_DARK (26, 20, 16, 255);    // deep walnut brown (frames, HUD bar)
    inline const sf::Color COLOR_WOOD_BOX  (38, 30, 24, 255);    // lighter walnut brown (cards, buttons)
    inline const sf::Color COLOR_GOLD_EDGE (184, 148, 82, 255);  // antique brass gold (borders, trim)
    inline const sf::Color COLOR_BRONZE    (112, 90, 56, 255);   // muted bronze (dividers, subtle borders)
    inline const sf::Color COLOR_GOLD_TEXT (244, 218, 150, 255); // bright warm gold (headings, highlights)
    inline const sf::Color COLOR_LIGHT_TEXT(226, 216, 198, 255); // soft off-white (text on dark panels)

    inline const sf::Color COLOR_PAPER     (242, 234, 214, 255); // warm cream paper (modals, newspaper)
    inline const sf::Color COLOR_PAPER_ALT (234, 224, 198, 255); // slightly darker cream (alternate rows)
    inline const sf::Color COLOR_INK       (22, 18, 14, 255);    // near-black ink (body text on paper)
    inline const sf::Color COLOR_INK_MUTED (82, 70, 56, 255);    // faded brown ink (subtitles, hints)
    inline const sf::Color COLOR_INK_RULE  (58, 48, 36, 255);    // dark brown ink (newspaper rules)
    inline const sf::Color COLOR_RED       (148, 30, 26, 255);   // deep crimson red (alerts, stamps, danger)
    inline const sf::Color COLOR_GREEN     (28, 108, 52, 255);   // forest green (positive stats, ready CTA)

    inline const sf::Color COLOR_HUD_GREEN (142, 220, 152, 255); // bright mint green (positive HUD numbers)
    inline const sf::Color COLOR_HUD_AMBER (244, 204, 112, 255); // bright amber yellow (mid approval, flee)
    inline const sf::Color COLOR_HUD_RED   (248, 128, 116, 255); // bright coral red (negative HUD numbers)

    // Text formatting helpers used by the UI screens
    std::string toUpperAscii(const std::string& s);
    std::string toLowerAscii(const std::string& s);
    const char* monthName(int month);
    const char* monthShortName(int month);
    std::string sanitizeMayorName(const std::string& rawName);
    std::string formatMayorTitle(const std::string& rawName);
    std::string stripRumorPrefix(const std::string& headline);
    std::string buildChoiceGateLabel(const ChoiceData& choice, const CityState& city);
    std::string formatCurrency(int amount, bool showPlus = false);
    std::string formatShortK(int amountK);
    std::string formatShortCurrencyDelta(int amount);

    // Converts UTF-8 std::string cleanly into sf::String so characters like · or — never show mojibake.
    inline sf::String toSfString(const std::string& s) {
        return sf::String::fromUtf8(s.begin(), s.end());
    }

    // Creates an sf::Text rasterized at 2x font size scaled down by 0.5x so text stays
    // razor-sharp in 1080p/1440p fullscreen while keeping 1280x720 virtual coordinates.
    sf::Text makeCrispText(const sf::Font& font, const std::string& str,
                           unsigned int size, sf::Color color = sf::Color::White);

    // Text layout and SFML drawing helpers
    std::string wrapText(const std::string& s, const sf::Font& f, unsigned size, float maxWidth);
    void fitTextToWidth(sf::Text& text, float maxWidth, unsigned int minSize = 10);

    // Draws a filled box with a border (used for panels, cards, and buttons).
    void drawPanel(sf::RenderTarget& target, sf::FloatRect rect,
                   sf::Color fill = sf::Color(26, 20, 16, 255),
                   sf::Color outline = sf::Color(184, 148, 82, 255),
                   float outlineThickness = 2.0f);

    // Draws a thin horizontal divider line.
    void drawRule(sf::RenderTarget& target, float x, float y, float width,
                  float thickness = 1.0f, sf::Color color = sf::Color(58, 48, 36, 255));

    // Draws a thin vertical divider line (used between HUD sections).
    void drawVerticalRule(sf::RenderTarget& target, float x, float y, float height,
                          float thickness = 1.0f, sf::Color color = sf::Color(112, 90, 56, 255));

    // Draws left-aligned text at (x, y); shrinks font size if maxWidth > 0 and text is too wide.
    void drawText(sf::RenderTarget& target, const std::string& str,
                  const sf::Font& font, unsigned int size, sf::Color color,
                  float x, float y, float maxWidth = 0.0f);

    // Wraps text to maxWidth and draws it at (x, y).
    void drawWrappedText(sf::RenderTarget& target, const std::string& str,
                         const sf::Font& font, unsigned int size, sf::Color color,
                         float x, float y, float maxWidth, float lineSpacing = 1.2f);

    // Draws one line of text centered horizontally around centerX.
    void drawCenteredText(sf::RenderTarget& target, const std::string& str,
                          const sf::Font& font, unsigned int size, sf::Color color,
                          float centerX, float y, float maxWidth = 0.0f);

    // Wraps text to maxWidth and centers each line horizontally around centerX.
    void drawCenteredWrappedText(sf::RenderTarget& target, const std::string& str,
                                 const sf::Font& font, unsigned int size, sf::Color color,
                                 float centerX, float y, float maxWidth, float lineSpacing = 1.24f);

    // Draws one line of text lined up against rightX (used for HUD numbers).
    void drawRightText(sf::RenderTarget& target, const std::string& str,
                       const sf::Font& font, unsigned int size, sf::Color color,
                       float rightX, float y);

    // Scales an image to fit neatly inside a rectangle without stretching (optional rotation in degrees).
    void drawFittedSprite(sf::RenderTarget& target, const sf::Texture& tex,
                          sf::FloatRect frame, float padding = 2.0f, float rotationDegrees = 0.0f);

    // Clickable button used across menus, the desk bar, and paper overlays.
    struct Button {
        sf::FloatRect bounds;       // Position and size on the 1280x720 screen
        std::string label;          // Text shown inside the button
        bool enabled = true;        // False greys out the button and blocks clicks
        bool hovered = false;       // True while the mouse is over the button
        bool isDanger = false;      // Red style for risky or destructive actions
        bool isPaperStyle = false;  // Light paper style for modals and newspaper
        bool isReadyAction = false; // Green highlight for the main next step
        bool isActive = false;      // Highlighted state for selected tabs or toggles

        // Optional one-off overrides to recolor just this button without touching the global theme
        std::optional<sf::Color> customFill;
        std::optional<sf::Color> customOutline;
        std::optional<sf::Color> customTextColor;

        Button() = default;
        Button(sf::FloatRect rect, std::string text, bool isEnabled = true, bool danger = false, bool paper = false)
            : bounds(rect), label(std::move(text)), enabled(isEnabled), isDanger(danger), isPaperStyle(paper) {}

        bool contains(sf::Vector2f pt) const { return bounds.contains(pt); }
        void updateHover(sf::Vector2f pt) { hovered = enabled && bounds.contains(pt); }
        void draw(sf::RenderTarget& target, const sf::Font& font, unsigned int charSize = 15) const;
    };

    // One clickable option card shown during a phone call.
    struct ChoiceCard {
        sf::FloatRect bounds;
        int optionNumber = 1;
        ChoiceData choice;
        bool enabled = true;
        bool hovered = false;

        ChoiceCard() = default;
        ChoiceCard(sf::FloatRect rect, int num, const ChoiceData& c, bool isEnabled)
            : bounds(rect), optionNumber(num), choice(c), enabled(isEnabled) {}

        bool contains(sf::Vector2f pt) const { return bounds.contains(pt); }
        void draw(sf::RenderTarget& target, AssetManager& assets, const CityState& city,
                  bool hideEffects = false) const;
    };

    // Progress bar for stats like approval (accepts float value for smooth animation
    // and an optional target tick, such as the 55% re-election mark).
    struct StatBar {
        sf::FloatRect bounds;
        std::string label;
        float value = 50.0f;
        float max = 100.0f;
        float targetMark = -1.0f;

        StatBar() = default;
        StatBar(sf::FloatRect rect, std::string text, float val, float maxVal = 100.0f, float mark = -1.0f)
            : bounds(rect), label(std::move(text)), value(val), max(maxVal), targetMark(mark) {}

        void draw(sf::RenderTarget& target, const sf::Font& font) const;
    };

    // Clickable desk prop (phone, orders folder, or newspaper) with contact shadow,
    // subtle hover lift, brass nameplate, and optional floating alert tag.
    struct Hotspot {
        sf::FloatRect bounds;
        std::string spriteKey;
        std::string caption;
        bool glowing = false;
        bool hovered = false;
        bool showBadge = false;
        bool urgentBadge = false;
        std::string badgeText;
        float rotationDegrees = 0.0f;           // Optional tilt in degrees (rotates around center)
        sf::Color tint = sf::Color::White;      // Optional sprite color tint (White = original PNG)

        Hotspot() = default;
        Hotspot(sf::FloatRect rect, std::string key, std::string title)
            : bounds(rect), spriteKey(std::move(key)), caption(std::move(title)) {}

        // Covers both the prop sprite and the brass nameplate directly underneath it.
        bool contains(sf::Vector2f pt) const {
            const sf::FloatRect fullArea(
                {bounds.position.x - 4.0f, bounds.position.y},
                {bounds.size.x + 8.0f, bounds.size.y + 32.0f}
            );
            return fullArea.contains(pt);
        }
        void draw(sf::RenderTarget& target, AssetManager& assets, float pulseSeconds) const;
    };

} // namespace UIWidgets

#endif // UI_WIDGETS_HPP
