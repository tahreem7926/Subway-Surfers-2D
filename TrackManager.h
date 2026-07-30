#ifndef TRACKMANAGER_H
#define TRACKMANAGER_H

#include "GameList.h"
#include "Obstacle.h"
#include "Coin.h"
#include "PowerUp.h"
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;
using namespace sf;

class TrackManager {
private:
    GameList<Obstacle> obstacles;
    GameList<Coin> coins;
    GameList<PowerUp> powerUps;

    float spawnTimer;
    float coinSpawnTimer;
    float powerUpSpawnTimer;

    float obstacleSpawnRate;
    float coinSpawnRate;
    float powerUpSpawnRate;

    float minObstacleDistance;
    float lastObstaclePosition;
    int spawnedThisFrame;
    int currentScore;

    Texture* trainTexture;
    Texture* barrierTexture;
    Texture* coneTexture;
    Texture* fenceTexture;
    Texture* obstacleTexture;
    Texture* coinTexture;
    Texture* magnetTexture;
    Texture* jetpackTexture;
    Texture* shieldTexture;
    Texture* doubleCoinTexture;
    Texture* scoreBoosterTexture;
    Texture* trackTexture;

    // Track scrolling
    RectangleShape trackSegment1;
    RectangleShape trackSegment2;
    RectangleShape trackSegment3;
    float trackSpeed;
    float trackOffsets[3];  // Y positions for each track segment
    Sprite trackSprite1;
    Sprite trackSprite2;
    Sprite trackSprite3;

    int getRandomLane();
    void spawnObstacle();
    void spawnCoin();
    void spawnPowerUp();
    void updateTrackScrolling(float deltaTime);

public:
    TrackManager();
    ~TrackManager();

    void update(float deltaTime, float currentSpeed);
    void adjustSpawnRates(float speedMultiplier);
    void clearAll();
    void updateScore(int score);  // Add score update method
    void spawnJetpackCoins();  // Special coin spawn for jetpack mode
    float jetpackCoinTimer;  // Timer for jetpack coin spawning

    GameList<Obstacle>& getObstacles() { return obstacles; }
    GameList<Coin>& getCoins() { return coins; }
    GameList<PowerUp>& getPowerUps() { return powerUps; }

    void setTextures(Texture& train, Texture& barrier,
        Texture& cone, Texture& fence, Texture& obstacle,
        Texture& coin, Texture& magnet,
        Texture& jetpack, Texture& shield,
        Texture& doubleCoin, Texture& scoreBooster, Texture& track);

    void draw(RenderWindow& window);
};

#endif
