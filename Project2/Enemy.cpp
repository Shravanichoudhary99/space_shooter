#include "Enemy.h"

const float Enemy::ENEMY_SPEED = 1.5f;

// Static members — shared across all Enemy instances
sf::Texture Enemy::sharedTexture;
bool        Enemy::textureLoaded = false;

// Called once from Game before any enemies are spawned
void Enemy::loadTexture() {
    if (!textureLoaded) {
        if (sharedTexture.loadFromFile("assets/enemy.png"))
            textureLoaded = true;
    }
}

Enemy::Enemy(float x, float y)
    : GameObject(40.0f, 30.0f, ENEMY_SPEED),
    pointValue(10),
    sprite(sharedTexture)
{
    int type = rand() % 3;

    if (type == 0) {
        shape.setFillColor(sf::Color::Red);
        sprite.setColor(sf::Color::Red);
        health = 1;
    }
    else if (type == 1) {
        shape.setFillColor(sf::Color::Blue);
        sprite.setColor(sf::Color::Blue);
        health = 2;
    }
    else {
        shape.setFillColor(sf::Color::Yellow);
        sprite.setColor(sf::Color::Yellow);
        health = 1;
    }
    shape.setPosition(sf::Vector2f(x, y));

    if (textureLoaded) {
        sf::Vector2u texSize = sharedTexture.getSize();
        sprite.setScale(sf::Vector2f(40.f / texSize.x, 30.f / texSize.y));
        sprite.setPosition(sf::Vector2f(x, y));
    }
}

Enemy::~Enemy() {}

void Enemy::move() {
    shape.move(sf::Vector2f(0.f, speed));
    sprite.move(sf::Vector2f(0.f, speed));
}

void Enemy::move(float extraSpeed) {
    shape.move(sf::Vector2f(0.f, speed + extraSpeed));
    sprite.move(sf::Vector2f(0.f, speed + extraSpeed));
}

void Enemy::update() {
    move();
}

void Enemy::draw(sf::RenderWindow& window) {
    if (!active) return;
    if (textureLoaded)
        window.draw(sprite);
    else
        window.draw(shape);
}

sf::FloatRect Enemy::getBounds() const {
    if (textureLoaded)
        return sprite.getGlobalBounds();
    return shape.getGlobalBounds();
}
void Enemy::takeDamage() {
    health--;
}

bool Enemy::isDead() const {
    return health <= 0;
}


