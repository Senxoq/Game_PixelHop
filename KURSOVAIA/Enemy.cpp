#include "Enemy.h"

Enemy::Enemy(sf::Texture& texture, sf::Vector2f startPos, float moveRange, float patrolSpeed, const std::string& modeStr)
    : startX(startPos.x), range(moveRange), speed(patrolSpeed), mode(modeStr)
{
    sprite.setTexture(texture);
    sprite.setTextureRect(sf::IntRect(0, 0, frameSize.x, frameSize.y));
    sprite.setScale(2.f, 2.f);
    sprite.setOrigin(frameSize.x / 2.f, frameSize.y);
    sprite.setPosition(startPos);
}

sf::FloatRect Enemy::getCollisionBounds() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    bounds.left += 6.f;
    bounds.width -= 30.f;
    bounds.top += 6.f;
    bounds.height -= 10.f;
    return bounds;
}
void Enemy::update(float deltaTime) {
    if (mode == "moving") {
        if (movingRight) {
            sprite.move(speed * deltaTime, 0.f);
            if (sprite.getPosition().x > startX + range) movingRight = false;
            sprite.setScale(2.f, 2.f);
        }
        else {
            sprite.move(-speed * deltaTime, 0.f);
            if (sprite.getPosition().x < startX) movingRight = true;
            sprite.setScale(-2.f, 2.f);
        }
    }
    else if (mode == "standing") {
    }
    animationTimer += deltaTime;
    if (animationTimer >= 0.15f) {
        currentFrame = (currentFrame + 1) % 4;
        sprite.setTextureRect(sf::IntRect(currentFrame * frameSize.x, 0, frameSize.x, frameSize.y));
        animationTimer = 0.f;
    }
}

void Enemy::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}
void Enemy::setDirection(bool faceRight) {
    if (faceRight) {
        sprite.setScale(2.f, 2.f);   
        movingRight = true;          
    }
    else {
        sprite.setScale(-2.f, 2.f);  
        movingRight = false;         
    }
}

