#ifndef LAYOUT_HPP
#define LAYOUT_HPP

#include <SFML/Graphics/Rect.hpp>

// All screen boxes and button positions in 1280x720 virtual coordinates.
// Kept in one namespace so Game.cpp and the render files refer to positions by name
// instead of scattering raw x/y numbers through the code.
namespace Layout {

    // Main menu (centered dark card so the office shows on both sides)
    constexpr sf::FloatRect MENU_PANEL({350.0f, 56.0f}, {580.0f, 608.0f});          // Main menu outer box
    constexpr sf::FloatRect MENU_SEAL_BOX({544.0f, 76.0f}, {86.0f, 86.0f});         // City seal badge at top
    constexpr sf::FloatRect MENU_PORTRAIT_RIGHT({648.0f, 74.0f}, {90.0f, 90.0f});   // Mayor portrait next to seal
    constexpr sf::FloatRect MENU_PORTRAIT_CENTER({595.0f, 74.0f}, {90.0f, 90.0f});  // Centered portrait if seal is missing

    constexpr float SLOT_CARD_START_X = 384.0f; // Save Slot 1-3 card row
    constexpr float SLOT_CARD_Y       = 258.0f;
    constexpr float SLOT_CARD_STEP_X  = 174.0f;
    constexpr float SLOT_CARD_W       = 164.0f;
    constexpr float SLOT_CARD_H       = 82.0f;

    constexpr sf::FloatRect MENU_NAME_BOX({384.0f, 358.0f}, {512.0f, 44.0f});       // Mayor name text input box
    constexpr sf::FloatRect BTN_PLAY_EMPTY({384.0f, 418.0f}, {512.0f, 50.0f});      // Main menu Play button (empty slot)
    constexpr sf::FloatRect BTN_CONTINUE({384.0f, 418.0f}, {314.0f, 50.0f});        // Main menu Resume button (saved slot)
    constexpr sf::FloatRect BTN_NEW_TERM({710.0f, 418.0f}, {186.0f, 50.0f});        // Main menu New Game button

    constexpr sf::FloatRect BTN_HOW_TO_PLAY({384.0f, 514.0f}, {120.0f, 42.0f});     // Bottom-left How to Play button
    constexpr sf::FloatRect BTN_TOGGLE_PREVIEW({514.0f, 514.0f}, {126.0f, 42.0f});  // Blind Mode toggle button
    constexpr sf::FloatRect BTN_ARCHIVES({650.0f, 514.0f}, {120.0f, 42.0f});        // Past Terms & Trophies button
    constexpr sf::FloatRect BTN_EXIT({780.0f, 514.0f}, {116.0f, 42.0f});            // Bottom-right Quit button

    // Top HUD ribbon (runs left to right across the top of the screen)
    constexpr sf::FloatRect HUD_BAR({0.0f, 0.0f}, {1280.0f, 60.0f});                // Full top HUD strip
    constexpr sf::FloatRect HUD_APPROVAL_BOX({260.0f, 6.0f}, {264.0f, 48.0f});      // Approval stat area + popup anchor
    constexpr sf::FloatRect HUD_APPROVAL_BAR({306.0f, 36.0f}, {204.0f, 12.0f});     // Approval progress bar
    constexpr sf::FloatRect HUD_TREASURY_BOX({536.0f, 6.0f}, {284.0f, 48.0f});      // City Treasury stat area
    constexpr sf::FloatRect HUD_PERSONAL_BOX({832.0f, 6.0f}, {182.0f, 48.0f});      // Personal Cash area (clickable at $120k)
    constexpr sf::FloatRect BTN_HUB_HELP({1022.0f, 12.0f}, {34.0f, 36.0f});         // Top-right '?' tutorial button
    constexpr sf::FloatRect BTN_HUB_MUTE({1062.0f, 12.0f}, {58.0f, 36.0f});         // Top-right Mute button
    constexpr sf::FloatRect BTN_HUB_FULLSCREEN({1126.0f, 12.0f}, {66.0f, 36.0f});   // Top-right Full / Window button
    constexpr sf::FloatRect BTN_HUB_MENU({1198.0f, 12.0f}, {66.0f, 36.0f});         // Top-right Menu button

    // Brass Tax Regulator prop on the mahogany desk
    constexpr sf::FloatRect DESK_TAX_PROP({396.0f, 460.0f}, {188.0f, 124.0f});      // Clickable 5-notch tax lever sprite
    constexpr sf::FloatRect DESK_TAX_PLATE({384.0f, 588.0f}, {212.0f, 28.0f});      // Nameplate right under the tax lever

