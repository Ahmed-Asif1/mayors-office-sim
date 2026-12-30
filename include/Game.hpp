#ifndef GAME_HPP
#define GAME_HPP

// Main game controller. Runs the 60 FPS loop: handleEvents() -> update(dt) -> render().
// Owns the SFML window, textures/fonts (AssetManager), music/SFX (AudioManager),
// SQLite saves (DatabaseManager), and current city stats (CityState).
// Split across 4 .cpp files by job so each file stays focused and easy to navigate:
//   - src/Game.cpp               : window setup, main loop, update(), and gameplay actions
//   - src/GameInput.cpp          : mouse/keyboard event routing for every screen
//   - src/GameRender.cpp         : main menu, HUD, office desk, monthly popup, tutorial, phone call
//   - src/GameRenderOverlays.cpp : newspaper, ending screen + chart, and past-terms archive

#include "AssetManager.hpp"
#include "AudioManager.hpp"
#include "CityState.hpp"
#include "Constants.hpp"
#include "DatabaseManager.hpp"
#include "Endings.hpp"
#include "EventModels.hpp"
#include "UIWidgets.hpp"

#include <SFML/Graphics.hpp>
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

class Game {
public:
    Game();
    void run();

private:
    static constexpr int NEWS_PER_PAGE = 3;
    static constexpr int RUNS_PER_PAGE = 5;

    // One rising stat delta badge displayed briefly under the HUD after a decision or action.
    struct FloatingPopup {
        std::string text;
        std::string iconKey;
        float x = 0.0f;
        float y = 0.0f;
        float age = 0.0f;
        sf::Color color;
    };

    // Window setup and main loop (src/Game.cpp)
    void preloadAssets();
    void initButtonsAndBounds();
    void createWindow(bool fullscreen);
    void toggleFullscreen();
    void applyWindowIcon();
    void applyLetterboxView(unsigned int windowWidth, unsigned int windowHeight);
    void update(float dt);
    void updateMainMenu();
    void updateOfficeHub();
    void updateOfficeModals();
    void updateOfficeDeskProps();
    void updateDialogue(float dt);
    void updateArchives();
    void updateMouseCursor();
    bool isOfficeCursorHand() const;
    bool isArchivesCursorHand() const;
    void syncDisplayStatsImmediate();
    void spawnStatPopups(int deltaPop, int deltaReserves, int deltaPersonal);
    void showDeskToast(const std::string& tag, const std::string& headline,
                       bool urgent = false, float duration = Constants::DESK_TOAST_SECONDS);
    void triggerScreenShake(float magnitude, float duration);

    // Input handling (src/GameInput.cpp)
    void handleEvents();
    void handleKeyPressed(const sf::Event::KeyPressed& keyEvent);
    void handleOfficeHubKey(sf::Keyboard::Key key);
    void handleMainMenuClick(sf::Vector2f mousePos);
    void handleMainMenuTextEntered(char32_t unicode);
    void handleOfficeHubClick(sf::Vector2f mousePos);
    void handleDialogueClick(sf::Vector2f mousePos);
    void handleDialogueKeyPress(sf::Keyboard::Key key);
    void handleNewspaperClick(sf::Vector2f mousePos);
    void handleEndingClick(sf::Vector2f mousePos);
    void handleArchivesClick(sf::Vector2f mousePos);
    void dismissStatementModal();
    void dismissTutorial();
    void dismissOrdersModal();
    void changeTaxRate(int newIndex);
    int hitTestTaxNotch(sf::Vector2f pt) const;

    // Core screen drawing (src/GameRender.cpp)
    void render();
    void drawBackdropDim(uint8_t alpha);
    void drawDoubleFrame(sf::FloatRect outer, sf::Color fill, sf::Color outerCol,
                         sf::Color innerCol, float outerThickness = 3.0f, float inset = 8.0f);
    void renderMainMenu();
    void renderHud();
    void renderFloatingPopups();
    void renderDeskToast();
    void renderOfficeHub();
    void renderHudTooltips();
    void renderDeskTaxRegulator();
    void renderOrdersModal();
    void renderMonthlyStatementModal();
    void renderTutorialModal();
    void renderEventDialogue();
    void renderDialogueUrgentBar();
    void renderDialogueCallerPanel();
    void renderDialogueMemoSheet();
    void renderChoiceStampOverlay();
    void renderStatusBanner();

