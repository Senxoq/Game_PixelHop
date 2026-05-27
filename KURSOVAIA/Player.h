#pragma once
#include <SFML/Graphics.hpp>

class Player {
public:
    Player(sf::Texture& texture);

    void handleInput(float deltaTime);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);

    sf::Vector2f getPosition() const;
    



    void setPosition(float x, float y);

    void takeDamage();
    bool isDead() const { return lives <= 0; }
    void reset();

    void stopFalling();
    sf::FloatRect getCollisionBounds() const;
    float getVelocityX() const { return velocityX; }
    float getVelocityY() const { return velocityY; }
    void setVelocityX(float vx) { velocityX = vx; }
    void setVelocityY(float vy) { velocityY = vy; }

    void setOnGround(bool value) { onGround = value; }
    bool isOnGround() const { return onGround; }

    float getGroundLevel() const { return groundLevel; }
    int getLives() const { return lives; }

private:
    sf::Sprite sprite;
    sf::Vector2i frameSize;
    int currentFrame = 0;
    float animationTimer = 0;

    bool moving = false;
    bool facingRight = true;
    bool onGround = true;

    float velocityX = 0.f;
    float velocityY = 0.f;
    float groundLevel;

    float moveSpeed = 300.f;
    float sprintMultiplier = 1.5f;
    float jumpStrength = 700.f;
    float gravity = 1000.f;

    int lives = 3;
};
