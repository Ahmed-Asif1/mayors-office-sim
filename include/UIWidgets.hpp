#ifndef UI_WIDGETS_HPP
#define UI_WIDGETS_HPP

// Reusable SFML drawing helpers, theme colors, and clickable UI widgets (Button, ChoiceCard,
// StatBar, Hotspot). Used by Game.cpp, GameRender.cpp, and GameRenderOverlays.cpp.
// Everything lives in namespace UIWidgets so SFML helper names stay grouped and easy to spot.

#include "AssetManager.hpp"
#include "CityState.hpp"
#include "EventModels.hpp"

#include <SFML/Graphics.hpp>
#include <string>

namespace UIWidgets {

    // Shared color palette used across menus, the desk HUD, and newspaper overlays
    inline const sf::Color COLOR_WOOD_DARK (24, 18, 14, 245);
    inline const sf::Color COLOR_WOOD_BOX  (34, 26, 20, 245);
    inline const sf::Color COLOR_GOLD_EDGE (178, 144, 78);
    inline const sf::Color COLOR_BRONZE    (108, 88, 54);
    inline const sf::Color COLOR_GOLD_TEXT (242, 218, 152);
    inline const sf::Color COLOR_LIGHT_TEXT(222, 212, 194);

    inline const sf::Color COLOR_PAPER     (241, 233, 211, 255);
    inline const sf::Color COLOR_PAPER_ALT (234, 224, 198, 255);
    inline const sf::Color COLOR_INK       (22, 18, 14);
    inline const sf::Color COLOR_INK_MUTED (78, 66, 52);
    inline const sf::Color COLOR_INK_RULE  (58, 48, 36);
    inline const sf::Color COLOR_RED       (138, 26, 22);
    inline const sf::Color COLOR_GREEN     (26, 98, 46);

    inline const sf::Color COLOR_HUD_GREEN (142, 218, 152);
    inline const sf::Color COLOR_HUD_AMBER (238, 198, 108);
    inline const sf::Color COLOR_HUD_RED   (235, 112, 104);

    // Text formatting helpers used by the UI screens
    std::string toUpperAscii(const std::string& s);
    std::string toLowerAscii(const std::string& s);
    const char* monthName(int month);
    std::string sanitizeMayorName(const std::string& rawName);
    std::string formatMayorTitle(const std::string& rawName);
    std::string formatCurrency(int amount, bool showPlus = false);
    std::string formatShortK(int amountK);

    // Text layout and SFML drawing helpers
    std::string wrapText(const std::string& s, const sf::Font& f, unsigned size, float maxWidth);
    void fitTextToWidth(sf::Text& text, float maxWidth, unsigned int minSize = 10);

    void drawPanel(sf::RenderTarget& target, sf::FloatRect rect,
                   sf::Color fill = sf::Color(22, 27, 36, 238),
                   sf::Color outline = sf::Color(186, 152, 82),
                   float outlineThickness = 2.0f);

    void drawRule(sf::RenderTarget& target, float x, float y, float width,
                  float thickness = 1.0f, sf::Color color = sf::Color(52, 42, 32));

    // Draws left-aligned text at (x, y); shrinks font size if maxWidth > 0 and text is too wide.
    void drawText(sf::RenderTarget& target, const std::string& str,
                  const sf::Font& font, unsigned int size, sf::Color color,
                  float x, float y, float maxWidth = 0.0f);

    // Wraps text to maxWidth and draws it at (x, y).
    void drawWrappedText(sf::RenderTarget& target, const std::string& str,
                         const sf::Font& font, unsigned int size, sf::Color color,
                         float x, float y, float maxWidth, float lineSpacing = 1.2f);

    void drawCenteredText(sf::RenderTarget& target, const std::string& str,
                          const sf::Font& font, unsigned int size, sf::Color color,
                          float centerX, float y, float maxWidth = 0.0f);

    void drawRightText(sf::RenderTarget& target, const std::string& str,
                       const sf::Font& font, unsigned int size, sf::Color color,
                       float rightX, float y);

    void drawFittedSprite(sf::RenderTarget& target, const sf::Texture& tex,
                          sf::FloatRect frame, float padding = 2.0f);

    // Clickable button used across menus, the desk bar, and paper overlays.
    struct Button {
        sf::FloatRect bounds;
        std::string label;
        bool enabled = true;
        bool hovered = false;
        bool isDanger = false;
        bool isPaperStyle = false;
        bool isReadyAction = false;

        Button() = default;
        Button(sf::FloatRect rect, std::string text, bool isEnabled = true, bool danger = false, bool paper = false)
            : bounds(rect), label(std::move(text)), enabled(isEnabled), isDanger(danger), isPaperStyle(paper) {}

        bool contains(sf::Vector2f pt) const { return bounds.contains(pt); }
        void updateHover(sf::Vector2f pt) { hovered = enabled && bounds.contains(pt); }
        void draw(sf::RenderTarget& target, const sf::Font& font, unsigned int charSize = 16) const;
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

    // Progress bar for stats like approval.
    struct StatBar {
        sf::FloatRect bounds;
        std::string label;
        int value = 50;
        int max = 100;

        StatBar() = default;
        StatBar(sf::FloatRect rect, std::string text, int val, int maxVal = 100)
            : bounds(rect), label(std::move(text)), value(val), max(maxVal) {}

        void draw(sf::RenderTarget& target, const sf::Font& font) const;
    };

    // Clickable desk item (phone or newspaper) with a label and optional alert badge.
    struct Hotspot {
        sf::FloatRect bounds;
        std::string spriteKey;
        std::string caption;
        bool glowing = false;
        bool hovered = false;
        bool showBadge = false;
        bool urgentBadge = false;
        std::string badgeText;

        Hotspot() = default;
        Hotspot(sf::FloatRect rect, std::string key, std::string title)
            : bounds(rect), spriteKey(std::move(key)), caption(std::move(title)) {}

        bool contains(sf::Vector2f pt) const { return bounds.contains(pt); }
        void draw(sf::RenderTarget& target, AssetManager& assets, float pulseSeconds) const;
    };

} // namespace UIWidgets

#endif // UI_WIDGETS_HPP
