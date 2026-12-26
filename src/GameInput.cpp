// Handles all SFML window, keyboard, and mouse events for every screen.
// Connects to gameplay actions in src/Game.cpp.
#include "Game.hpp"
#include "Layout.hpp"

using namespace std;

// Polls SFML 3 window events and routes input to the active screen.
// In SFML 3, pollEvent() returns std::optional<sf::Event>; we check its type with
// event->is<...>() or extract its data pointer with event->getIf<...>().
// Mouse clicks map through baseView_ so coordinates stay in 1280x720 even during resize or shake.
void Game::handleEvents() {
    while (const optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
            return;
        }

        if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            applyLetterboxView(resized->size.x, resized->size.y);
            mouseWorldPos_ = window_.mapPixelToCoords(sf::Mouse::getPosition(window_), baseView_);
        }

        if (const auto* moved = event->getIf<sf::Event::MouseMoved>()) {
            mouseWorldPos_ = window_.mapPixelToCoords(moved->position, baseView_);
            if (screen_ == ScreenState::EVENT_DIALOGUE) {
                focusedChoiceIdx_.reset();
            }
        }

        if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
            if (wheel->wheel == sf::Mouse::Wheel::Vertical && !showTutorial_) {
                if (screen_ == ScreenState::NEWSPAPER_VIEW) {
                    if (wheel->delta > 0.0f && newspaperPage_ > 0) {
                        audio_.playSfx("page_flip");
                        --newspaperPage_;
                    } else if (wheel->delta < 0.0f && newspaperPage_ < maxNewspaperPage()) {
                        audio_.playSfx("page_flip");
                        ++newspaperPage_;
                    }
                } else if (screen_ == ScreenState::ARCHIVES_VIEW && !showTrophyTab_ && !inspectedTrophy_) {
                    if (wheel->delta > 0.0f && archivesPage_ > 0) {
                        confirmClearArchives_ = false;
                        audio_.playSfx("page_flip");
                        --archivesPage_;
                        rebuildArchivesDeleteButtons();
                    } else if (wheel->delta < 0.0f && archivesPage_ < maxArchivesPage()) {
                        confirmClearArchives_ = false;
                        audio_.playSfx("page_flip");
                        ++archivesPage_;
                        rebuildArchivesDeleteButtons();
                    }
                }
            }
        }

        if (const auto* entered = event->getIf<sf::Event::TextEntered>()) {
            if (screen_ == ScreenState::MAIN_MENU) {
                handleMainMenuTextEntered(entered->unicode);
            }
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::F11 ||
                (keyPressed->code == sf::Keyboard::Key::Enter && keyPressed->alt)) {
                toggleFullscreen();
                return; // Recreating the window invalidates leftover events in this frame
            }
            handleKeyPressed(*keyPressed);
        }

        if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseBtn->button == sf::Mouse::Button::Left) {
                const sf::Vector2f clickPos = window_.mapPixelToCoords(mouseBtn->position, baseView_);
                mouseWorldPos_ = clickPos;

                switch (screen_) {
                    case ScreenState::MAIN_MENU:      handleMainMenuClick(clickPos); break;
                    case ScreenState::OFFICE_HUB:     handleOfficeHubClick(clickPos); break;
                    case ScreenState::EVENT_DIALOGUE: handleDialogueClick(clickPos); break;
                    case ScreenState::NEWSPAPER_VIEW: handleNewspaperClick(clickPos); break;
                    case ScreenState::ENDING_SCREEN:  handleEndingClick(clickPos); break;
                    case ScreenState::ARCHIVES_VIEW:  handleArchivesClick(clickPos); break;
                }
            }
        }
    }
}