    // Brief headline strip on the desk (sits below floating HUD popups so they never overlap)
    constexpr sf::FloatRect DESK_TOAST({250.0f, 144.0f}, {780.0f, 36.0f});

    // Bottom desk action bar
    constexpr sf::FloatRect BTN_BOND({68.0f, 646.0f}, {310.0f, 44.0f});             // Bottom-left Emergency Bond button
    constexpr sf::FloatRect BTN_ADVANCE_MONTH({410.0f, 646.0f}, {460.0f, 44.0f});   // Bottom-center End Month / Answer Phone button
    constexpr sf::FloatRect BTN_FLEE({902.0f, 646.0f}, {310.0f, 44.0f});            // Bottom-right Flee Country button

    // Executive Orders Dossier modal (opened by clicking the Manila Folder on the desk)
    constexpr sf::FloatRect ORDERS_MODAL({260.0f, 118.0f}, {760.0f, 484.0f});
    constexpr sf::FloatRect ORDERS_CARD_RALLY({296.0f, 206.0f}, {332.0f, 168.0f});
    constexpr sf::FloatRect ORDERS_CARD_DEAL({652.0f, 206.0f}, {332.0f, 168.0f});
    constexpr sf::FloatRect BTN_ORDERS_RALLY({316.0f, 318.0f}, {292.0f, 40.0f});
    constexpr sf::FloatRect BTN_ORDERS_DEAL({672.0f, 318.0f}, {292.0f, 40.0f});
    constexpr sf::FloatRect ORDERS_EMERGENCY_BOND({296.0f, 404.0f}, {332.0f, 112.0f});
    constexpr sf::FloatRect ORDERS_EMERGENCY_FLEE({652.0f, 404.0f}, {332.0f, 112.0f});
    constexpr sf::FloatRect BTN_ORDERS_BOND({316.0f, 464.0f}, {292.0f, 38.0f});
    constexpr sf::FloatRect BTN_ORDERS_FLEE({672.0f, 464.0f}, {292.0f, 38.0f});
    constexpr sf::FloatRect BTN_CLOSE_ORDERS({510.0f, 538.0f}, {260.0f, 42.0f});

    // End-of-month summary popup
    constexpr sf::FloatRect STATEMENT_MODAL({360.0f, 150.0f}, {560.0f, 412.0f});
    constexpr sf::FloatRect BTN_CLOSE_STATEMENT({470.0f, 496.0f}, {340.0f, 44.0f});

    // Visual How to Play tutorial overlay (polished 1950s editorial dossier)
    constexpr sf::FloatRect TUTORIAL_MODAL({220.0f, 124.0f}, {840.0f, 472.0f});
    constexpr sf::FloatRect BTN_CLOSE_TUTORIAL({490.0f, 526.0f}, {300.0f, 46.0f});

    // Phone call dialogue screen
    constexpr sf::FloatRect DIALOGUE_PANEL({68.0f, 76.0f}, {1144.0f, 618.0f});
    constexpr sf::FloatRect DIALOGUE_URGENT_BAR({96.0f, 90.0f}, {1088.0f, 26.0f});
    constexpr sf::FloatRect DIALOGUE_PHOTO_MOUNT({96.0f, 124.0f}, {232.0f, 252.0f});
    constexpr sf::FloatRect DIALOGUE_PORTRAIT({108.0f, 134.0f}, {208.0f, 208.0f});
    constexpr sf::FloatRect DIALOGUE_NAMEPLATE({96.0f, 334.0f}, {232.0f, 36.0f});
    constexpr sf::FloatRect DIALOGUE_MEMO_SHEET({346.0f, 124.0f}, {838.0f, 252.0f});
    constexpr sf::FloatRect BTN_DIALOGUE_PREVIEW({1010.0f, 132.0f}, {158.0f, 28.0f});

    constexpr float CHOICE_CARD_X         = 96.0f;
    constexpr float CHOICE_CARD_W         = 1088.0f;
    constexpr float CHOICE_START_Y_3      = 394.0f;
    constexpr float CHOICE_START_Y_4      = 388.0f;
    constexpr float CHOICE_HEIGHT_3       = 86.0f;
    constexpr float CHOICE_HEIGHT_4       = 66.0f;
    constexpr float CHOICE_GAP_3          = 12.0f;
    constexpr float CHOICE_GAP_4          = 8.0f;

