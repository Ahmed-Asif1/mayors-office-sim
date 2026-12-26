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
    UIWidgets::Button btnNewTerm_;
    UIWidgets::Button btnContinue_;
    UIWidgets::Button btnHowToPlay_;
    UIWidgets::Button btnTogglePreview_;
    UIWidgets::Button btnArchives_;
    UIWidgets::Button btnExit_;

    // Office desk hotspots and action buttons
    UIWidgets::Hotspot phoneHotspot_;
    UIWidgets::Hotspot ordersHotspot_;
    UIWidgets::Hotspot newsHotspot_;
    UIWidgets::Button btnOrdersRally_;
    UIWidgets::Button btnOrdersDeal_;
    UIWidgets::Button btnOrdersBond_;
    UIWidgets::Button btnOrdersFlee_;
    UIWidgets::Button btnCloseOrders_;
    UIWidgets::Button btnAdvanceMonth_;
    UIWidgets::Button btnFlee_;
    UIWidgets::Button btnBond_;
    UIWidgets::Button btnHubHelp_;
    UIWidgets::Button btnHubMute_;
    UIWidgets::Button btnHubFullscreen_;
    UIWidgets::Button btnHubMenu_;
    UIWidgets::Button btnCloseStatement_;
    UIWidgets::Button btnCloseTutorial_;

    // Phone call choice cards and blind-mode toggle
    std::vector<UIWidgets::ChoiceCard> choiceCards_;
    UIWidgets::Button btnDialoguePreview_;

    // Newspaper, ending, and archives screen buttons
    UIWidgets::Button btnCloseNewspaper_;
    UIWidgets::Button btnNewsPrev_;
    UIWidgets::Button btnNewsNext_;
    UIWidgets::Button btnEndingMenu_;
    UIWidgets::Button btnEndingArchives_;
    UIWidgets::Button btnArchivesTabRuns_;
    UIWidgets::Button btnArchivesTabTrophies_;
    UIWidgets::Button btnCloseTrophyModal_;
    UIWidgets::Button btnArchivesBack_;
    UIWidgets::Button btnArchivesClear_;
    UIWidgets::Button btnArchivesPrev_;
    UIWidgets::Button btnArchivesNext_;
    std::vector<std::pair<int, UIWidgets::Button>> archiveDeleteButtons_;
};

#endif // GAME_HPP
