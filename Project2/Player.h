#pragma once
#include "GameObject.h"
#include "Bullet.h"
#include <vector>
#include <optional>    // for std::optional
#include <SFML/Audio.hpp>

// INHERITANCE: Player inherits from GameObject
class Player : public GameObject {
private:
    static const float PLAYER_SPEED;   // CONSTANT VARIABLE
    float windowWidth;
    float shootCooldown;
    float cooldownTimer;

    sf::Texture                  texture;
    std::optional<sf::Sprite>    sprite;   // optional: only created after texture loads
    bool                         hasTexture;

    // Shoot sound reference (owned by Game, passed in)
    sf::Sound* shootSoundPtr;

public:
    // STL vector to hold bullets (STL VECTOR CONTAINER)
    std::vector<Bullet> bullets;

    // CONSTRUCTOR
    Player(float winWidth, float winHeight);

    // DESTRUCTOR
    ~Player();

    void setShootSound(sf::Sound* sound) { shootSoundPtr = sound; }

    void update() override;
    void draw(sf::RenderWindow& window) override;

    // Override getBounds to use sprite bounds when texture is loaded
    sf::FloatRect getBounds() const override;

    void handleInput();
    void shoot();
    void updateBullets();
};