// Routes keyboard presses to whichever screen is currently open.
void Game::handleKeyPressed(const sf::Event::KeyPressed& keyEvent) {
    const sf::Keyboard::Key key = keyEvent.code;

    // Ignore 'M' on the main menu so the player can type it in the mayor's name.
    if (key == sf::Keyboard::Key::M && screen_ != ScreenState::MAIN_MENU) {
        audio_.toggleMute();
        return;
    }

    if (showTutorial_) {
        if (key == sf::Keyboard::Key::Escape ||
            key == sf::Keyboard::Key::Space ||
            key == sf::Keyboard::Key::Enter) {
            dismissTutorial();
        }
        return;
    }

    switch (screen_) {
        case ScreenState::EVENT_DIALOGUE:
            handleDialogueKeyPress(key);
            break;
        case ScreenState::OFFICE_HUB:
            handleOfficeHubKey(key);
            break;
        case ScreenState::NEWSPAPER_VIEW:
            if (key == sf::Keyboard::Key::Escape) {
                audio_.playSfx("page_flip");
                screen_ = ScreenState::OFFICE_HUB;
            } else if ((key == sf::Keyboard::Key::Left || key == sf::Keyboard::Key::PageUp) && newspaperPage_ > 0) {
                audio_.playSfx("page_flip");
                --newspaperPage_;
            } else if ((key == sf::Keyboard::Key::Right || key == sf::Keyboard::Key::PageDown) && newspaperPage_ < maxNewspaperPage()) {
                audio_.playSfx("page_flip");
                ++newspaperPage_;
            }
            break;
        case ScreenState::ENDING_SCREEN:
            if (key == sf::Keyboard::Key::Escape ||
                key == sf::Keyboard::Key::Enter ||
                key == sf::Keyboard::Key::Space) {
                returnToMainMenu();
            }
            break;
        case ScreenState::ARCHIVES_VIEW:
            if (inspectedTrophy_) {
                if (key == sf::Keyboard::Key::Escape ||
                    key == sf::Keyboard::Key::Space ||
                    key == sf::Keyboard::Key::Enter) {
                    audio_.playSfx("page_flip");
                    inspectedTrophy_.reset();
                }
            } else if (key == sf::Keyboard::Key::Escape) {
                if (confirmClearArchives_) {
                    confirmClearArchives_ = false;
                    audio_.playSfx("page_flip");
                } else {
                    returnToMainMenu();
                }
            } else if (!showTrophyTab_ && (key == sf::Keyboard::Key::Left || key == sf::Keyboard::Key::PageUp) && archivesPage_ > 0) {
                confirmClearArchives_ = false;
                audio_.playSfx("page_flip");
                --archivesPage_;
                rebuildArchivesDeleteButtons();
            } else if (!showTrophyTab_ && (key == sf::Keyboard::Key::Right || key == sf::Keyboard::Key::PageDown) && archivesPage_ < maxArchivesPage()) {
                confirmClearArchives_ = false;
                audio_.playSfx("page_flip");
                ++archivesPage_;
                rebuildArchivesDeleteButtons();
            }
            break;
        case ScreenState::MAIN_MENU:
            if (key == sf::Keyboard::Key::Escape) {
                confirmOverwriteMenu_ = false;
            } else if (key == sf::Keyboard::Key::Enter) {
                const SaveSlotSummary& sel = slotSummaries_[static_cast<size_t>(selectedSlotId_ - 1)];
                audio_.playSfx("stamp_thud");
                if (sel.occupied) {
                    confirmOverwriteMenu_ = false;
                    continueTerm();
                } else {
                    startNewTerm();
                }
            }
            break;
    }
}

// Closes the end-of-month popup and rings the phone if the new month has calls waiting.
void Game::dismissStatementModal() {
    statementModal_.reset();
    if (hasPendingCalls()) {
        audio_.playSfx("phone_ring");
    }
}

// Closes the visual How to Play overlay and rings the phone if starting a term with calls waiting.
void Game::dismissTutorial() {
    showTutorial_ = false;
    audio_.playSfx("page_flip");
    if (screen_ == ScreenState::OFFICE_HUB && !statementModal_ && hasPendingCalls()) {
        audio_.playSfx("phone_ring");
    }
}

// Closes the Executive Orders dossier modal.
void Game::dismissOrdersModal() {
    showOrdersModal_ = false;
    audio_.playSfx("page_flip");
}

// Changes the tax slider level if valid, saves the change, and plays a crisp click sound.
void Game::changeTaxRate(int newIndex) {
    if (newIndex < 0 || newIndex >= Constants::NUM_TAX_RATES || newIndex == city_.taxRateIndex) {
        return;
    }
    city_.setTaxRate(newIndex);
    db_.saveGame(city_);
    audio_.playSfx("clock_tick");
}

