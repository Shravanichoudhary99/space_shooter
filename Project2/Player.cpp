#include "Player.h"

const float Player::PLAYER_SPEED = 4.0f;

Player::Player(float winWidth, float winHeight)
    : GameObject(50.0f, 30.0f, PLAYER_SPEED),
    windowWidth(winWidth),
    shootCooldown(0.3f),
    cooldownTimer(0.0f),
    hasTexture(false),
    shootSoundPtr(nullptr)
{
    // Try to load player texture
    if (texture.loadFromFile("assets/player.png")) {
        hasTexture = true;
        // Construct sprite inside optional AFTER texture is loaded
        sprite.emplace(texture);
        sf::Vector2u texSize = texture.getSize();
        sprite->setScale(sf::Vector2f(50.f / texSize.x, 30.f / texSize.y));
    }

    // Fallback colored rectangle if no texture
    shape.setFillColor(sf::Color::Cyan);
    shape.setPosition(sf::Vector2f(winWidth / 2.0f - 25.0f, winHeight - 60.0f));
    if (sprite)
        sprite->setPosition(shape.getPosition());
}

Player::~Player() {
    bullets.clear();
}

void Player::handleInput() {
    sf::Vector2f pos = shape.getPosition();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        if (pos.x > 0) {
            shape.move(sf::Vector2f(-speed, 0.f));
            if (sprite) sprite->move(sf::Vector2f(-speed, 0.f));
        }
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        if (pos.x + 50 < windowWidth) {
            shape.move(sf::Vector2f(speed, 0.f));
            if (sprite) sprite->move(sf::Vector2f(speed, 0.f));
        }
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
        shoot();
    }
}

void Player::shoot() {
    if (cooldownTimer <= 0.0f) {
        float bx = shape.getPosition().x + 22.5f;
        float by = shape.getPosition().y;
        bullets.emplace_back(bx, by);
        cooldownTimer = shootCooldown;

        // Play shoot sound if available
        if (shootSoundPtr)
            shootSoundPtr->play();
    }
}

void Player::update() {
    handleInput();
    if (cooldownTimer > 0.0f)
        cooldownTimer -= 0.016f;
    updateBullets();
}

void Player::updateBullets() {
    for (auto& b : bullets)
        b.update();

    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(),
            [](const Bullet& b) { return !b.isActive(); }),
        bullets.end()
    );
}

void Player::draw(sf::RenderWindow& window) {
    if (hasTexture && sprite)
        window.draw(*sprite);
    else
        window.draw(shape);

    for (auto& b : bullets)
        b.draw(window);
}

sf::FloatRect Player::getBounds() const {
    if (hasTexture && sprite)
        return sprite->getGlobalBounds();
    return shape.getGlobalBounds();
}

