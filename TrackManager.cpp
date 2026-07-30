#include "TrackManager.h"
#include "Obstacle.h"
#include "Coin.h"
#include "PowerUp.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;
using namespace sf;

TrackManager::TrackManager() {
    spawnTimer = 0.0f;
    coinSpawnTimer = 0.0f;
    powerUpSpawnTimer = 0.0f;

    obstacleSpawnRate = 2.0f;
    coinSpawnRate = 0.5f;  // Spawn coins every 0.5 seconds
    powerUpSpawnRate = 5.0f; 

    minObstacleDistance = 300.0f;
    lastObstaclePosition = 1000.0f;
    spawnedThisFrame = 0;
    currentScore = 0;
    jetpackCoinTimer = 0.0f;

    trainTexture = nullptr;
    barrierTexture = nullptr;
    coneTexture = nullptr;
    fenceTexture = nullptr;
    obstacleTexture = nullptr;
    coinTexture = nullptr;
    magnetTexture = nullptr;
    jetpackTexture = nullptr;
    shieldTexture = nullptr;
    doubleCoinTexture = nullptr;
    trackTexture = nullptr;

    // Initialize track scrolling
    trackSpeed = 300.0f;  // pixels per second
    trackOffsets[0] = 0.0f;  // Y position for scrolling

    srand(static_cast<unsigned>(time(nullptr)));
}

TrackManager::~TrackManager() {
    clearAll();
}

int TrackManager::getRandomLane() {
    return rand() % 3;
}

void TrackManager::spawnObstacle() {
    // Limit to max 3 obstacles per frame
    if (spawnedThisFrame >= 3) {
        return;
    }

    int lane = getRandomLane();
    // Increased obstacle type range to include more Trains
    int obstacleType = rand() % 9;

    Obstacle* newObstacle = nullptr;

    switch (obstacleType) {
    case 0:
    case 1:  
    case 2:    // 3/8 chance for Train
        newObstacle = new Train(lane, lastObstaclePosition);
        if (trainTexture) newObstacle->setTexture(*trainTexture);
        break;
    case 3:
    case 4:  // 3/6 chance for Obstacle
    case 5:
        newObstacle = new Barrier(lane, lastObstaclePosition);
        if (obstacleTexture) newObstacle->setTexture(*obstacleTexture);
        break;
    case 6: 
    case 7:    // 2/8 chance for Cone
        newObstacle = new Cone(lane, lastObstaclePosition);
        if (coneTexture) newObstacle->setTexture(*coneTexture);
        break;
    case 8:  // 1/8 chance for Fence
        newObstacle = new Fence(lane, lastObstaclePosition);
        if (fenceTexture) newObstacle->setTexture(*fenceTexture);
        break;
    }

    if (newObstacle) {
        obstacles.add(newObstacle);
        spawnedThisFrame++;
        lastObstaclePosition += minObstacleDistance;
    }
}

void TrackManager::spawnCoin() {
    int lane = getRandomLane();
    // Spawn coins at the top of the screen (will scroll down with track)
    Coin* newCoin = new Coin(lane, -100.0f);
    if (coinTexture) newCoin->setTexture(*coinTexture);
    coins.add(newCoin);
}

void TrackManager::spawnJetpackCoins() {
    // Spawn coins in zigzag pattern very close together
    static int zigzagDirection = 0;
    
    // Alternate between lanes for zigzag effect
    int lane = zigzagDirection % 3;
    zigzagDirection++;
    
    // Spawn coin at top
    Coin* newCoin = new Coin(lane, -100.0f);
    if (coinTexture) newCoin->setTexture(*coinTexture);
    coins.add(newCoin);
}

