#pragma once
#include <SFML/Graphics.hpp>

class Platform {
public:
    Platform(sf::Texture& texture, sf::Vector2f pos);
    sf::FloatRect getCollisionBounds() const;
    void draw(sf::RenderWindow& window);
    void setScale(float x, float y);

private:
    sf::Sprite sprite;
};
