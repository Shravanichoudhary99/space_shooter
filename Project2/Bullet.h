#pragma once
#include "GameObject.h"

// INHERITANCE: Bullet inherits from GameObject
class Bullet : public GameObject {
private:
    static const float BULLET_SPEED;   // CONSTANT VARIABLE

public:
    Bullet(float x, float y);
    ~Bullet();

    // OVERRIDE pure virtual functions (Polymorphism)
    void update() override;
    void draw(sf::RenderWindow& window) override;
};


