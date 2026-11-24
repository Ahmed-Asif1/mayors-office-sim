#ifndef LAYOUT_HPP
#define LAYOUT_HPP

#include <SFML/Graphics/Rect.hpp>

// All screen boxes and button positions in 1280x720 virtual coordinates.
// Kept in a namespace so Game.cpp and the render files can refer to positions by name
// (like Layout::BTN_NEW_TERM) instead of scattering raw x/y numbers through the code.
namespace Layout {

    // Main menu
    constexpr sf::FloatRect MENU_PANEL({230.0f, 24.0f}, {820.0f, 636.0f});
    constexpr sf::FloatRect MENU_SEAL_BOX({522.0f, 44.0f}, {104.0f, 104.0f});
    constexpr sf::FloatRect MENU_PORTRAIT_RIGHT({650.0f, 42.0f}, {108.0f, 108.0f});
    constexpr sf::FloatRect MENU_PORTRAIT_CENTER({586.0f, 42.0f}, {108.0f, 108.0f});

    constexpr float SLOT_CARD_START_X = 266.0f;
    constexpr float SLOT_CARD_Y       = 228.0f;
    constexpr float SLOT_CARD_STEP_X  = 255.0f;
    constexpr float SLOT_CARD_W       = 238.0f;
    constexpr float SLOT_CARD_H       = 74.0f;

    constexpr sf::FloatRect MENU_NAME_BOX({440.0f, 320.0f}, {400.0f, 44.0f});
    constexpr sf::FloatRect BTN_NEW_TERM({440.0f, 378.0f}, {400.0f, 46.0f});
    constexpr sf::FloatRect BTN_CONTINUE({440.0f, 434.0f}, {400.0f, 46.0f});
    constexpr sf::FloatRect BTN_HOW_TO_PLAY({440.0f, 498.0f}, {194.0f, 42.0f});
    constexpr sf::FloatRect BTN_TOGGLE_PREVIEW({646.0f, 498.0f}, {194.0f, 42.0f});
    constexpr sf::FloatRect BTN_ARCHIVES({440.0f, 550.0f}, {194.0f, 42.0f});
    constexpr sf::FloatRect BTN_EXIT({646.0f, 550.0f}, {194.0f, 42.0f});

    // Top HUD bar
    constexpr sf::FloatRect HUD_BAR({12.0f, 10.0f}, {1256.0f, 64.0f});
    constexpr sf::FloatRect HUD_MAYOR_BOX({20.0f, 16.0f}, {288.0f, 52.0f});
    constexpr sf::FloatRect HUD_APPROVAL_BOX({316.0f, 16.0f}, {260.0f, 52.0f});
    constexpr sf::FloatRect HUD_APPROVAL_BAR({328.0f, 42.0f}, {236.0f, 18.0f});
    constexpr sf::FloatRect HUD_TREASURY_BOX({584.0f, 16.0f}, {290.0f, 52.0f});
    constexpr sf::FloatRect HUD_PERSONAL_BOX({882.0f, 16.0f}, {220.0f, 52.0f});
    constexpr sf::FloatRect BTN_HUB_HELP({1110.0f, 18.0f}, {42.0f, 48.0f});
    constexpr sf::FloatRect BTN_HUB_MENU({1158.0f, 18.0f}, {100.0f, 48.0f});

    // Office hub desk and action bar
    constexpr sf::FloatRect DESK_BLOTTER({420.0f, 486.0f}, {440.0f, 152.0f});
    constexpr float TAX_NOTCH_START_X = 434.0f;
    constexpr float TAX_NOTCH_Y       = 592.0f;
    constexpr float TAX_NOTCH_STEP_X  = 83.0f;
    constexpr float TAX_NOTCH_W       = 80.0f;
    constexpr float TAX_NOTCH_H       = 32.0f;

    constexpr sf::FloatRect BTN_BOND({24.0f, 648.0f}, {382.0f, 48.0f});
    constexpr sf::FloatRect BTN_ADVANCE_MONTH({420.0f, 648.0f}, {440.0f, 48.0f});
    constexpr sf::FloatRect BTN_FLEE({874.0f, 648.0f}, {382.0f, 48.0f});

    // End-of-month summary popup
    constexpr sf::FloatRect STATEMENT_MODAL({360.0f, 154.0f}, {560.0f, 404.0f});
    constexpr sf::FloatRect BTN_CLOSE_STATEMENT({470.0f, 492.0f}, {340.0f, 44.0f});

    // 1-page How to Play tutorial overlay
    constexpr sf::FloatRect TUTORIAL_MODAL({310.0f, 128.0f}, {660.0f, 464.0f});
    constexpr sf::FloatRect BTN_CLOSE_TUTORIAL({460.0f, 524.0f}, {360.0f, 44.0f});

