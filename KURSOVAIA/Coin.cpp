#include "Coin.h"
void Coin::update(float deltaTime) {
    if (collected) return;
    elapsed += deltaTime;
    if (elapsed >= frameTime) {
        elapsed = 0.f;
        currentFrame = (currentFrame + 1) % frameCount;
        sprite.setTextureRect(sf::IntRect(currentFrame * frameSize.x, 0, frameSize.x, frameSize.y));
    }
}
void Coin::draw(sf::RenderWindow& window) {
    if (!collected) window.draw(sprite);
}
sf::FloatRect Coin::getBounds() const { return sprite.getGlobalBounds(); }
bool Coin::isCollected() const { return collected; }

void Coin::collect() { collected = true; }