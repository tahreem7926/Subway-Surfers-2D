#include "Coin.h"
#include <cmath>
using namespace std;
using namespace sf;
Coin::Coin(int lane, float position) {
    this->lane = lane;
    this->position = position;
    this->active = true;
    this->isMagnetized = false;
    this->laneOffset = 0.0f;
    this->texture = nullptr;
    this->rotationAngle = 0.0f;
}
void Coin::updatePosition(float speed) {
    position += speed;  // Move down with track scrolling
    if (position > 900.0f) {
        active = false;
    }
}
void Coin::update(float deltaTime) {
    rotationAngle += 180.0f * deltaTime;
    if (rotationAngle >= 360.0f) {
        rotationAngle -= 360.0f;
    }
    sprite.setRotation(rotationAngle);
}
FloatRect Coin::getBounds() const {
    return sprite.getGlobalBounds();
}
void Coin::attractTowards(float targetX, float targetY, float speed) {
    // Current coin position
    Vector2f coinPos = sprite.getPosition();

    // Calculating direction towards target
    float dx = targetX - coinPos.x;
    float dy = targetY - coinPos.y;
    float distance = sqrt(dx * dx + dy * dy);
    if (distance < 1.0f) {
        return;  // Already at target
    }
    // Normalize direction and move towards target
    float moveX = (dx / distance) * speed;
    float moveY = (dy / distance) * speed;
    sprite.setPosition(coinPos.x + moveX, coinPos.y + moveY);
}
void Coin::setTexture(Texture& tex) {
    texture = &tex;
    sprite.setTexture(tex);
    Vector2u texSize = tex.getSize();
    sprite.setScale(0.4f, 0.4f);
    sprite.setOrigin(texSize.x / 2.0f, texSize.y / 2.0f);

}
void Coin::draw(RenderWindow& window) {
    // If magnetized, coin keeps its sprite position (set by attractTowards)
    if (isMagnetized) {
        window.draw(sprite);
        return;
    }
    // Position coins based on lane (centered in each 400px lane)
    float laneWidth = 400.0f;
    float xPos = (lane * laneWidth) + (laneWidth / 2.0f) + laneOffset;
    // Position based on scrolling track (position acts as Y offset)
    float yPos = 100.0f + position;
    // Deactivate if coin scrolls off bottom
    if (yPos > 850.0f) {
        active = false;
    }
    sprite.setPosition(xPos, yPos);

    window.draw(sprite);

}