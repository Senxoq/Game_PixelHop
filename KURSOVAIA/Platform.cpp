#include "Platform.h"

Platform::Platform(sf::Texture& texture, sf::Vector2f pos) {
    sprite.setTexture(texture);
    sprite.setPosition(pos);
}

void Platform::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect Platform::getCollisionBounds() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    bounds.left += 8.f;
    bounds.width -= 16.f;
    bounds.top += 6.f;
    bounds.height -= 12.f;
    return bounds;
}

void Platform::setScale(float x, float y) {
    sprite.setScale(x, y);
}
