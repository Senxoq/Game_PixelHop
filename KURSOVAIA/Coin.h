#pragma once
#include <SFML/Graphics.hpp>

class Coin {
public:
    Coin(sf::Texture& texture, sf::Vector2f pos, int frameCount = 4, float frameTime = 0.15f)
        : collected(false), currentFrame(0), frameCount(frameCount), frameTime(frameTime), elapsed(0.f) {
        sprite.setTexture(texture);
        sprite.setPosition(pos);
        sprite.setScale(2.f, 2.f);
        frameSize = sf::Vector2i(texture.getSize().x / frameCount, texture.getSize().y);
        sprite.setTextureRect(sf::IntRect(0, 0, frameSize.x, frameSize.y));
    }
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    bool isCollected() const;
    void collect();

private:
    sf::Sprite sprite;
    bool collected;
    int currentFrame;
    int frameCount;
    float frameTime;
    float elapsed;
    sf::Vector2i frameSize;
};