    // Overlay screen drawing (src/GameRenderOverlays.cpp)
    void renderNewspaperView();
    void renderEndingScreen();
    void renderEndingHeadlines();
    void renderEndingAuditPanel();
    void renderEndingChart(sf::FloatRect chartRect);
    void renderArchivesView();
    void renderTrophyGallery();
    void renderTrophyDetailModal();

    // Gameplay actions and screen transitions (src/Game.cpp)
    void refreshSlotSummaries();
    void refreshNextCallUrgency();
    void openNewspaper();
    void openArchives(bool startOnTrophies = false);
    void returnToMainMenu();
    void startNewTerm();
    void continueTerm();
    void buildMonthQueueIfNeeded();
    void openNextTelephoneEvent();
    void beginChoiceStamp(size_t choiceIdx);
    void commitStampedChoice();
    void onChoiceSelected(const ChoiceData& choice);
    void onUrgentCallTimedOut();
    void checkAndLogHeatRumors();
    bool checkAndTriggerImmediateEnding();
    void onAdvanceMonthClicked();
    void onPublicRallyClicked();
    void onBackroomDealClicked();
    void onEmergencyBondClicked();
    void onFleeClicked();
    void triggerEnding(EndingType ending, int monthsSurvived);
    void updateMusicForState();
    void rebuildArchivesDeleteButtons();
    bool isTypewriterFinished() const;
    int targetEventsForCurrentQueue() const;
    bool hasPendingCalls() const;
    int maxNewspaperPage() const;
    int maxArchivesPage() const;

    // Core SFML window, asset/audio loaders, SQLite DB, and active term state
    ScreenState screen_ = ScreenState::MAIN_MENU;
    sf::RenderWindow window_;
    sf::View baseView_;
    bool isFullscreen_ = false;
    sf::Vector2u lastWindowSize_{0, 0};
    AssetManager assets_;
    AudioManager audio_;
    DatabaseManager db_;
    CityState city_;

    // Data loaded from SQLite for the active screen
    std::optional<EventData> currentEvent_;
    std::optional<MonthlyStatement> statementModal_;
    std::vector<NewsEntry> newsCache_;
    std::vector<HistoryPoint> historyCache_;
    std::vector<RunRecord> pastRunsCache_;
    std::unordered_set<std::string> unlockedEndingsCache_;
    bool showTrophyTab_ = false;
    std::optional<EndingType> inspectedTrophy_;
    std::array<sf::FloatRect, 8> trophyCardBounds_;
    bool newsBadge_ = false;
    bool breakingNewsBadge_ = false;
    bool nextCallIsUrgent_ = false;
    EndingType ending_ = EndingType::NONE;
    int endingMonthsSurvived_ = 0;
    bool newTrophyUnlocked_ = false;

    // Save slot picker (Saves 1-3)
    int selectedSlotId_ = 1;
    bool confirmOverwriteMenu_ = false;
    bool confirmClearArchives_ = false;
    std::array<SaveSlotSummary, 3> slotSummaries_;
    std::array<sf::FloatRect, 3> slotCardBounds_;

    // Native OS cursors kept alive for the lifetime of the window
    std::optional<sf::Cursor> cursorArrow_;
    std::optional<sf::Cursor> cursorHand_;
    std::optional<sf::Cursor> cursorText_;
    sf::Cursor::Type currentCursorType_ = sf::Cursor::Type::Arrow;

    // Animation timers, HUD smoothing, floating popups, screen shake, and dialogue pacing
    sf::Clock animClock_;
    float elapsedSeconds_ = 0.0f;
    sf::Vector2f mouseWorldPos_{0.0f, 0.0f};
    std::string mayorNameInput_ = "Adam";
    std::string statusBanner_;
    int newspaperPage_ = 0;
    int archivesPage_ = 0;
    bool hideChoiceEffects_ = false;
    bool showTutorial_ = false;
    bool showOrdersModal_ = false;

    float displayApproval_ = static_cast<float>(Constants::START_POPULARITY);
    float displayTreasury_ = static_cast<float>(Constants::START_RESERVES);
    float displayPersonal_ = static_cast<float>(Constants::START_PERSONAL);
    float displayTaxNotch_ = static_cast<float>(Constants::DEFAULT_TAX_RATE_INDEX);
    std::vector<FloatingPopup> popups_;

    // Brief "Hot Off the Press" headline & unlock toast displayed across the upper desk
    std::string toastTag_;
    std::string toastText_;
    bool toastUrgent_ = false;
    float toastTimer_ = 0.0f;
    float toastDuration_ = Constants::DESK_TOAST_SECONDS;