// Maps a click on the Brass Tax Regulator prop (or its nameplate) to notch 0..4, or -1 if outside.
int Game::hitTestTaxNotch(sf::Vector2f pt) const {
    const sf::FloatRect hitArea(
        {Layout::DESK_TAX_PLATE.position.x, Layout::DESK_TAX_PROP.position.y},
        {Layout::DESK_TAX_PLATE.size.x,
         (Layout::DESK_TAX_PLATE.position.y + Layout::DESK_TAX_PLATE.size.y) - Layout::DESK_TAX_PROP.position.y}
    );
    if (!hitArea.contains(pt)) {
        return -1;
    }
    // The brass faceplate sits left of the wooden box's 3D right side, so the 5 notch centers
    // run from u = 0.218 to 0.656 (matching renderDeskTaxRegulator()). Rounding picks the nearest
    // notch symmetrically so clicking Notch 4 (Austerity) never slips back into Notch 3.
    const float trackLeft  = Layout::DESK_TAX_PROP.position.x + Layout::DESK_TAX_PROP.size.x * 0.218f;
    const float trackRight = Layout::DESK_TAX_PROP.position.x + Layout::DESK_TAX_PROP.size.x * 0.656f;
    const float frac = (pt.x - trackLeft) / (trackRight - trackLeft);
    const int idx = static_cast<int>(round(frac * static_cast<float>(Constants::NUM_TAX_RATES - 1)));
    return (idx < 0) ? 0 : ((idx >= Constants::NUM_TAX_RATES) ? (Constants::NUM_TAX_RATES - 1) : idx);
}

// Keyboard shortcuts on the office desk:
// P/C = answer phone, O = Executive Orders folder, N = newspaper,
// Space/Enter = end month, Left/Right = slide tax lever.
void Game::handleOfficeHubKey(sf::Keyboard::Key key) {
    if (statementModal_) {
        if (key == sf::Keyboard::Key::Space ||
            key == sf::Keyboard::Key::Enter ||
            key == sf::Keyboard::Key::Escape) {
            dismissStatementModal();
        }
        return;
    }

    if (showOrdersModal_) {
        if (key == sf::Keyboard::Key::Escape || key == sf::Keyboard::Key::O) {
            dismissOrdersModal();
        } else if ((key == sf::Keyboard::Key::Num1 || key == sf::Keyboard::Key::Numpad1) && city_.canPerformPublicRally()) {
            onPublicRallyClicked();
        } else if ((key == sf::Keyboard::Key::Num2 || key == sf::Keyboard::Key::Numpad2) && city_.canPerformBackroomDeal()) {
            onBackroomDealClicked();
        } else if ((key == sf::Keyboard::Key::Num3 || key == sf::Keyboard::Key::Numpad3) && city_.canIssueEmergencyBond()) {
            onEmergencyBondClicked();
        } else if ((key == sf::Keyboard::Key::Num4 || key == sf::Keyboard::Key::Numpad4) && city_.canFlee()) {
            onFleeClicked();
        }
        return;
    }

    if (key == sf::Keyboard::Key::P || key == sf::Keyboard::Key::C) {
        if (hasPendingCalls()) {
            openNextTelephoneEvent();
        }
    } else if (key == sf::Keyboard::Key::O) {
        audio_.playSfx("page_flip");
        showOrdersModal_ = true;
    } else if (key == sf::Keyboard::Key::N) {
        openNewspaper();
    } else if (key == sf::Keyboard::Key::Space || key == sf::Keyboard::Key::Enter) {
        if (!hasPendingCalls()) {
            audio_.playSfx("stamp_thud");
            onAdvanceMonthClicked();
        }
    } else if (key == sf::Keyboard::Key::Left || key == sf::Keyboard::Key::LBracket) {
        changeTaxRate(city_.taxRateIndex - 1);
    } else if (key == sf::Keyboard::Key::Right || key == sf::Keyboard::Key::RBracket) {
        changeTaxRate(city_.taxRateIndex + 1);
    } else if (key == sf::Keyboard::Key::F1 || key == sf::Keyboard::Key::Slash) {
        audio_.playSfx("page_flip");
        showTutorial_ = true;
    }
}

// Handles typing the mayor's name on the Main Menu (Backspace deletes, max 18 ASCII chars).
void Game::handleMainMenuTextEntered(char32_t unicode) {
    if (showTutorial_) {
        return;
    }
    confirmOverwriteMenu_ = false;
    if (unicode == 8) {
        if (!mayorNameInput_.empty()) {
            mayorNameInput_.pop_back();
        }
    } else if (unicode >= 32 && unicode < 127) {
        if (mayorNameInput_.size() < 18) {
            mayorNameInput_.push_back(static_cast<char>(unicode));
        }
    }
}

