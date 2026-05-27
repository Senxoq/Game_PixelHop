#include "Player.h"

void Player::stopFalling() {
    velocityY = 0.f;
}

sf::FloatRect Player::getCollisionBounds() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    bounds.left += 40.f;
    bounds.width -= 70.f;
    bounds.top += 7.f;
    bounds.height -= 20.f;
    return bounds;
}



Player::Player(sf::Texture& texture) {
    frameSize = { 64, 64 };
    sprite.setTexture(texture);
    sprite.setTextureRect(sf::IntRect(0, 0, frameSize.x, frameSize.y));
    sprite.setScale(2.f, 2.f);

    sprite.setOrigin(frameSize.x / 2.f, frameSize.y);

    groundLevel = 770;
    sprite.setPosition(0, groundLevel);
}

sf::Vector2f Player::getPosition() const {
    return sprite.getPosition();
}

void Player::handleInput(float deltaTime) {
    float currentSpeed = moveSpeed;
    moving = false;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift)) {
        currentSpeed *= sprintMultiplier;
    }

    velocityX = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        velocityX = -currentSpeed;
        moving = true;
        facingRight = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        velocityX = currentSpeed;
        moving = true;
        facingRight = true;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && onGround) {
        velocityY = -jumpStrength;
        onGround = false;
    }
}

void Player::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

void Player::update(float deltaTime) {
   
    sprite.move(velocityX * deltaTime, 0.f);
    if (!onGround) {
        velocityY += gravity * deltaTime;
        sprite.move(0, velocityY * deltaTime);

        if (sprite.getPosition().y >= groundLevel) {
            sprite.setPosition(sprite.getPosition().x, groundLevel);
            velocityY = 0;
            onGround = true;
        }
    }
    if (moving) {
        animationTimer += deltaTime;
        if (animationTimer >= 0.1f) {
            currentFrame++;
            if (currentFrame > 3) currentFrame = 1;
            sprite.setTextureRect(sf::IntRect(currentFrame * frameSize.x, 0, frameSize.x, frameSize.y));
            animationTimer = 0;
        }
    }
    else {
        currentFrame = 0;
        sprite.setTextureRect(sf::IntRect(0, 0, frameSize.x, frameSize.y));
    }
    if (!facingRight) {
        sprite.setScale(-2.f, 2.f);
    }
    else {
        sprite.setScale(2.f, 2.f);
    }
}

void Player::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

void Player::takeDamage() {
    lives--;
    if (lives < 0) lives = 0;
}

void Player::reset() {
    lives = 3;
    sprite.setPosition(100, groundLevel);
    velocityX = 0.f;
    velocityY = 0.f;
    onGround = true;
}

