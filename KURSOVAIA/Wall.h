#pragma once
#include <SFML/Graphics.hpp>

class Wall {
public:
    Wall(sf::Texture& texture, sf::Vector2f pos);

    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;

private:
    sf::Sprite sprite;
};
