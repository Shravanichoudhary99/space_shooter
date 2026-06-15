#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>      // For sound support
#include <vector>
#include <memory>
#include <optional>    // for std::optional
#include "Player.h"
#include "Enemy.h"
#include "ScoreManager.h"

// ENCAPSULATION: All game state is private inside Game class
class Game {
private:
    sf::RenderWindow window;
    Player player;
    std::vector<Enemy> enemies;   // STL VECTOR CONTAINER
    ScoreManager scoreManager;    // FRIEND CLASS usage
    sf::Font font;

    // --- Background ---
    sf::Texture                   backgroundTexture;
    std::optional<sf::Sprite>     backgroundSprite;   // only created after texture loads

    // --- Sounds ---
    sf::SoundBuffer shootBuffer;
    sf::SoundBuffer hitBuffer;
    sf::SoundBuffer gameOverBuffer;
    sf::Sound shootSound;
    sf::Sound hitSound;
    sf::Sound gameOverSound;

    // sf::Text in SFML 3.0 requires a font passed to its constructor,
    // so we use unique_ptr and create them only after the font loads
    std::unique_ptr<sf::Text> scoreText;
    std::unique_ptr<sf::Text> highScoreText;
    std::unique_ptr<sf::Text> gameOverText;

    // CONSTANT VARIABLES
    static const int WINDOW_WIDTH = 600;
    static const int WINDOW_HEIGHT = 700;
    static const float ENEMY_SPAWN_TIME;

    float spawnTimer;
    bool gameOver;
    bool fontLoaded;
    bool gameOverSoundPlayed;   // So game over sound plays only once

    // Private helper methods
    void loadAssets();
    void spawnEnemy();
    void checkCollisions();
    void updateHUD();
    void render();
    void resetGame();

public:
    Game();
    ~Game();
    void run();   // Main game loop entry point
};