// Handles clicks on Save 1/2/3 cards and Main Menu buttons (including inline overwrite confirmation).
void Game::handleMainMenuClick(sf::Vector2f mousePos) {
    if (showTutorial_) {
        if (btnCloseTutorial_.contains(mousePos) || !Layout::TUTORIAL_MODAL.contains(mousePos)) {
            dismissTutorial();
        }
        return;
    }

    for (int i = 0; i < 3; ++i) {
        const size_t idx = static_cast<size_t>(i);
        if (slotCardBounds_[idx].contains(mousePos)) {
            confirmOverwriteMenu_ = false;
            if (selectedSlotId_ != i + 1) {
                selectedSlotId_ = i + 1;
                audio_.playSfx("page_flip");
                const SaveSlotSummary& summary = slotSummaries_[idx];
                if (summary.occupied && !summary.mayorName.empty()) {
                    mayorNameInput_ = UIWidgets::sanitizeMayorName(summary.mayorName);
                }
            }
            return;
        }
    }

    const SaveSlotSummary& sel = slotSummaries_[static_cast<size_t>(selectedSlotId_ - 1)];

    if (sel.occupied && btnContinue_.enabled && btnContinue_.contains(mousePos)) {
        confirmOverwriteMenu_ = false;
        audio_.playSfx("stamp_thud");
        continueTerm();
        return;
    }

    if (btnNewTerm_.contains(mousePos)) {
        if (sel.occupied && !confirmOverwriteMenu_) {
            // Require a second click before overwriting an existing save.
            confirmOverwriteMenu_ = true;
            audio_.playSfx("page_flip");
            return;
        }
        audio_.playSfx("stamp_thud");
        startNewTerm();
        return;
    }

    confirmOverwriteMenu_ = false;

    if (btnHowToPlay_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        showTutorial_ = true;
    } else if (btnTogglePreview_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        hideChoiceEffects_ = !hideChoiceEffects_;
    } else if (btnArchives_.contains(mousePos)) {
        openArchives();
    } else if (btnExit_.contains(mousePos)) {
        window_.close();
    }
}

// Handles clicks on the office desk: HUD controls, 4 desk props, Executive Orders modal, and bottom bar.
void Game::handleOfficeHubClick(sf::Vector2f mousePos) {
    if (showTutorial_) {
        if (btnCloseTutorial_.contains(mousePos) || !Layout::TUTORIAL_MODAL.contains(mousePos)) {
            dismissTutorial();
        }
        return;
    }

    if (statementModal_) {
        if (btnCloseStatement_.contains(mousePos) || !Layout::STATEMENT_MODAL.contains(mousePos)) {
            dismissStatementModal();
        }
        return;
    }

    if (showOrdersModal_) {
        if (btnCloseOrders_.contains(mousePos) || !Layout::ORDERS_MODAL.contains(mousePos)) {
            dismissOrdersModal();
            return;
        }
        if (city_.canPerformPublicRally() && btnOrdersRally_.contains(mousePos)) {
            onPublicRallyClicked();
            return;
        }
        if (city_.canPerformBackroomDeal() && btnOrdersDeal_.contains(mousePos)) {
            onBackroomDealClicked();
            return;
        }
        if (city_.canIssueEmergencyBond() && btnOrdersBond_.contains(mousePos)) {
            onEmergencyBondClicked();
            return;
        }
        if (city_.canFlee() && btnOrdersFlee_.contains(mousePos)) {
            onFleeClicked();
            return;
        }
        return;
    }

    if (btnHubHelp_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        showTutorial_ = true;
        return;
    }

    if (btnHubMute_.contains(mousePos)) {
        audio_.toggleMute();
        return;
    }

    if (btnHubFullscreen_.contains(mousePos)) {
        toggleFullscreen();
        return;
    }

    if (btnHubMenu_.contains(mousePos)) {
        db_.saveGame(city_);
        returnToMainMenu();
        return;
    }

    if (toastTimer_ > 0.0f && Layout::DESK_TOAST.contains(mousePos)) {
        toastTimer_ = 0.0f;
        audio_.playSfx("page_flip");
        return;
    }

    // Once $120k is stashed, clicking Personal Cash in the HUD opens Orders directly for flight.
    if (city_.canFlee() && Layout::HUD_PERSONAL_BOX.contains(mousePos)) {
        audio_.playSfx("page_flip");
        showOrdersModal_ = true;
        return;
    }

    const int taxIdx = hitTestTaxNotch(mousePos);
    if (taxIdx >= 0) {
        changeTaxRate(taxIdx);
        return;
    }

    if (ordersHotspot_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        showOrdersModal_ = true;
        return;
    }

    if (phoneHotspot_.contains(mousePos)) {
        if (hasPendingCalls()) {
            openNextTelephoneEvent();
        }
        return;
    }

    if (newsHotspot_.contains(mousePos)) {
        openNewspaper();
        return;
    }

    if (btnAdvanceMonth_.contains(mousePos)) {
        if (hasPendingCalls()) {
            openNextTelephoneEvent();
        } else {
            audio_.playSfx("stamp_thud");
            onAdvanceMonthClicked();
        }
        return;
    }

    if (city_.canIssueEmergencyBond() && btnBond_.contains(mousePos)) {
        onEmergencyBondClicked();
        return;
    }

    if (city_.canFlee() && btnFlee_.contains(mousePos)) {
        onFleeClicked();
        return;
    }
}

