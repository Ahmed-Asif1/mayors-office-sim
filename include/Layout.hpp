#ifndef LAYOUT_HPP
#define LAYOUT_HPP

#include <SFML/Graphics/Rect.hpp>

// All screen boxes and button positions in 1280x720 virtual coordinates.
// Kept in a namespace so Game.cpp and the render files can refer to positions by name
// (like Layout::BTN_NEW_TERM) instead of scattering raw x/y numbers through the code.
namespace Layout {

    // Main menu (compact centered card so the pixel-art office shows around the edges)
    constexpr sf::FloatRect MENU_PANEL({290.0f, 52.0f}, {700.0f, 616.0f});
    constexpr sf::FloatRect MENU_SEAL_BOX({538.0f, 72.0f}, {92.0f, 92.0f});
    constexpr sf::FloatRect MENU_PORTRAIT_RIGHT({650.0f, 70.0f}, {96.0f, 96.0f});
    constexpr sf::FloatRect MENU_PORTRAIT_CENTER({592.0f, 70.0f}, {96.0f, 96.0f});

    constexpr float SLOT_CARD_START_X = 326.0f;
    constexpr float SLOT_CARD_Y       = 254.0f;
    constexpr float SLOT_CARD_STEP_X  = 215.0f;
    constexpr float SLOT_CARD_W       = 198.0f;
    constexpr float SLOT_CARD_H       = 84.0f;

    constexpr sf::FloatRect MENU_NAME_BOX({400.0f, 356.0f}, {480.0f, 44.0f});
    constexpr sf::FloatRect BTN_PLAY_EMPTY({400.0f, 418.0f}, {480.0f, 50.0f});
    constexpr sf::FloatRect BTN_CONTINUE({400.0f, 418.0f}, {284.0f, 50.0f});
    constexpr sf::FloatRect BTN_NEW_TERM({696.0f, 418.0f}, {184.0f, 50.0f});

    constexpr sf::FloatRect BTN_HOW_TO_PLAY({326.0f, 514.0f}, {148.0f, 44.0f});
    constexpr sf::FloatRect BTN_TOGGLE_PREVIEW({486.0f, 514.0f}, {148.0f, 44.0f});
    constexpr sf::FloatRect BTN_ARCHIVES({646.0f, 514.0f}, {148.0f, 44.0f});
    constexpr sf::FloatRect BTN_EXIT({806.0f, 514.0f}, {148.0f, 44.0f});

    // Top HUD bar (icon + number layout)
    constexpr sf::FloatRect HUD_BAR({12.0f, 10.0f}, {1256.0f, 62.0f});
    constexpr sf::FloatRect HUD_MAYOR_BOX({20.0f, 16.0f}, {262.0f, 50.0f});
    constexpr sf::FloatRect HUD_APPROVAL_BOX({290.0f, 16.0f}, {264.0f, 50.0f});
    constexpr sf::FloatRect HUD_APPROVAL_BAR({334.0f, 44.0f}, {208.0f, 14.0f});
    constexpr sf::FloatRect HUD_TREASURY_BOX({562.0f, 16.0f}, {296.0f, 50.0f});
    constexpr sf::FloatRect HUD_PERSONAL_BOX({866.0f, 16.0f}, {236.0f, 50.0f});
    constexpr sf::FloatRect BTN_HUB_HELP({1112.0f, 17.0f}, {44.0f, 48.0f});
    constexpr sf::FloatRect BTN_HUB_MENU({1164.0f, 17.0f}, {96.0f, 48.0f});

    // Office hub desk blotter (next step, tax picker, rare strategic desk actions)
    constexpr sf::FloatRect DESK_BLOTTER({404.0f, 434.0f}, {472.0f, 198.0f});
    constexpr float TAX_NOTCH_START_X = 418.0f;
    constexpr float TAX_NOTCH_Y       = 506.0f;
    constexpr float TAX_NOTCH_STEP_X  = 90.0f;
    constexpr float TAX_NOTCH_W       = 84.0f;
    constexpr float TAX_NOTCH_H       = 32.0f;

    constexpr sf::FloatRect BTN_DESK_RALLY({418.0f, 578.0f}, {216.0f, 42.0f});
    constexpr sf::FloatRect BTN_DESK_DEAL({646.0f, 578.0f}, {216.0f, 42.0f});

    // Bottom action bar (Emergency Bond & Flee Country only render when unlocked)
    constexpr sf::FloatRect BTN_BOND({36.0f, 646.0f}, {348.0f, 46.0f});
    constexpr sf::FloatRect BTN_ADVANCE_MONTH({404.0f, 646.0f}, {472.0f, 46.0f});
    constexpr sf::FloatRect BTN_FLEE({896.0f, 646.0f}, {348.0f, 46.0f});

    // End-of-month summary popup
    constexpr sf::FloatRect STATEMENT_MODAL({360.0f, 154.0f}, {560.0f, 404.0f});
    constexpr sf::FloatRect BTN_CLOSE_STATEMENT({470.0f, 492.0f}, {340.0f, 44.0f});

    // 3-icon visual How to Play tutorial overlay
    constexpr sf::FloatRect TUTORIAL_MODAL({230.0f, 136.0f}, {820.0f, 448.0f});
    constexpr sf::FloatRect BTN_CLOSE_TUTORIAL({490.0f, 514.0f}, {300.0f, 46.0f});