void TrackManager::spawnPowerUp() {
    const float spawnPos = 1000.0f;
    const float conflictRange = 250.0f;
    int lane = getRandomLane();
    // Avoid spawning on top of an obstacle or another power-up in the same lane.
    for (int attempt = 0; attempt < 3; attempt++) {
        bool conflict = false;
        for (int i = 0; i < obstacles.size(); i++) {
            if (obstacles[i] && obstacles[i]->getLane() == lane &&
                abs(obstacles[i]->getPosition() - spawnPos) < conflictRange) {
                conflict = true;
                break;
            }
        }
        if (!conflict) {
            for (int i = 0; i < powerUps.size(); i++) {
                if (powerUps[i] && powerUps[i]->getLane() == lane &&
                    abs(powerUps[i]->getPosition() - spawnPos) < conflictRange) {
                    conflict = true;
                    break;
                }
            }
        }
        if (!conflict) break;
        lane = getRandomLane();
    }
    
    // Magnet 30%, DoubleCoin 25%, Jetpack 18%, ScoreBoost 15%, Shield 12% 
    int roll = rand() % 100;
    int powerUpType;
    if (roll < 30) powerUpType = 0;
    else if (roll < 55) powerUpType = 3;
    else if (roll < 73) powerUpType = 1;
    else if (roll < 88) powerUpType = 4;
    else powerUpType = 2;

    PowerUp* newPowerUp = nullptr;

    switch (powerUpType) {
    case 0:
        newPowerUp = new MagnetPower(lane, spawnPos);
        if (magnetTexture) newPowerUp->setTexture(*magnetTexture);
        break;
    case 1:
        newPowerUp = new JetpackPower(lane, spawnPos);
        if (jetpackTexture) newPowerUp->setTexture(*jetpackTexture);
        break;
    case 2:
        newPowerUp = new ShieldPower(lane, spawnPos);
        if (shieldTexture) newPowerUp->setTexture(*shieldTexture);
        break;
    case 3:
        newPowerUp = new DoubleCoinPower(lane, spawnPos);
        if (doubleCoinTexture) newPowerUp->setTexture(*doubleCoinTexture);
        break;
    case 4:
        newPowerUp = new ScoreBoosterPower(lane, spawnPos);
        if (scoreBoosterTexture) newPowerUp->setTexture(*scoreBoosterTexture);
        break;
    }

    if (newPowerUp) {
        powerUps.add(newPowerUp);
    }
}

void TrackManager::update(float deltaTime, float currentSpeed) {
    // Reset spawn counter for this frame
    spawnedThisFrame = 0;

    // Update track scrolling
    updateTrackScrolling(deltaTime);

    for (int i = 0; i < obstacles.size(); i++) {
        if (obstacles[i]) {
            obstacles[i]->updatePosition(currentSpeed * deltaTime * 100.0f);
        }
    }

    for (int i = 0; i < coins.size(); i++) {
        if (coins[i]) {
            // Use track speed to keep coins synced with scrolling
            coins[i]->updatePosition(trackSpeed * deltaTime);
            coins[i]->update(deltaTime);
        }
    }

    for (int i = 0; i < powerUps.size(); i++) {
        if (powerUps[i]) {
            powerUps[i]->updatePosition(currentSpeed * deltaTime * 100.0f);
        }
    }

    obstacles.removeInactive();
    coins.removeInactive();
    powerUps.removeInactive();

    // Dynamic spawn rate based on score (starts slow, gets faster)
    float scoreMultiplier = 1.0f + (currentScore / 1000.0f);  // Increases with score
    float adjustedSpawnRate = 2.5f / scoreMultiplier;  // Slower at start (2.5s), faster as score increases

    spawnTimer += deltaTime;
    if (spawnTimer >= adjustedSpawnRate) {
        spawnObstacle();
        spawnTimer = 0.0f;
    }

    coinSpawnTimer += deltaTime;
    if (coinSpawnTimer >= coinSpawnRate) {
        spawnCoin();
        coinSpawnTimer = 0.0f;
    }

    powerUpSpawnTimer += deltaTime;
    if (powerUpSpawnTimer >= powerUpSpawnRate) {
        spawnPowerUp();
        powerUpSpawnTimer = 0.0f;
    }
}

