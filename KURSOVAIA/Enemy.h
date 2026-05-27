#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Enemy {
public:
    Enemy(sf::Texture& texture, sf::Vector2f startPos, float moveRange, float patrolSpeed, const std::string& mode);

    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    void setDirection(bool faceRight);
    sf::FloatRect getCollisionBounds() const;
private:
    sf::Sprite sprite;
    float startX;
    float range;
    bool movingRight = true;
    float speed;

    std::string mode; 

   
    sf::Vector2i frameSize = { 64, 64 };
    int currentFrame = 0;
    float animationTimer = 0.f;
};