    // Phone call dialogue screen
    constexpr sf::FloatRect DIALOGUE_PANEL({68.0f, 80.0f}, {1144.0f, 610.0f});
    constexpr sf::FloatRect DIALOGUE_PHOTO_MOUNT({96.0f, 106.0f}, {232.0f, 282.0f});
    constexpr sf::FloatRect DIALOGUE_PORTRAIT({108.0f, 118.0f}, {208.0f, 208.0f});
    constexpr sf::FloatRect DIALOGUE_MEMO_SHEET({346.0f, 106.0f}, {838.0f, 282.0f});
    constexpr sf::FloatRect BTN_DIALOGUE_PREVIEW({1012.0f, 356.0f}, {150.0f, 26.0f});

    constexpr float CHOICE_CARD_X         = 96.0f;
    constexpr float CHOICE_CARD_W         = 1088.0f;
    constexpr float CHOICE_START_Y_3      = 408.0f;
    constexpr float CHOICE_START_Y_4      = 398.0f;
    constexpr float CHOICE_HEIGHT_3       = 80.0f;
    constexpr float CHOICE_HEIGHT_4       = 66.0f;
    constexpr float CHOICE_GAP_3          = 12.0f;
    constexpr float CHOICE_GAP_4          = 6.0f;

    // Newspaper overlay
    constexpr sf::FloatRect NEWSPAPER_SHEET({170.0f, 28.0f}, {940.0f, 664.0f});
    constexpr sf::FloatRect NEWSPAPER_EAR_LEFT({196.0f, 46.0f}, {148.0f, 44.0f});
    constexpr sf::FloatRect NEWSPAPER_EAR_RIGHT({936.0f, 46.0f}, {148.0f, 44.0f});
    constexpr sf::FloatRect BTN_NEWS_PREV({196.0f, 636.0f}, {200.0f, 40.0f});
    constexpr sf::FloatRect BTN_NEWS_CLOSE({520.0f, 636.0f}, {240.0f, 40.0f});
    constexpr sf::FloatRect BTN_NEWS_NEXT({884.0f, 636.0f}, {200.0f, 40.0f});

    // Ending screen
    constexpr sf::FloatRect ENDING_SHEET({120.0f, 28.0f}, {1040.0f, 664.0f});
    constexpr sf::FloatRect ENDING_BANNER({148.0f, 74.0f}, {984.0f, 26.0f});
    constexpr sf::FloatRect ENDING_PHOTO({524.0f, 160.0f}, {220.0f, 124.0f});
    constexpr sf::FloatRect ENDING_CHART({148.0f, 304.0f}, {596.0f, 162.0f});
    constexpr sf::FloatRect ENDING_AUDIT_BOX({772.0f, 162.0f}, {360.0f, 450.0f});
    constexpr sf::FloatRect ENDING_HEAT_BOX({788.0f, 404.0f}, {328.0f, 192.0f});
    constexpr sf::FloatRect ENDING_HEAT_BAR({808.0f, 476.0f}, {288.0f, 16.0f});
    constexpr sf::FloatRect BTN_ENDING_MENU({380.0f, 634.0f}, {240.0f, 42.0f});
    constexpr sf::FloatRect BTN_ENDING_ARCHIVES({660.0f, 634.0f}, {240.0f, 42.0f});

    // Archives screen
    constexpr sf::FloatRect ARCHIVES_SHEET({100.0f, 32.0f}, {1080.0f, 656.0f});
    constexpr float ARCHIVES_ROW_X      = 132.0f;
    constexpr float ARCHIVES_ROW_START_Y = 112.0f;
    constexpr float ARCHIVES_ROW_W      = 1016.0f;
    constexpr float ARCHIVES_ROW_H      = 76.0f;
    constexpr float ARCHIVES_ROW_STEP_Y = 84.0f;
    constexpr float ARCHIVES_DEL_BTN_X  = 1032.0f;
    constexpr float ARCHIVES_DEL_BTN_W  = 104.0f;
    constexpr float ARCHIVES_DEL_BTN_H  = 28.0f;

    constexpr sf::FloatRect BTN_ARCHIVES_PREV({132.0f, 634.0f}, {180.0f, 42.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_CLEAR({390.0f, 634.0f}, {230.0f, 42.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_BACK({650.0f, 634.0f}, {230.0f, 42.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_NEXT({968.0f, 634.0f}, {180.0f, 42.0f});

    // Status and mute banners at the bottom edge
    constexpr sf::FloatRect STATUS_BANNER({12.0f, 692.0f}, {430.0f, 24.0f});
    constexpr sf::FloatRect MUTE_BANNER({1122.0f, 694.0f}, {146.0f, 22.0f});

} // namespace Layout

#endif // LAYOUT_HPP
