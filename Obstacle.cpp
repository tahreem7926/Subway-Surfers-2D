#include "Obstacle.h"
#include <cmath>

using namespace std;
using namespace sf;

Obstacle::Obstacle(int lane, float position) {
    this->lane = lane;
    this->position = position;
    this->active = true;
    this->texture = nullptr;
}
void Obstacle::updatePosition(float speed) {
    position -= speed;
    if (position < -500.0f) {
        active = false;
    }
}
FloatRect Obstacle::getBounds() const {
    return sprite.getGlobalBounds();
}
void Obstacle::setTexture(Texture& tex) {
    texture = &tex;
    sprite.setTexture(tex);
    Vector2u texSize = tex.getSize();
    sprite.setScale(1.2f, 0.6f);
    sprite.setOrigin(texSize.x / 2.0f, texSize.y / 2.0f);
}
Train::Train(int lane, float position) : NonJumpableObstacle(lane, position) {
    obstacleType = "train";
}
string Train::getCollisionType(bool isJumping, bool isSliding) const {
    return "full";  // Train cannot be jumped over, always full collision
}
void Train::setTexture(Texture& tex) {
    texture = &tex;
    sprite.setTexture(tex);
    Vector2u texSize = tex.getSize();
    sprite.setScale(1.2f, 1.0f);  // Increased height for train
    sprite.setOrigin(texSize.x / 2.0f, texSize.y / 2.0f);
}
void Train::draw(RenderWindow& window) {
    float laneWidth = 400.0f;
    float xPos = (lane * laneWidth) + (laneWidth / 2.0f);
    float yPos = 500.0f - position;
    sprite.setPosition(xPos, yPos);
    window.draw(sprite);
}
Barrier::Barrier(int lane, float position) : JumpableObstacle(lane, position) {
    obstacleType = "barrier";
}
string Barrier::getCollisionType(bool isJumping, bool isSliding) const {
    if (isJumping || isSliding) {
        return "none";  // Can jump or slide over barrier
    }
    return "slight";  // Slight collision if not jumping or sliding
}
void Barrier::draw(RenderWindow& window) {
    float laneWidth = 400.0f;
    float xPos = (lane * laneWidth) + (laneWidth / 2.0f);
    float yPos = 500.0f - position;
    sprite.setPosition(xPos, yPos);
    window.draw(sprite);
}
Cone::Cone(int lane, float position) : JumpableObstacle(lane, position) {
    obstacleType = "cone";
}
string Cone::getCollisionType(bool isJumping, bool isSliding) const {
    if (isJumping) {
        return "none";  // Can only jump over, not slide
    }
    return "full";  // Full collision if not jumping (instant death)
}
void Cone::setTexture(Texture& tex) {
    texture = &tex;
    sprite.setTexture(tex);
    Vector2u texSize = tex.getSize();
    sprite.setScale(1.0f, 1.0f);  // Normal height for cone
    sprite.setOrigin(texSize.x / 2.0f, texSize.y / 2.0f);
}
void Cone::draw(RenderWindow& window) {
    float laneWidth = 400.0f;
    float xPos = (lane * laneWidth) + (laneWidth / 2.0f);
    float yPos = 500.0f - position;
    sprite.setPosition(xPos, yPos);
    window.draw(sprite);
}
Fence::Fence(int lane, float position) : JumpableObstacle(lane, position) {
    obstacleType = "fence";
}
string Fence::getCollisionType(bool isJumping, bool isSliding) const {
    if (isJumping || isSliding) {
        return "none";  // Can jump or slide over fence
    }
    return "slight";  // Slight collision if not jumping or sliding
}
void Fence::draw(RenderWindow& window) {
    float laneWidth = 400.0f;
    float xPos = (lane * laneWidth) + (laneWidth / 2.0f);
    float yPos = 500.0f - position;
    sprite.setPosition(xPos, yPos);
    window.draw(sprite);
}
