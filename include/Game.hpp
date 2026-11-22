#ifndef GAME_HPP
#define GAME_HPP

#include "AssetManager.hpp"
#include "AudioManager.hpp"
#include "CityState.hpp"
#include "DatabaseManager.hpp"
#include "EventModels.hpp"
#include "UIWidgets.hpp"

#include <SFML/Graphics.hpp>
#include <array>
#include <optional>
#include <string>
#include <utility>
#include <vector>

// Main application controller: manages the SFML window, input routing, audio cues, and screen rendering.
// Contains no stat math, gating formulas, upkeep formulas, or ending thresholds;
// all game rules live in CityState and DatabaseManager.
class Game {
public:
    Game();
    void run(); // 60 FPS loop: handleEvents, update, render

private:
    // Loop phases & window display management
    void createWindow(bool fullscreen);
    void toggleFullscreen();
    void applyWindowIcon();
    void handleEvents();
    void update(float dt);
    void render();
    void applyLetterboxView(unsigned int windowWidth, unsigned int windowHeight);

    // Screen-specific input handlers
    void handleMainMenuClick(sf::Vector2f mousePos);
    void handleMainMenuTextEntered(char32_t unicode);
    void handleOfficeHubClick(sf::Vector2f mousePos);
    void handleDialogueClick(sf::Vector2f mousePos);
    void handleDialogueKeyPress(sf::Keyboard::Key key);
    void handleNewspaperClick(sf::Vector2f mousePos);
    void handleEndingClick(sf::Vector2f mousePos);
    void handleArchivesClick(sf::Vector2f mousePos);

    // Screen-specific renderers
    void renderMainMenu();
    void renderOfficeHub();
    void renderMonthlyStatementModal();
    void renderHud();
    void renderEventDialogue();
    void renderNewspaperView();
    void renderEndingScreen();
    void renderEndingChart(sf::FloatRect chartRect);
    void renderArchivesView();
    void renderStatusBanner();

    // Workflow transitions (delegating logic to CityState & DatabaseManager)
    void refreshSlotSummaries();
    void openNewspaper();
    void openArchives();
    void returnToMainMenu();
    void startNewTerm();
    void continueTerm();
    void buildMonthQueueIfNeeded();
    void openNextTelephoneEvent();
    void onChoiceSelected(const ChoiceData& choice);
    void checkAndLogHeatRumors();
    void onAdvanceMonthClicked();
    void onEmergencyBondClicked();
    void onFleeClicked();
    void triggerEnding(EndingType ending, int monthsSurvived);
    void updateMusicForState();
    void rebuildArchivesDeleteButtons();
    int targetEventsForCurrentQueue() const;
    bool hasPendingCalls() const;
    int maxNewspaperPage() const;
    int maxArchivesPage() const;

    ScreenState screen_ = ScreenState::MAIN_MENU;
    sf::RenderWindow window_;
    bool isFullscreen_ = false;
    sf::Vector2u lastWindowSize_{0, 0};
    AssetManager assets_;
    AudioManager audio_;
    DatabaseManager db_;
    CityState city_;

    std::optional<EventData> currentEvent_;
    std::optional<MonthlyStatement> statementModal_;
    std::vector<NewsEntry> newsCache_;
    std::vector<HistoryPoint> historyCache_;
    std::vector<RunRecord> pastRunsCache_;
    bool newsBadge_ = false;
    bool breakingNewsBadge_ = false;
    EndingType ending_ = EndingType::NONE;
    int endingMonthsSurvived_ = 0;

    // 3 Save Slot state on Main Menu & 5-Notch Tax Policy Slider
    int selectedSlotId_ = 1;
    std::array<SaveSlotSummary, 3> slotSummaries_;
    std::array<sf::FloatRect, 3> slotCardBounds_;
    std::array<sf::FloatRect, Constants::NUM_TAX_RATES> taxNotchBounds_;

    // UI state & layout widgets
    sf::Clock animClock_;
    float elapsedSeconds_ = 0.0f;
    sf::Vector2f mouseWorldPos_{0.0f, 0.0f};
    std::string mayorNameInput_ = "Adam";
    std::string statusBanner_;
    int newspaperPage_ = 0;
    int archivesPage_ = 0;
    bool hideChoiceEffects_ = false;

    // Main Menu buttons
    UIWidgets::Button btnNewTerm_;
    UIWidgets::Button btnContinue_;
    UIWidgets::Button btnTogglePreview_;
    UIWidgets::Button btnArchives_;
    UIWidgets::Button btnExit_;

    // Office Hub hotspots & buttons
    UIWidgets::Hotspot phoneHotspot_;
    UIWidgets::Hotspot newsHotspot_;
    UIWidgets::Button btnAdvanceMonth_;
    UIWidgets::Button btnFlee_;
    UIWidgets::Button btnBond_;
    UIWidgets::Button btnHubMenu_;
    UIWidgets::Button btnCloseStatement_;

    // Dialogue choice cards & preview toggle
    std::vector<UIWidgets::ChoiceCard> choiceCards_;
    UIWidgets::Button btnDialoguePreview_;

    // Overlay navigation buttons
    UIWidgets::Button btnCloseNewspaper_;
    UIWidgets::Button btnNewsPrev_;
    UIWidgets::Button btnNewsNext_;
    UIWidgets::Button btnEndingMenu_;
    UIWidgets::Button btnEndingArchives_;
    UIWidgets::Button btnArchivesBack_;
    UIWidgets::Button btnArchivesClear_;
    UIWidgets::Button btnArchivesPrev_;
    UIWidgets::Button btnArchivesNext_;
    std::vector<std::pair<int, UIWidgets::Button>> archiveDeleteButtons_;
};

#endif // GAME_HPP