// Handles clicks during a phone call: Blind Mode toggle, choice card stamp, or typewriter skip.
void Game::handleDialogueClick(sf::Vector2f mousePos) {
    if (!currentEvent_) {
        screen_ = ScreenState::OFFICE_HUB;
        return;
    }

    // Lock input during the 0.36s rubber-stamp animation so choices cannot double-fire.
    if (stampedChoiceIdx_) {
        return;
    }

    if (btnDialoguePreview_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        hideChoiceEffects_ = !hideChoiceEffects_;
        return;
    }

    for (size_t i = 0; i < choiceCards_.size() && i < currentEvent_->choices.size(); ++i) {
        if (choiceCards_[i].enabled && choiceCards_[i].contains(mousePos)) {
            beginChoiceStamp(i);
            return;
        }
    }

    // Clicking anywhere else while the caller is still typing finishes the line instantly.
    if (!isTypewriterFinished()) {
        typewriterChars_      = static_cast<float>(wrappedDialogueText_.getSize());
        typewriterPauseTimer_ = 0.0f;
    }
}

// Keyboard shortcuts during a phone call: Space/Enter skips typewriter or confirms focused choice,
// Up/Down moves keyboard focus across unlocked choices, 1-4 picks directly, H toggles Blind Mode.
void Game::handleDialogueKeyPress(sf::Keyboard::Key key) {
    if (!currentEvent_ || stampedChoiceIdx_) {
        return;
    }
    if (key == sf::Keyboard::Key::Space || key == sf::Keyboard::Key::Enter) {
        if (!isTypewriterFinished()) {
            typewriterChars_      = static_cast<float>(wrappedDialogueText_.getSize());
            typewriterPauseTimer_ = 0.0f;
        } else if (focusedChoiceIdx_ && *focusedChoiceIdx_ < choiceCards_.size() &&
                   choiceCards_[*focusedChoiceIdx_].enabled) {
            beginChoiceStamp(*focusedChoiceIdx_);
        }
        return;
    }
    if (key == sf::Keyboard::Key::Up || key == sf::Keyboard::Key::Down) {
        const size_t total = choiceCards_.size();
        if (total == 0) {
            return;
        }
        const int step = (key == sf::Keyboard::Key::Down) ? 1 : -1;
        size_t start = 0;
        if (focusedChoiceIdx_ && *focusedChoiceIdx_ < total) {
            start = (*focusedChoiceIdx_ + static_cast<size_t>(static_cast<int>(total) + step)) % total;
        } else if (step < 0) {
            start = total - 1;
        }
        for (size_t offset = 0; offset < total; ++offset) {
            const size_t idx = (start + static_cast<size_t>(static_cast<int>(total) + step * static_cast<int>(offset))) % total;
            if (choiceCards_[idx].enabled) {
                focusedChoiceIdx_ = idx;
                break;
            }
        }
        return;
    }
    if (key == sf::Keyboard::Key::H) {
        audio_.playSfx("page_flip");
        hideChoiceEffects_ = !hideChoiceEffects_;
        return;
    }

    int idx = -1;
    if (key == sf::Keyboard::Key::Num1 || key == sf::Keyboard::Key::Numpad1) idx = 0;
    if (key == sf::Keyboard::Key::Num2 || key == sf::Keyboard::Key::Numpad2) idx = 1;
    if (key == sf::Keyboard::Key::Num3 || key == sf::Keyboard::Key::Numpad3) idx = 2;
    if (key == sf::Keyboard::Key::Num4 || key == sf::Keyboard::Key::Numpad4) idx = 3;

    if (idx >= 0 && static_cast<size_t>(idx) < choiceCards_.size()) {
        const size_t choiceIdx = static_cast<size_t>(idx);
        if (choiceCards_[choiceIdx].enabled) {
            beginChoiceStamp(choiceIdx);
        }
    }
}