    // Broadsheet Newspaper overlay
    constexpr sf::FloatRect NEWSPAPER_SHEET({164.0f, 26.0f}, {952.0f, 668.0f});     // Full newspaper page
    constexpr sf::FloatRect NEWSPAPER_EAR_LEFT({196.0f, 44.0f}, {152.0f, 44.0f});   // Top-left edition box
    constexpr sf::FloatRect NEWSPAPER_EAR_RIGHT({932.0f, 44.0f}, {152.0f, 44.0f});  // Top-right weather/edition box
    constexpr sf::FloatRect BTN_NEWS_PREV({196.0f, 638.0f}, {200.0f, 40.0f});       // Bottom-left Newer page button
    constexpr sf::FloatRect BTN_NEWS_CLOSE({520.0f, 638.0f}, {240.0f, 40.0f});      // Bottom-center Close Paper button
    constexpr sf::FloatRect BTN_NEWS_NEXT({884.0f, 638.0f}, {200.0f, 40.0f});       // Bottom-right Older page button

    // Ending Special Edition screen
    constexpr sf::FloatRect ENDING_SHEET({112.0f, 24.0f}, {1056.0f, 672.0f});       // Full ending newspaper sheet
    constexpr sf::FloatRect ENDING_BANNER({144.0f, 72.0f}, {992.0f, 26.0f});        // Colored verdict banner strip
    constexpr sf::FloatRect ENDING_PHOTO({514.0f, 158.0f}, {232.0f, 134.0f});       // Ending pixel-art photo frame
    constexpr sf::FloatRect ENDING_CHART({144.0f, 314.0f}, {602.0f, 154.0f});       // 12-month Approval & Treasury graph
    constexpr sf::FloatRect ENDING_AUDIT_BOX({772.0f, 160.0f}, {364.0f, 454.0f});   // Right-side final stats panel
    constexpr sf::FloatRect ENDING_HEAT_BOX({788.0f, 406.0f}, {332.0f, 192.0f});    // Hidden Corruption Heat reveal box
    constexpr sf::FloatRect ENDING_HEAT_BAR({808.0f, 488.0f}, {292.0f, 16.0f});     // Heat meter bar (with 85% raid tick)
    constexpr sf::FloatRect BTN_ENDING_MENU({380.0f, 636.0f}, {240.0f, 42.0f});     // Bottom-left Main Menu button
    constexpr sf::FloatRect BTN_ENDING_ARCHIVES({660.0f, 636.0f}, {240.0f, 42.0f}); // Bottom-right Archives & Trophies button

    // Archives & Trophy Gallery screen
    constexpr sf::FloatRect ARCHIVES_SHEET({100.0f, 30.0f}, {1080.0f, 660.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_TAB_RUNS({420.0f, 82.0f}, {214.0f, 34.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_TAB_TROPHIES({646.0f, 82.0f}, {214.0f, 34.0f});

    // Past Terms Career Summary strip + run rows inside Archives
    constexpr sf::FloatRect ARCHIVES_CAREER_BAR({132.0f, 138.0f}, {1016.0f, 44.0f});
    constexpr float ARCHIVES_ROW_X       = 132.0f;
    constexpr float ARCHIVES_ROW_START_Y = 194.0f;
    constexpr float ARCHIVES_ROW_W       = 1016.0f;
    constexpr float ARCHIVES_ROW_H       = 74.0f;
    constexpr float ARCHIVES_ROW_STEP_Y  = 84.0f;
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
    constexpr sf::FloatRect TROPHY_MODAL_PHOTO({475.0f, 210.0f}, {330.0f, 194.0f});
    constexpr sf::FloatRect BTN_CLOSE_TROPHY_MODAL({515.0f, 568.0f}, {250.0f, 42.0f});

    constexpr sf::FloatRect BTN_ARCHIVES_PREV({132.0f, 636.0f}, {180.0f, 42.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_CLEAR({390.0f, 636.0f}, {230.0f, 42.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_BACK({650.0f, 636.0f}, {230.0f, 42.0f});
    constexpr sf::FloatRect BTN_ARCHIVES_NEXT({968.0f, 636.0f}, {180.0f, 42.0f});

    // Status banner at bottom-left (only appears on database/asset warnings)
    constexpr sf::FloatRect STATUS_BANNER({12.0f, 694.0f}, {430.0f, 22.0f});

} // namespace Layout

#endif // LAYOUT_HPP
