#include "Bullet.h"

// CONSTANT VARIABLE definition
const float Bullet::BULLET_SPEED = 6.0f;

Bullet::Bullet(float x, float y)
    : GameObject(5.0f, 15.0f, BULLET_SPEED)
{
    shape.setFillColor(sf::Color::Yellow);
    shape.setPosition(sf::Vector2f(x, y));
}

Bullet::~Bullet() {
    // Destructor (cleanup if needed)
}

void Bullet::update() {
    shape.move(sf::Vector2f(0.f, -speed));  // Move upward

    // Deactivate if off screen
    if (shape.getPosition().y < 0)
        active = false;
}

void Bullet::draw(sf::RenderWindow& window) {
    if (active)
        window.draw(shape);
}