// Handles page flipping, closing, and backdrop click-to-close on the Newspaper screen.
void Game::handleNewspaperClick(sf::Vector2f mousePos) {
    if (btnCloseNewspaper_.contains(mousePos) || !Layout::NEWSPAPER_SHEET.contains(mousePos)) {
        audio_.playSfx("page_flip");
        screen_ = ScreenState::OFFICE_HUB;
        return;
    }
    if (newspaperPage_ > 0 && btnNewsPrev_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        --newspaperPage_;
        return;
    }
    if (newspaperPage_ < maxNewspaperPage() && btnNewsNext_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        ++newspaperPage_;
        return;
    }
}

// Handles Return to Menu and View Past Terms buttons on the Ending screen.
void Game::handleEndingClick(sf::Vector2f mousePos) {
    if (btnEndingMenu_.contains(mousePos)) {
        returnToMainMenu();
        return;
    }
    if (btnEndingArchives_.contains(mousePos)) {
        openArchives(newTrophyUnlocked_);
        return;
    }
}

// Handles tab switches, trophy modal clicks, pagination, 2-step Clear All, and per-row Delete on Archives.
void Game::handleArchivesClick(sf::Vector2f mousePos) {
    if (inspectedTrophy_) {
        if (btnCloseTrophyModal_.contains(mousePos) || !Layout::TROPHY_MODAL.contains(mousePos)) {
            audio_.playSfx("page_flip");
            inspectedTrophy_.reset();
        }
        return;
    }

    if (btnArchivesTabRuns_.contains(mousePos)) {
        confirmClearArchives_ = false;
        if (showTrophyTab_) {
            audio_.playSfx("page_flip");
            showTrophyTab_ = false;
        }
        return;
    }
    if (btnArchivesTabTrophies_.contains(mousePos)) {
        confirmClearArchives_ = false;
        if (!showTrophyTab_) {
            audio_.playSfx("page_flip");
            showTrophyTab_ = true;
        }
        return;
    }

    if (btnArchivesBack_.contains(mousePos)) {
        returnToMainMenu();
        return;
    }

    if (showTrophyTab_) {
        confirmClearArchives_ = false;
        for (size_t i = 0; i < 8; ++i) {
            if (trophyCardBounds_[i].contains(mousePos)) {
                audio_.playSfx("page_flip");
                inspectedTrophy_ = ALL_ENDINGS[i];
                return;
            }
        }
        return;
    }

    if (!pastRunsCache_.empty() && btnArchivesClear_.contains(mousePos)) {
        if (!confirmClearArchives_) {
            confirmClearArchives_ = true;
            audio_.playSfx("page_flip");
            return;
        }
        confirmClearArchives_ = false;
        audio_.playSfx("stamp_thud");
        db_.clearAllPastRuns();
        pastRunsCache_.clear();
        unlockedEndingsCache_.clear();
        archivesPage_ = 0;
        rebuildArchivesDeleteButtons();
        return;
    }

    confirmClearArchives_ = false;

    if (archivesPage_ > 0 && btnArchivesPrev_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        --archivesPage_;
        rebuildArchivesDeleteButtons();
        return;
    }
    if (archivesPage_ < maxArchivesPage() && btnArchivesNext_.contains(mousePos)) {
        audio_.playSfx("page_flip");
        ++archivesPage_;
        rebuildArchivesDeleteButtons();
        return;
    }

    for (const auto& [runId, btn] : archiveDeleteButtons_) {
        if (btn.contains(mousePos)) {
            audio_.playSfx("stamp_thud");
            db_.deletePastRun(runId);
            pastRunsCache_        = db_.getPastRuns();
            unlockedEndingsCache_ = db_.getUnlockedEndings();
            rebuildArchivesDeleteButtons();
            return;
        }
    }
}
