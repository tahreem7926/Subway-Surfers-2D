#include "Player.h"
#include <cmath>

using namespace std;
using namespace sf;

const float Player::BASE_Y_POSITION = 400.0f;
const float Player::JUMP_HEIGHT = 150.0f;
const float Player::JUMP_SPEED = 600.0f;
const float Player::SLIDE_DURATION = 0.5f;

Player::Player() {
    currentLane = 1;
    verticalPosition = BASE_Y_POSITION;
    targetVerticalPosition = BASE_Y_POSITION;
    isJumping = false;
    isSliding = false;
    hasShield = false;
    hasMagnet = false;
    hasJetpack = false;
    hasDoubleCoin = false;
    hasScoreBoost = false;
    slightCollisionCount = 0;

    jumpVelocity = 0.0f;
    gravity = 1500.0f;
    slideTimer = 0.0f;
    jumpTimer = 0.0f;

    texture = nullptr;
}

Player::~Player() {
}

void Player::moveLeft() {
    if (currentLane > 0) {
        currentLane--;
    }
}

void Player::moveRight() {
    if (currentLane < 2) {
        currentLane++;
    }
}

void Player::jump() {
    if (!isJumping && !isSliding) {
        isJumping = true;
        jumpVelocity = -JUMP_SPEED;
    }
}

void Player::slide() {
    if (!isSliding && !isJumping) {
        isSliding = true;
        slideTimer = SLIDE_DURATION;
    }
}

void Player::update(float deltaTime) {
    if (isJumping) {
        jumpVelocity += gravity * deltaTime;
        verticalPosition += jumpVelocity * deltaTime;

        if (verticalPosition >= BASE_Y_POSITION) {
            verticalPosition = BASE_Y_POSITION;
            isJumping = false;
            jumpVelocity = 0.0f;
        }
    }

    if (isSliding) {
        slideTimer -= deltaTime;
        if (slideTimer <= 0.0f) {
            isSliding = false;
            slideTimer = 0.0f;
        }
    }
}

FloatRect Player::getBounds() const {
    return sprite.getGlobalBounds();
}

void Player::setTexture(Texture& tex) {
    texture = &tex;
    sprite.setTexture(tex);
    sprite.setScale(0.8f, 0.8f);
    Vector2u texSize = tex.getSize();
    sprite.setOrigin(texSize.x / 2.0f, texSize.y / 2.0f);
}

void Player::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

void Player::draw(RenderWindow& window) {
    sprite.setScale(1.2f, 1.2f);  // Make player bigger
    window.draw(sprite);
}

void Player::reset() {
    currentLane = 1;
    verticalPosition = BASE_Y_POSITION;
    targetVerticalPosition = BASE_Y_POSITION;
    isJumping = false;
    isSliding = false;
    hasShield = false;
    hasMagnet = false;
    hasJetpack = false;
    hasDoubleCoin = false;
    hasScoreBoost = false;
    slightCollisionCount = 0;
    jumpVelocity = 0.0f;
    slideTimer = 0.0f;
}
