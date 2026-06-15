#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

const float Game::ENEMY_SPAWN_TIME = 1.5f;

// -------------------------------------------------------
// Constructor
// -------------------------------------------------------
Game::Game()
    : window(sf::VideoMode(sf::Vector2u(WINDOW_WIDTH, WINDOW_HEIGHT)), "Space Shooter"),
    player(WINDOW_WIDTH, WINDOW_HEIGHT),
    shootSound(shootBuffer),
    hitSound(hitBuffer),
    gameOverSound(gameOverBuffer),
    spawnTimer(0.0f),
    gameOver(false),
    fontLoaded(false),
    gameOverSoundPlayed(false)
{
    srand(static_cast<unsigned>(time(nullptr)));
    window.setFramerateLimit(60);
    loadAssets();
}

Game::~Game() {}

// -------------------------------------------------------
// loadAssets — loads font, background, and sounds
// -------------------------------------------------------
void Game::loadAssets() {

    // --- FONT ---
    if (font.openFromFile("assets/font.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        fontLoaded = true;
    }

    if (fontLoaded) {
        scoreText = std::make_unique<sf::Text>(font, "", 20);
        highScoreText = std::make_unique<sf::Text>(font, "", 20);
        gameOverText = std::make_unique<sf::Text>(font, "GAME OVER!\nPress R to Restart", 36);

        scoreText->setFillColor(sf::Color::White);
        scoreText->setPosition(sf::Vector2f(10.f, 10.f));

        highScoreText->setFillColor(sf::Color::Yellow);
        highScoreText->setPosition(sf::Vector2f(10.f, 35.f));

        gameOverText->setFillColor(sf::Color::Red);
        gameOverText->setPosition(sf::Vector2f(100.f, 280.f));
    }

    // --- BACKGROUND ---
    if (backgroundTexture.loadFromFile("assets/background.png")) {
        // Construct sprite inside optional AFTER texture is loaded
        backgroundSprite.emplace(backgroundTexture);
        sf::Vector2u texSize = backgroundTexture.getSize();
        float scaleX = static_cast<float>(WINDOW_WIDTH) / texSize.x;
        float scaleY = static_cast<float>(WINDOW_HEIGHT) / texSize.y;
        backgroundSprite->setScale(sf::Vector2f(scaleX, scaleY));
    }

    // --- SOUNDS ---
    // Each sound buffer loads a .wav file
    // If a file is missing, the game still runs — just without that sound
    if (shootBuffer.loadFromFile("assets/shoot.wav"))
        shootSound.setBuffer(shootBuffer);

    if (hitBuffer.loadFromFile("assets/hit.wav"))
        hitSound.setBuffer(hitBuffer);

    if (gameOverBuffer.loadFromFile("assets/gameover.wav"))
        gameOverSound.setBuffer(gameOverBuffer);

    // Load enemy texture once (shared across all Enemy instances)
    Enemy::loadTexture();

    // Give Player a pointer to shootSound so it can play it when firing
    player.setShootSound(&shootSound);
}

// -------------------------------------------------------
// spawnEnemy
// -------------------------------------------------------
void Game::spawnEnemy() {
    float x = static_cast<float>(rand() % (WINDOW_WIDTH - 40));
    enemies.emplace_back(x, -30.0f);
}

// -------------------------------------------------------
// checkCollisions
// -------------------------------------------------------
void Game::checkCollisions() {
    // Bullet vs Enemy
    for (auto& bullet : player.bullets) {
        if (!bullet.isActive()) continue;
        for (auto& enemy : enemies) {
            if (!enemy.isActive()) continue;

            // OPERATOR OVERLOADING: && checks collision
            if (bullet && enemy) {
                if (bullet && enemy) {
                    bullet.setActive(false);

                    enemy.takeDamage();

                    if (enemy.isDead()) {
                        enemy.setActive(false);
                        scoreManager.addPoints(enemy.getPointValue());
                    }

                    hitSound.play();
                }
                enemy.takeDamage();
                scoreManager.addPoints(enemy.getPointValue());

                // Play hit sound
                hitSound.play();
            }
        }
    }

    // Enemy vs Player
    for (auto& enemy : enemies) {
        if (!enemy.isActive()) continue;

        if (player && enemy) {
            gameOver = true;
            scoreManager.saveHighScore();

            // Play game over sound (only once)
            if (!gameOverSoundPlayed) {
                gameOverSound.play();
                gameOverSoundPlayed = true;
            }
        }

        if (enemy.getPosition().y > WINDOW_HEIGHT)
            enemy.setActive(false);
    }
}

// -------------------------------------------------------
// updateHUD
// -------------------------------------------------------
void Game::updateHUD() {
    if (fontLoaded) {
        scoreText->setString("Score: " + std::to_string(scoreManager.getScore()));
        highScoreText->setString("Best:  " + std::to_string(scoreManager.getHighScore()));
    }
}

// -------------------------------------------------------
// resetGame
// -------------------------------------------------------
void Game::resetGame() {
    scoreManager.reset();
    enemies.clear();
    player.bullets.clear();
    player.setPosition(WINDOW_WIDTH / 2.0f - 25.0f, WINDOW_HEIGHT - 60.0f);
    spawnTimer = 0.0f;
    gameOver = false;
    gameOverSoundPlayed = false;
}

// -------------------------------------------------------
// render
// -------------------------------------------------------
void Game::render() {
    window.clear(sf::Color(10, 10, 30));

    // Draw background first (behind everything)
    if (backgroundSprite)
        window.draw(*backgroundSprite);

    player.draw(window);

    for (auto& e : enemies)
        e.draw(window);

    if (fontLoaded) {
        window.draw(*scoreText);
        window.draw(*highScoreText);
        if (gameOver)
            window.draw(*gameOverText);
    }

    window.display();
}

// -------------------------------------------------------
// run — main game loop
// -------------------------------------------------------
void Game::run() {
    while (window.isOpen()) {

        // EVENT HANDLING
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
                if (keyEvent->code == sf::Keyboard::Key::Escape)
                    window.close();
                if (keyEvent->code == sf::Keyboard::Key::R && gameOver)
                    resetGame();
            }
        }

        // UPDATE
        if (!gameOver) {
            player.update();

            spawnTimer += 0.016f;
            if (spawnTimer >= ENEMY_SPAWN_TIME) {
                spawnEnemy();
                spawnTimer = 0.0f;
            }

            for (auto& e : enemies)
                e.update();

            enemies.erase(
                std::remove_if(enemies.begin(), enemies.end(),
                    [](const Enemy& e) { return !e.isActive(); }),
                enemies.end()
            );

            checkCollisions();
            updateHUD();
        }

        // RENDER
        render();
    }
}
