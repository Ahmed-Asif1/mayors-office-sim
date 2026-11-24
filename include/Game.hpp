#ifndef GAME_HPP
#define GAME_HPP

#include "Constants.hpp"

#include <SFML/Graphics.hpp>

// Owns the window and the 60 FPS loop. Screens hook in one at a time.
class Game {
public:
    Game();
    void run();

private:
    void createWindow();
    void handleEvents();
    void update(float dt);
    void render();
    void applyLetterboxView(unsigned int windowWidth, unsigned int windowHeight);

    sf::RenderWindow window_;
    bool isFullscreen_ = false;
};

#endif // GAME_HPP