void TrackManager::adjustSpawnRates(float speedMultiplier) {
    // Calculate new spawn rates based on speed
    // As speed increases, spawn rates decrease (enemies appear more frequently)
    obstacleSpawnRate = 2.0f / speedMultiplier;
    coinSpawnRate = 1.0f / speedMultiplier;
    
    // Set minimum spawn rates to prevent game from becoming impossible
    // Obstacles: minimum spawn every 0.5 seconds
    // Coins: minimum spawn every 0.2 seconds
    const float MIN_OBSTACLE_SPAWN_RATE = 0.5f;
    const float MIN_COIN_SPAWN_RATE = 0.2f;
    
    if (obstacleSpawnRate < MIN_OBSTACLE_SPAWN_RATE) {
        obstacleSpawnRate = MIN_OBSTACLE_SPAWN_RATE;
    }
    if (coinSpawnRate < MIN_COIN_SPAWN_RATE) {
        coinSpawnRate = MIN_COIN_SPAWN_RATE;
    }
}

void TrackManager::clearAll() {
    obstacles.clear();
    coins.clear();
    powerUps.clear();
}

void TrackManager::setTextures(Texture& train, Texture& barrier,
    Texture& cone, Texture& fence, Texture& obstacle,
    Texture& coin, Texture& magnet,
    Texture& jetpack, Texture& shield,
    Texture& doubleCoin, Texture& scoreBooster, Texture& track) {
    trainTexture = &train;
    barrierTexture = &barrier;
    coneTexture = &cone;
    fenceTexture = &fence;
    obstacleTexture = &obstacle;
    coinTexture = &coin;
    magnetTexture = &magnet;
    jetpackTexture = &jetpack;
    shieldTexture = &shield;
    doubleCoinTexture = &doubleCoin;
    scoreBoosterTexture = &scoreBooster;
    trackTexture = &track;

    // Setup track sprites with the track texture
    trackSprite1.setTexture(track);
    // Setup track sprites - keep it simple
    trackSprite1.setTexture(track);
    trackSprite1.setScale(0.95f, 0.95f);

    trackSprite2.setTexture(track);
    trackSprite2.setScale(0.95f, 0.95f);

    trackSprite3.setTexture(track);
    trackSprite3.setScale(0.95f, 0.95f);
}

void TrackManager::updateTrackScrolling(float deltaTime) {
    // Simple smooth scrolling
    trackOffsets[0] += trackSpeed * deltaTime;
    
    // Reset when it loops (track sprite is approximately 760 pixels tall at 0.95 scale)
    if (trackOffsets[0] > 760) {
        trackOffsets[0] -= 760;
    }
}

void TrackManager::draw(RenderWindow& window) {
    // Draw dark background
    RectangleShape background(Vector2f(1200, 800));
    background.setFillColor(Color(50, 50, 50));
    window.draw(background);

    // Calculate lane width
    float laneWidth = 400.0f;  // 3 lanes, 1200 / 3
    float startX = 50.0f;    // Shift tracks to the left

    // Draw 3 lanes
    for (int lane = 0; lane < 3; lane++) {
        float laneX = startX + (lane * laneWidth);
        
        // Draw track scrolling in this lane
        // Draw current track
        trackSprite1.setPosition(laneX, trackOffsets[0]);
        window.draw(trackSprite1);
        
        // Draw next track (above)
        trackSprite2.setPosition(laneX, trackOffsets[0] - 760);
        window.draw(trackSprite2);
        
        // Draw next track (below)
        trackSprite3.setPosition(laneX, trackOffsets[0] + 760);
        window.draw(trackSprite3);
    }

    // Draw obstacles
    for (int i = 0; i < obstacles.size(); i++) {
        if (obstacles[i] && obstacles[i]->isActive()) {
            obstacles[i]->draw(window);
        }
    }

    // Draw coins
    for (int i = 0; i < coins.size(); i++) {
        if (coins[i] && coins[i]->isActive()) {
            coins[i]->draw(window);
        }
    }

    // Draw power-ups
    for (int i = 0; i < powerUps.size(); i++) {
        if (powerUps[i] && powerUps[i]->isActive()) {
            powerUps[i]->draw(window);
        }
    }
}

void TrackManager::updateScore(int score) {
    currentScore = score;
}


