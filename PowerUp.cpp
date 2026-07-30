#include "PowerUp.h"
#include "Player.h"

using namespace std;
using namespace sf;

PowerUp::PowerUp(int lane, float position, float duration) {
    this->lane = lane;
    this->position = position;
    this->duration = duration;
    this->active = true;
    this->texture = nullptr;
}

void PowerUp::updatePosition(float speed) {
    position -= speed;
    if (position < -500.0f) {
        active = false;
    }
}

FloatRect PowerUp::getBounds() const {
    return sprite.getGlobalBounds();
}

void PowerUp::setTexture(Texture& tex) {
    texture = &tex;
    sprite.setTexture(tex);
    sprite.setScale(0.5f, 0.5f);
    sprite.setOrigin(tex.getSize().x / 2.0f, tex.getSize().y / 2.0f);
}

void PowerUp::draw(RenderWindow& window) {
    float laneWidth = 400.0f;
    float xPos = (lane * laneWidth) + (laneWidth / 2.0f);
    float yPos = 500.0f - position;
    sprite.setPosition(xPos, yPos);
    window.draw(sprite);
}

MagnetPower::MagnetPower(int lane, float position)
    : PowerUp(lane, position, 20.0f) {
    powerUpType = "magnet";
}

void MagnetPower::applyEffect(Player& player) {
    player.activateMagnet();
}

void MagnetPower::removeEffect(Player& player) {
    player.deactivateMagnet();
}

JetpackPower::JetpackPower(int lane, float position)
    : PowerUp(lane, position, 8.0f) {
    powerUpType = "jetpack";
}

void JetpackPower::applyEffect(Player& player) {
    player.activateJetpack();
}

void JetpackPower::removeEffect(Player& player) {
    player.deactivateJetpack();
}

ShieldPower::ShieldPower(int lane, float position)
    : PowerUp(lane, position, 15.0f) {
    powerUpType = "shield";
}

void ShieldPower::applyEffect(Player& player) {
    player.activateShield();
    player.resetSlightCollisions();
}

void ShieldPower::removeEffect(Player& player) {
    player.deactivateShield();
}

DoubleCoinPower::DoubleCoinPower(int lane, float position)
    : PowerUp(lane, position, 12.0f) {
    powerUpType = "doublecoin";
}

void DoubleCoinPower::applyEffect(Player& player) {
    player.activateDoubleCoin();
}

void DoubleCoinPower::removeEffect(Player& player) {
    player.deactivateDoubleCoin();
}

void DoubleCoinPower::setTexture(Texture& tex) {
    texture = &tex;
    sprite.setTexture(tex);
    sprite.setScale(0.4f, 0.4f);
    sprite.setOrigin(tex.getSize().x / 2.0f, tex.getSize().y / 2.0f);
    secondCoinSprite.setTexture(tex);
    secondCoinSprite.setScale(0.4f, 0.4f);
    secondCoinSprite.setOrigin(tex.getSize().x / 2.0f, tex.getSize().y / 2.0f);
}

void DoubleCoinPower::draw(RenderWindow& window) {
    float laneWidth = 400.0f;
    float xPos = (lane * laneWidth) + (laneWidth / 2.0f);
    float yPos = 500.0f - position;
    float coinGap = 25.0f;
    sprite.setPosition(xPos - coinGap, yPos);
    secondCoinSprite.setPosition(xPos + coinGap, yPos);
    window.draw(sprite);
    window.draw(secondCoinSprite);
}

ScoreBoosterPower::ScoreBoosterPower(int lane, float position)
    : PowerUp(lane, position, 10.0f) {
    powerUpType = "scoreboost";
}

void ScoreBoosterPower::applyEffect(Player& player) {
    player.activateScoreBoost();
}

void ScoreBoosterPower::removeEffect(Player& player) {
    player.deactivateScoreBoost();
}
