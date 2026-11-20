#ifndef UI_WIDGETS_HPP
#define UI_WIDGETS_HPP

#include "AssetManager.hpp"
#include "CityState.hpp"
#include "EventModels.hpp"

#include <SFML/Graphics.hpp>
#include <string>

namespace UIWidgets {

    // Measures real glyph widths using sf::Text (handles '\n' and long words)
    std::string wrapText(const std::string& s, const sf::Font& f, unsigned size, float maxWidth);

    // Shrinks character size down to minSize (and adds "..." if needed) to fit maxWidth
    void fitTextToWidth(sf::Text& text, float maxWidth, unsigned int minSize = 10);

    // Formats integer dollars with commas (e.g., 150000 -> "$150,000", -40000 -> "-$40,000")
    std::string formatCurrency(int amount, bool showPlus = false);

    // Draws a bordered rectangular panel
    void drawPanel(sf::RenderTarget& target, sf::FloatRect rect,
                   sf::Color fill = sf::Color(22, 27, 36, 238),
                   sf::Color outline = sf::Color(186, 152, 82),
                   float outlineThickness = 2.0f);

    // Draws a horizontal or vertical ink rule
    void drawRule(sf::RenderTarget& target, float x, float y, float width,
                  float thickness = 1.0f, sf::Color color = sf::Color(52, 42, 32));

    // Draws single-line text centered at centerX (auto-shrinking to maxWidth if > 0)
    void drawCenteredText(sf::RenderTarget& target, const std::string& str,
                          const sf::Font& font, unsigned int size, sf::Color color,
                          float centerX, float y, float maxWidth = 0.0f);

    // Draws single-line text right-aligned to rightX
    void drawRightText(sf::RenderTarget& target, const std::string& str,
                       const sf::Font& font, unsigned int size, sf::Color color,
                       float rightX, float y);

    // Scales and centers a texture proportionally inside frame bounds
    void drawFittedSprite(sf::RenderTarget& target, const sf::Texture& tex,
                          sf::FloatRect frame, float padding = 2.0f);

    // Interactive button supporting dark wood/brass and newsprint/ink styles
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

        bool contains(sf::Vector2f pt) const {
            return bounds.contains(pt);
        }

        void draw(sf::RenderTarget& target, const sf::Font& font, unsigned int charSize = 16) const;
    };

    // Paper directive slip for EVENT_DIALOGUE with ledger projections and gate stamps
    struct ChoiceCard {
        sf::FloatRect bounds;
        int optionNumber = 1;
        ChoiceData choice;
        bool enabled = true;
        bool hovered = false;

        ChoiceCard() = default;
        ChoiceCard(sf::FloatRect rect, int num, const ChoiceData& c, bool isEnabled)
            : bounds(rect), optionNumber(num), choice(c), enabled(isEnabled) {}

        bool contains(sf::Vector2f pt) const {
            return bounds.contains(pt);
        }

        void draw(sf::RenderTarget& target, AssetManager& assets, const CityState& city,
                  bool hideEffects = false) const;
    };

    // Visual progress bar for bounded stats (such as Approval 0-100%)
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

    // Clickable desk object (Telephone or Newspaper) with hover lift and status badge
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

        bool contains(sf::Vector2f pt) const {
            return bounds.contains(pt);
        }

        void draw(sf::RenderTarget& target, AssetManager& assets, float pulseSeconds) const;
    };

} // namespace UIWidgets

#endif // UI_WIDGETS_HPP
