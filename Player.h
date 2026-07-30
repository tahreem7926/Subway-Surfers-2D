#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

class Player {
private:
    int currentLane;
    float verticalPosition;
    float targetVerticalPosition;
    bool isJumping;
    bool isSliding;
    bool hasShield;
    bool hasMagnet;
    bool hasJetpack;
    bool hasDoubleCoin;
    bool hasScoreBoost;
    int slightCollisionCount;

    Sprite sprite;
    Texture* texture;

    float jumpVelocity;
    float gravity;
    float slideTimer;
    float jumpTimer;

    static const float BASE_Y_POSITION;
    static const float JUMP_HEIGHT;
    static const float JUMP_SPEED;
    static const float SLIDE_DURATION;

public:
    Player();
    ~Player();

    void moveLeft();
    void moveRight();
    void jump();
    void slide();

    void update(float deltaTime);

    int getCurrentLane() const { return currentLane; }
    bool getIsJumping() const { return isJumping; }
    bool getIsSliding() const { return isSliding; }
    bool hasShieldActive() const { return hasShield; }
    bool hasMagnetActive() const { return hasMagnet; }
    bool hasJetpackActive() const { return hasJetpack; }
    bool hasDoubleCoinActive() const { return hasDoubleCoin; }
    int getSlightCollisionCount() const { return slightCollisionCount; }
    FloatRect getBounds() const;
    float getVerticalPosition() const { return verticalPosition; }

    void activateShield() { hasShield = true; }
    void deactivateShield() { hasShield = false; }
    void activateMagnet() { hasMagnet = true; }
    void deactivateMagnet() { hasMagnet = false; }
    void activateJetpack() { hasJetpack = true; }
    void deactivateJetpack() { hasJetpack = false; }
    void activateDoubleCoin() { hasDoubleCoin = true; }
    void deactivateDoubleCoin() { hasDoubleCoin = false; }
    void activateScoreBoost() { hasScoreBoost = true; }
    void deactivateScoreBoost() { hasScoreBoost = false; }
    bool hasScoreBoostActive() const { return hasScoreBoost; }
    void incrementSlightCollision() { slightCollisionCount++; }
    void resetSlightCollisions() { slightCollisionCount = 0; }

    void setTexture(Texture& tex);
    void setPosition(float x, float y);
    void draw(RenderWindow& window);

    void reset();
};

#endif