    float shakeTimer_ = 0.0f;
    float shakeDuration_ = 0.0f;
    float shakeMagnitude_ = 0.0f;

    float dialogueOpenTimer_ = 0.0f;
    sf::String wrappedDialogueText_;
    float typewriterChars_ = 0.0f;
    float typewriterPauseTimer_ = 0.0f;
    size_t typewriterNonSpaceCount_ = 0; // Counts visible non-space chars to trigger every 5th tick
    float urgentTimer_ = 0.0f;
    int lastUrgentTickSec_ = 0;          // Tracks once-per-second watch ticks in the final 5 seconds
    std::optional<size_t> focusedChoiceIdx_;
    std::optional<size_t> stampedChoiceIdx_;
    float stampTimer_ = 0.0f;

    // Main menu buttons
    UIWidgets::Button btnNewTerm_;       // Play (empty slot) or New Game (occupied slot)
    UIWidgets::Button btnContinue_;      // Resume saved term
    UIWidgets::Button btnHowToPlay_;     // Opens Mayor's Briefing modal
    UIWidgets::Button btnTogglePreview_; // Blind Mode On/Off toggle
    UIWidgets::Button btnArchives_;      // Opens Past Terms & Trophies
    UIWidgets::Button btnExit_;          // Closes the game window

    // Office desk hotspots and Orders modal buttons
    UIWidgets::Hotspot phoneHotspot_;    // Left desk rotary phone (P)
    UIWidgets::Hotspot ordersHotspot_;   // Right-center Executive Orders folder (O)
    UIWidgets::Hotspot newsHotspot_;     // Far-right Newspaper stack (N)
    UIWidgets::Button btnOrdersRally_;   // Hold Public Rally button inside Orders
    UIWidgets::Button btnOrdersDeal_;    // Cut Backroom Deal button inside Orders
    UIWidgets::Button btnOrdersBond_;    // Issue Emergency Bond button inside Orders
    UIWidgets::Button btnOrdersFlee_;    // Board Midnight Charter button inside Orders
    UIWidgets::Button btnCloseOrders_;   // Close Folder button inside Orders
    UIWidgets::Button btnAdvanceMonth_;  // Bottom-center End Month / Pick Up Phone button
    UIWidgets::Button btnFlee_;          // Bottom-right Flee Country button (unlocked at $120k)
    UIWidgets::Button btnBond_;          // Bottom-left Emergency Bond button (unlocked < $20k)
    UIWidgets::Button btnHubHelp_;       // Top-right '?' briefing button
    UIWidgets::Button btnHubMute_;       // Top-right Mute button
    UIWidgets::Button btnHubFullscreen_; // Top-right Full / Window button
    UIWidgets::Button btnHubMenu_;       // Top-right Menu button
    UIWidgets::Button btnCloseStatement_;// Continue button on End-of-Month Ledger
    UIWidgets::Button btnCloseTutorial_; // Play button on Mayor's Briefing modal

    // Phone call choice cards and blind-mode toggle
    std::vector<UIWidgets::ChoiceCard> choiceCards_;
    UIWidgets::Button btnDialoguePreview_; // Top-right Blind Mode (H) toggle inside phone call

    // Newspaper, ending, and archives screen buttons
    UIWidgets::Button btnCloseNewspaper_;      // Bottom-center Close Paper button
    UIWidgets::Button btnNewsPrev_;            // Bottom-left Newer page button
    UIWidgets::Button btnNewsNext_;            // Bottom-right Older page button
    UIWidgets::Button btnEndingMenu_;          // Ending screen Main Menu button
    UIWidgets::Button btnEndingArchives_;      // Ending screen Archives & Trophies button
    UIWidgets::Button btnArchivesTabRuns_;     // Past Terms tab button
    UIWidgets::Button btnArchivesTabTrophies_; // Trophies (X/8) tab button
    UIWidgets::Button btnCloseTrophyModal_;    // Close button on Trophy Detail popup
    UIWidgets::Button btnArchivesBack_;        // Archives Back to Menu button
    UIWidgets::Button btnArchivesClear_;       // Archives Clear All History button (2-click)
    UIWidgets::Button btnArchivesPrev_;        // Archives Newer page button
    UIWidgets::Button btnArchivesNext_;        // Archives Older page button
    std::vector<std::pair<int, UIWidgets::Button>> archiveDeleteButtons_; // Per-row Delete buttons
};

#endif // GAME_HPP
