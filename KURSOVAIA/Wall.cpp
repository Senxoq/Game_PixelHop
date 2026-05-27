#include "Wall.h"

Wall::Wall(sf::Texture& texture, sf::Vector2f pos) {
    sprite.setTexture(texture);
    sprite.setPosition(pos);
}

void Wall::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect Wall::getBounds() const {
    return sprite.getGlobalBounds();
}