    // Phone call dialogue screen
    constexpr sf::FloatRect DIALOGUE_PANEL({68.0f, 78.0f}, {1144.0f, 616.0f});
    constexpr sf::FloatRect DIALOGUE_URGENT_BAR({96.0f, 92.0f}, {1088.0f, 26.0f});
    constexpr sf::FloatRect DIALOGUE_PHOTO_MOUNT({96.0f, 126.0f}, {232.0f, 252.0f});
    constexpr sf::FloatRect DIALOGUE_PORTRAIT({108.0f, 136.0f}, {208.0f, 208.0f});
    constexpr sf::FloatRect DIALOGUE_NAMEPLATE({96.0f, 336.0f}, {232.0f, 36.0f});
    constexpr sf::FloatRect DIALOGUE_MEMO_SHEET({346.0f, 126.0f}, {838.0f, 252.0f});
    constexpr sf::FloatRect BTN_DIALOGUE_PREVIEW({1022.0f, 134.0f}, {146.0f, 26.0f});

    constexpr float CHOICE_CARD_X         = 96.0f;
    constexpr float CHOICE_CARD_W         = 1088.0f;
    constexpr float CHOICE_START_Y_3      = 396.0f;
    constexpr float CHOICE_START_Y_4      = 390.0f;
    constexpr float CHOICE_HEIGHT_3       = 86.0f;
    constexpr float CHOICE_HEIGHT_4       = 68.0f;
    constexpr float CHOICE_GAP_3          = 12.0f;
    constexpr float CHOICE_GAP_4          = 8.0f;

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
    constexpr sf::FloatRect ENDING_PHOTO({528.0f, 158.0f}, {216.0f, 118.0f});
    constexpr sf::FloatRect ENDING_CHART({148.0f, 306.0f}, {596.0f, 160.0f});
    constexpr sf::FloatRect ENDING_AUDIT_BOX({772.0f, 162.0f}, {360.0f, 450.0f});
    constexpr sf::FloatRect ENDING_HEAT_BOX({788.0f, 404.0f}, {328.0f, 192.0f});
    constexpr sf::FloatRect ENDING_HEAT_BAR({808.0f, 476.0f}, {288.0f, 16.0f});
    constexpr sf::FloatRect BTN_ENDING_MENU({380.0f, 634.0f}, {240.0f, 42.0f});
    constexpr sf::FloatRect BTN_ENDING_ARCHIVES({660.0f, 634.0f}, {240.0f, 42.0f});

    // Archives & Trophy Gallery screen
    constexpr sf::FloatRect ARCHIVES_SHEET({100.0f, 32.0f}, {1080.0f, 656.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_TAB_RUNS({420.0f, 84.0f}, {214.0f, 34.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_TAB_TROPHIES({646.0f, 84.0f}, {214.0f, 34.0f});

    constexpr float ARCHIVES_ROW_X       = 132.0f;
    constexpr float ARCHIVES_ROW_START_Y = 142.0f;
    constexpr float ARCHIVES_ROW_W       = 1016.0f;
    constexpr float ARCHIVES_ROW_H       = 80.0f;
    constexpr float ARCHIVES_ROW_STEP_Y  = 92.0f;
    constexpr float ARCHIVES_DEL_BTN_X   = 1032.0f;
    constexpr float ARCHIVES_DEL_BTN_W   = 104.0f;
    constexpr float ARCHIVES_DEL_BTN_H   = 28.0f;

    // 4x2 Endings Trophy Shelf grid inside Archives
    constexpr float TROPHY_CARD_START_X = 132.0f;
    constexpr float TROPHY_CARD_START_Y = 172.0f;
    constexpr float TROPHY_CARD_W       = 242.0f;
    constexpr float TROPHY_CARD_H       = 208.0f;
    constexpr float TROPHY_CARD_STEP_X  = 258.0f;
    constexpr float TROPHY_CARD_STEP_Y  = 224.0f;

    // Unlocked Trophy Detail modal
    constexpr sf::FloatRect TROPHY_MODAL({250.0f, 88.0f}, {780.0f, 544.0f});
    constexpr sf::FloatRect TROPHY_MODAL_BANNER({280.0f, 138.0f}, {720.0f, 26.0f});
    constexpr sf::FloatRect TROPHY_MODAL_PHOTO({475.0f, 212.0f}, {330.0f, 210.0f});
    constexpr sf::FloatRect BTN_CLOSE_TROPHY_MODAL({515.0f, 568.0f}, {250.0f, 42.0f});

    constexpr sf::FloatRect BTN_ARCHIVES_PREV({132.0f, 634.0f}, {180.0f, 42.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_CLEAR({390.0f, 634.0f}, {230.0f, 42.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_BACK({650.0f, 634.0f}, {230.0f, 42.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_NEXT({968.0f, 634.0f}, {180.0f, 42.0f});

    // Status and mute banners at the bottom edge
    constexpr sf::FloatRect STATUS_BANNER({12.0f, 694.0f}, {430.0f, 22.0f});
    constexpr sf::FloatRect MUTE_BANNER({1122.0f, 694.0f}, {146.0f, 22.0f});

} // namespace Layout

#endif // LAYOUT_HPP
