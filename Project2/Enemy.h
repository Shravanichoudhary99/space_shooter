#pragma once
#include "GameObject.h"

// INHERITANCE: Enemy inherits from GameObject
class Enemy : public GameObject {
private:
    static const float ENEMY_SPEED;   // CONSTANT VARIABLE
    int pointValue;
    int health;

    // Shared texture — static so ALL enemies share one loaded texture (efficient)
    static sf::Texture sharedTexture;
    static bool        textureLoaded;

    sf::Sprite sprite;

public:
    // CONSTRUCTOR
    Enemy(float x, float y);

    // DESTRUCTOR
    ~Enemy();

    // Static method to load texture once for all enemies
    static void loadTexture();

    void update() override;
    void draw(sf::RenderWindow& window) override;

    sf::FloatRect getBounds() const override;

    int getPointValue() const { return pointValue; }

    // FUNCTION OVERLOADING
    void move();
    void move(float extraSpeed);
    void takeDamage();
    bool isDead() const;
};


