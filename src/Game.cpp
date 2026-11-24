// Window setup, the 60 FPS loop and the 16:9 letterbox view.
// Only a dark background is drawn for now; the screens come next.
#include "Game.hpp"

#include <algorithm>

using namespace std;

Game::Game() {
    createWindow();
}

void Game::createWindow() {
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 4;
    window_.create(
        sf::VideoMode({Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT}),
        Constants::WINDOW_TITLE,
        sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize,
        sf::State::Windowed,
        settings
    );
    window_.setFramerateLimit(Constants::FRAME_RATE);
    const sf::Vector2u actualSize = window_.getSize();
    applyLetterboxView(actualSize.x, actualSize.y);
}

void Game::applyLetterboxView(unsigned int windowWidth, unsigned int windowHeight) {
    sf::View view(sf::FloatRect(
        {0.0f, 0.0f},
        {static_cast<float>(Constants::WINDOW_WIDTH), static_cast<float>(Constants::WINDOW_HEIGHT)}
    ));

    if (windowWidth > 0 && windowHeight > 0) {
        const float windowRatio = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);
        const float targetRatio = static_cast<float>(Constants::WINDOW_WIDTH) / static_cast<float>(Constants::WINDOW_HEIGHT);

        float sizeX = 1.0f;
        float sizeY = 1.0f;
        float posX  = 0.0f;
        float posY  = 0.0f;

        if (windowRatio > targetRatio) {
            // Window is wider than 16:9: shrink viewport width and center horizontally.
            sizeX = targetRatio / windowRatio;
            posX  = (1.0f - sizeX) * 0.5f;
        } else if (windowRatio < targetRatio) {
            // Window is taller than 16:9: shrink viewport height and center vertically.
            sizeY = windowRatio / targetRatio;
            posY  = (1.0f - sizeY) * 0.5f;
        }
        view.setViewport(sf::FloatRect({posX, posY}, {sizeX, sizeY}));
    }

    window_.setView(view);
}

void Game::handleEvents() {
    while (const optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
        } else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            applyLetterboxView(resized->size.x, resized->size.y);
        }
    }
}

void Game::update(float) {
    // Nothing to update until the screens exist.
}

void Game::render() {
    window_.clear(sf::Color(18, 14, 10));
    window_.display();
}

void Game::run() {
    sf::Clock frameClock;
    while (window_.isOpen()) {
        handleEvents();
        update(frameClock.restart().asSeconds());
        render();
    }
}
