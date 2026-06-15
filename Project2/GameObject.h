#pragma once
#include <SFML/Graphics.hpp>

// ABSTRACTION + ENCAPSULATION: Abstract base class for all game objects
// Pure virtual functions force derived classes to implement their own behavior
class GameObject {
protected:
    sf::RectangleShape shape;   // Encapsulated shape (not directly accessible outside)
    float speed;
    bool active;                // Is this object still in the game?

public:
    // Constructor
    GameObject(float width, float height, float spd)
        : speed(spd), active(true)
    {
        shape.setSize(sf::Vector2f(width, height));
    }

    // Virtual destructor (important for base classes)
    virtual ~GameObject() {}

    // PURE VIRTUAL FUNCTIONS (Abstraction) - must be overridden
    virtual void update() = 0;
    virtual void draw(sf::RenderWindow& window) = 0;

    // Virtual function with default behavior (Polymorphism)
    virtual sf::FloatRect getBounds() const {
        return shape.getGlobalBounds();
    }

    // Getters (Encapsulation)
    bool isActive() const { return active; }
    void setActive(bool val) { active = val; }

    sf::Vector2f getPosition() const {
        return shape.getPosition();
    }

    void setPosition(float x, float y) {
        shape.setPosition(sf::Vector2f(x, y));
    }

    // OPERATOR OVERLOADING: Check if two GameObjects overlap (collision)
    bool operator&&(const GameObject& other) const {
        return this->getBounds().findIntersection(other.getBounds()).has_value();
    }
};


