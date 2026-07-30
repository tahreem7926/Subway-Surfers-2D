#include "GameEngine.h"
#include "Theme.h"
#include <algorithm>
#include "Obstacle.h"
#include "Coin.h"
#include "PowerUp.h"
#include "GameList.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

using namespace std;
using namespace sf;

GameEngine::GameEngine(): window(VideoMode(1200, 800), "Subway Surfers 2D") {
    currentState = START_MENU;
    gameSpeed = BASE_SPEED;
    speedIncrement = 0.5f;
    speedIncreaseTimer = 0.0f;
    backgroundOffset = 0.0f;
    playerName = "";
    activePowerUpCount = 0;
    isJetpackMode = false;
    menuAnimationTimer = 0.0f;
    gameOverAnimationTimer = 0.0f;

    for (int i = 0; i < 10; i++) {
        activePowerUpTypes[i] = "";
        activePowerUpTimers[i] = 0.0f;
        activePowerUpDurations[i] = 0.0f;
    }
    window.setFramerateLimit(60);
    loadResources();
}
void GameEngine::loadResources() {
    bool fontLoaded = false;
    if (font.loadFromFile("LilitaOne-Regular.ttf")) {
        cout << "Successfully loaded LilitaOne-Regular font\n";
        fontLoaded = true;
    }
    if (!fontLoaded) {
        cout << "Warning: Could not load font from any location. Text may not render.\n";
    }
    if (!backgroundTexture.loadFromFile("background.png")) {
        cout << "Failed to load background.png\n";
    }
    else {
        cout << "Successfully loaded background.png\n";
    }
    if (!playerTexture.loadFromFile("jack.png")) {
        cout << "Failed to load jack.png\n";
    }
    else {
        cout << "Successfully loaded jack.png\n";
    }
    if (!trainTexture.loadFromFile("train.png")) {
        cout << "Failed to load train.png\n";
    }
    else {
        cout << "Successfully loaded train.png\n";
    }
    if (!barrierTexture.loadFromFile("barrier.png")) {
        cout << "Warning: barrier.png not found, using train.png as fallback\n";
        barrierTexture = trainTexture;
    }
    else {
        cout << "Successfully loaded barrier.png\n";
    }
    if (!coneTexture.loadFromFile("cone.png")) {
        cout << "Warning: cone.png not found, using train.png as fallback\n";
        if (!coneTexture.loadFromFile("train.png")) {
            cout << "Failed to load cone texture\n";
        }
    }
    else {
        cout << "Successfully loaded cone.png\n";
    }
    if (!fenceTexture.loadFromFile("fence.png")) {
        cout << "Warning: fence.png not found\n";
    }
    else {
        cout << "Successfully loaded fence.png\n";
    }
    if (!obstacleTexture.loadFromFile("Obstacle.png")) {
        cout << "Failed to load Obstacle.png\n";
    }
    else {
        cout << "Successfully loaded Obstacle.png\n";
    }
    if (!coinTexture.loadFromFile("coins.png")) {
        cout << "Failed to load coins.png\n";
    }
    else {
        cout << "Successfully loaded coins.png\n";
    }
    if (!magnetTexture.loadFromFile("magnet.png")) {
        cout << "Failed to load magnet.png\n";
    }
    else {
        cout << "Successfully loaded magnet.png\n";
    }
    if (!jetpackTexture.loadFromFile("jetpack.png")) {
        cout << "Failed to load jetpack.png\n";
    }
    else {
        cout << "Successfully loaded jetpack.png\n";
    }
    if (!jackTexture.loadFromFile("jack.png")) {
        cout << "Failed to load jack.png\n";
    }
    else {
        cout << "Successfully loaded jack.png\n";
    }
    if (!shieldTexture.loadFromFile("shield.png")) {
        cout << "Failed to load shield.png\n";
    }
    else {
        cout << "Successfully loaded shield.png\n";
    }
    if (!doubleCoinTexture.loadFromFile("double_coin.png")) {
        cout << "Warning: double_coin.png not found, falling back to coins.png\n";
        if (!doubleCoinTexture.loadFromFile("coins.png")) {
            cout << "Failed to load double coin texture\n";
        }
    }
    else {
        cout << "Successfully loaded double_coin.png\n";
    }
    if (!scoreBoosterTexture.loadFromFile("scoreBooster.png")) {
        cout << "Warning: scoreBooster.png not found\n";
    }
    else {
        cout << "Successfully loaded scoreBooster.png\n";
    }
    if (!skyTexture.loadFromFile("sky.jpg")) {
        cout << "Failed to load sky.jpg\n";
    }
    else {
        cout << "Successfully loaded sky.jpg\n";
    }
    if (!titleTexture.loadFromFile("title.png")) {
        cout << "Failed to load title.png\n";
    }
    else {
        cout << "Successfully loaded title.png\n";
    }
    if (!startButtonTexture.loadFromFile("start.png")) {
        cout << "Failed to load start.png\n";
    }
    else {
        cout << "Successfully loaded start.png\n";
    }
    if (!trackTexture.loadFromFile("track.png")) {
        cout << "Warning: track.png not found\n";
    }
    else {
        cout << "Successfully loaded track.png\n";
    }
    if (!musicBuffer.loadFromFile("song.wav")) {
        cout << "Warning: song.wav not found\n";
    }
    else {
        cout << "Successfully loaded song.wav\n";
        backgroundMusic.setBuffer(musicBuffer);
        backgroundMusic.setLoop(true);
        backgroundMusic.setVolume(50.0f);
        backgroundMusic.play();
    }

    backgroundSprite.setTexture(backgroundTexture);
    backgroundSprite.setTextureRect(IntRect(0, 0, 1200, 800));

    titleSprite.setTexture(titleTexture);
    titleSprite.setOrigin(titleTexture.getSize().x / 2.0f, titleTexture.getSize().y / 2.0f);
    titleSprite.setPosition(600, 200);
    titleSprite.setScale(0.8f, 0.8f);

    startButtonSprite.setTexture(startButtonTexture);
    startButtonSprite.setOrigin(startButtonTexture.getSize().x / 2.0f, startButtonTexture.getSize().y / 2.0f);
    startButtonSprite.setPosition(600, 450);
    startButtonSprite.setScale(0.5f, 0.5f);

    skyBackground.setTexture(skyTexture);
    skyBackground.setPosition(0, 0);
    skyBackground.setScale(1200.0f / skyTexture.getSize().x, 800.0f / skyTexture.getSize().y);

    player.setTexture(playerTexture);
    player.setPosition(200, 650);

    trackManager.setTextures(trainTexture, barrierTexture, coneTexture, fenceTexture, obstacleTexture,coinTexture, magnetTexture, jetpackTexture, shieldTexture, doubleCoinTexture, scoreBoosterTexture, trackTexture);

    scoreText.setFont(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(10, 10);

    coinText.setFont(font);
    coinText.setCharacterSize(24);
    coinText.setFillColor(Color::Yellow);
    coinText.setPosition(10, 40);

    gameOverText.setFont(font);
    gameOverText.setCharacterSize(48);
    gameOverText.setFillColor(Theme::ACCENT_DANGER);
    gameOverText.setString("GAME OVER!");
    gameOverText.setOrigin(gameOverText.getLocalBounds().width / 2.0f, gameOverText.getLocalBounds().height / 2.0f);
    gameOverText.setPosition(400, 200);

    menuText.setFont(font);
    menuText.setCharacterSize(30);
    menuText.setFillColor(Color::White);
    menuText.setString("Press ENTER to Play");
    menuText.setOrigin(menuText.getLocalBounds().width / 2.0f, menuText.getLocalBounds().height / 2.0f);
    menuText.setPosition(400, 400);

    startMenuTitle.setFont(font);
    startMenuTitle.setCharacterSize(72);
    startMenuTitle.setFillColor(Color::Green);
    startMenuTitle.setString("SUBWAY SURFERS");
    startMenuTitle.setOrigin(startMenuTitle.getLocalBounds().width / 2.0f, startMenuTitle.getLocalBounds().height / 2.0f);
    startMenuTitle.setPosition(600, 150);

    startMenuExit.setFont(font);
    startMenuExit.setCharacterSize(32);
    startMenuExit.setFillColor(Color::Red);
    startMenuExit.setString("Press ESC to Exit");
    startMenuExit.setOrigin(startMenuExit.getLocalBounds().width / 2.0f, startMenuExit.getLocalBounds().height / 2.0f);
    startMenuExit.setPosition(600, 450);

    menuLeaderboard.setFont(font);
    menuLeaderboard.setCharacterSize(28);
    menuLeaderboard.setFillColor(Theme::TEXT_PRIMARY);
    menuLeaderboard.setString("Press L for Leaderboard");
    menuLeaderboard.setOrigin(menuLeaderboard.getLocalBounds().width / 2.0f, menuLeaderboard.getLocalBounds().height / 2.0f);
    menuLeaderboard.setPosition(600, 500);

    nameEntryPrompt.setFont(font);
    nameEntryPrompt.setCharacterSize(40);
    nameEntryPrompt.setFillColor(Theme::TEXT_PRIMARY);
    nameEntryPrompt.setString("Enter Your Name:");
    nameEntryPrompt.setOrigin(nameEntryPrompt.getLocalBounds().width / 2.0f, nameEntryPrompt.getLocalBounds().height / 2.0f);
    nameEntryPrompt.setPosition(600, 250);

    nameEntryInput.setFont(font);
    nameEntryInput.setCharacterSize(36);
    nameEntryInput.setFillColor(Theme::ACCENT_POSITIVE);
    nameEntryInput.setString("_");
    nameEntryInput.setOrigin(nameEntryInput.getLocalBounds().width / 2.0f, nameEntryInput.getLocalBounds().height / 2.0f);
    nameEntryInput.setPosition(600, 350);
}

void GameEngine::handleInput() {
    Event event;

    while (window.pollEvent(event)) {
        if (event.type == Event::Closed)
            window.close();

        if (currentState == NAME_ENTRY && event.type == Event::TextEntered) {
            if (event.text.unicode < 128 && playerName.length() < 20) {
                char c = static_cast<char>(event.text.unicode);
                if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
                    playerName += c;
                    cout << "Name input: " << playerName << endl;
                }
            }
        }

        if (event.type == Event::MouseButtonPressed) {
            if (event.mouseButton.button == Mouse::Left) {
                Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
                if (currentState == START_MENU) {
                    if (startButtonSprite.getGlobalBounds().contains(mousePos)) {
                        currentState = NAME_ENTRY;
                        playerName = "";
                    }
                }
            }
        }

        if (event.type == Event::KeyPressed) {
            if (currentState == START_MENU) {
                if (event.key.code == Keyboard::Enter) {
                    currentState = NAME_ENTRY;
                    playerName = "";
                    cout << "Entering NAME ENTRY state\n";
                }
                if (event.key.code == Keyboard::L) {
                    currentState = LEADERBOARD;
                    cout << "Opening LEADERBOARD from START_MENU\n";
                }
                if (event.key.code == Keyboard::Escape) {
                    window.close();
                }
            }
            else if (currentState == NAME_ENTRY) {
                if (event.key.code == Keyboard::Return || event.key.code == Keyboard::Enter) {
                    if (playerName.length() > 0) {
                        cout << "Player name confirmed: " << playerName << endl;
                        reset();
                        currentState = PLAYING;
                    }
                    else {
                        cout << "Name cannot be empty!\n";
                    }
                }
                else if (event.key.code == Keyboard::BackSpace) {
                    if (playerName.length() > 0) {
                        playerName.pop_back();
                        cout << "Name after backspace: " << playerName << endl;
                    }
                }
            }           
            else if (currentState == PLAYING) {
                    if (event.key.code == Keyboard::Escape) {
                        window.close();
                }
                else if (event.key.code == Keyboard::P) {
                    backgroundMusic.pause();
                    currentState = PAUSED;
                }
                if (event.key.code == Keyboard::Left || event.key.code == Keyboard::A) {
                    player.moveLeft();
                }
                if (event.key.code == Keyboard::Right || event.key.code == Keyboard::D) {
                    player.moveRight();
                }
                if (event.key.code == Keyboard::Up || event.key.code == Keyboard::W) {
                    player.jump();
                }
                if (event.key.code == Keyboard::Down || event.key.code == Keyboard::S) {
                    player.slide();
                }
            }
            else if (currentState == PAUSED) {
                if (event.key.code == Keyboard::Escape || event.key.code == Keyboard::P) {
                    backgroundMusic.play();
                    currentState = PLAYING;
                }
            }
            else if (currentState == GAME_OVER) {
                if (event.key.code == Keyboard::Space) {
                    currentState = LEADERBOARD;
                }
                else if (event.key.code == Keyboard::Escape) {
                    window.close();
                }
            }
            else if (currentState == LEADERBOARD) {
                if (event.key.code == Keyboard::Enter || event.key.code == Keyboard::Space) {
                    currentState = START_MENU;
                }
                else if (event.key.code == Keyboard::Escape) {
                    window.close();
                }
            }
        }
    }
}

void GameEngine::updateGame(float deltaTime) {
    if (currentState != PLAYING)
        return;

    deltaTime = std::clamp<float>(deltaTime, 0.0f, 0.1f);
    player.update(deltaTime);

    int playerLane = player.getCurrentLane();
    float playerX = (playerLane * Theme::LANE_WIDTH) + (Theme::LANE_WIDTH / 2.0f);
    float playerY = 700.0f;

    if (player.getIsJumping()) {
        playerY += player.getVerticalPosition() - 400.0f;
    }
    if (player.getIsSliding()) {
        playerY += 30.0f;
    }
    player.setPosition(playerX, playerY);

    backgroundOffset += gameSpeed * deltaTime * 100.0f;
    backgroundSprite.setTextureRect(IntRect(0, static_cast<int>(backgroundOffset), 800, 600));

    if (isJetpackMode) {
        trackManager.jetpackCoinTimer += deltaTime;
        if (trackManager.jetpackCoinTimer >= 0.2f) {
            trackManager.spawnJetpackCoins();
            trackManager.jetpackCoinTimer = 0.0f;
        }
    }

    trackManager.update(deltaTime, gameSpeed);
    scoreManager.setScoreMultiplier(player.hasScoreBoostActive() ? 2.0f : 1.0f);
    scoreManager.updateScore(deltaTime);
    trackManager.updateScore(scoreManager.getScore());

    if (player.hasMagnetActive()) {
        GameList<Coin>& coins = trackManager.getCoins();
        float magnetPullSpeed = 800.0f;
        for (int i = 0; i < coins.size(); i++) {
            Coin* coin = coins[i];
            if (coin && coin->isActive()) {
                coin->setMagnetized(true);
                coin->attractTowards(playerX, playerY, magnetPullSpeed * deltaTime);
            }
        }
    }
    else {
        GameList<Coin>& coins = trackManager.getCoins();
        for (int i = 0; i < coins.size(); i++) {
            Coin* coin = coins[i];
            if (coin) {
                coin->setMagnetized(false);
            }
        }
    }
    if (isJetpackMode) {
        GameList<Obstacle>& obstacles = trackManager.getObstacles();
        for (int i = 0; i < obstacles.size(); i++) {
            Obstacle* obs = obstacles[i];
            if (obs) {
                obs->deactivate();
            }
        }
    }

    updatePowerUps(deltaTime);
    checkCollisions();
    checkBoundaryCollision();
    increaseSpeed(deltaTime);
}

void GameEngine::increaseSpeed(float deltaTime) {
    speedIncreaseTimer += deltaTime;
    if (speedIncreaseTimer >= SPEED_INCREASE_INTERVAL) {
        gameSpeed += speedIncrement;
        gameSpeed = std::clamp<float>(gameSpeed, BASE_SPEED, MAX_SPEED);
        trackManager.adjustSpawnRates(gameSpeed / BASE_SPEED);
        speedIncreaseTimer = 0.0f;
    }
}

void GameEngine::updatePowerUps(float deltaTime) {
    for (int i = 0; i < activePowerUpCount; i++) {
        activePowerUpTimers[i] -= deltaTime;
        activePowerUpTimers[i] = findMax<float>(activePowerUpTimers[i], 0.0f);

        if (activePowerUpTimers[i] <= 0.0f) {
            string type = activePowerUpTypes[i];

            if (type == "magnet")
                player.deactivateMagnet();
            else if (type == "jetpack") {
                player.deactivateJetpack();
                isJetpackMode = false;
                player.setTexture(playerTexture);
            }
            else if (type == "shield")
                player.deactivateShield();
            else if (type == "doublecoin")
                player.deactivateDoubleCoin();
            else if (type == "scoreboost")
                player.deactivateScoreBoost();
            // Remove from array
            for (int j = i; j < activePowerUpCount - 1; j++) {
                activePowerUpTypes[j] = activePowerUpTypes[j + 1];
                activePowerUpTimers[j] = activePowerUpTimers[j + 1];
                activePowerUpDurations[j] = activePowerUpDurations[j + 1];
            }
            activePowerUpCount--;
            i--;
        }
    }
}

void GameEngine::checkCollisions() {
    FloatRect playerBounds = player.getBounds();

    // Check for obstacle collisions
    GameList<Obstacle>& obstacles = trackManager.getObstacles();
    for (int i = 0; i < obstacles.size(); i++) {
        Obstacle* obs = obstacles[i];
        if (obs && obs->isActive() && playerBounds.intersects(obs->getBounds())) {
            if (obs->getLane() != player.getCurrentLane()) {
                continue;
            }

            string type = obs->getCollisionType(player.getIsJumping(), player.getIsSliding());
            if (type == "full") {
                if (player.hasShieldActive()) {
                    obs->deactivate();
                    player.deactivateShield();
                }
                else {
                    currentState = GAME_OVER;
                    scoreManager.checkAndUpdateHighScore(playerName);
                    return;
                }
            }
            else if (type == "slight") {
                if (player.hasShieldActive()) {
                    obs->deactivate();
                    player.deactivateShield();
                }
                else {
                    player.incrementSlightCollision();
                    obs->deactivate();
                    if (player.getSlightCollisionCount() >= 3) {
                        currentState = GAME_OVER;
                        scoreManager.checkAndUpdateHighScore(playerName);
                    }
                }
            }
        }
    }

    // Check for coin collisions
    GameList<Coin>& coins = trackManager.getCoins();
    for (int i = 0; i < coins.size(); i++) {
        Coin* coin = coins[i];
        if (coin && coin->isActive() && playerBounds.intersects(coin->getBounds())) {
            if (!isJetpackMode && !coin->getMagnetized() && coin->getLane() != player.getCurrentLane()) {
                continue;
            }
            coin->collect();
            scoreManager.addCoinScore(player.hasDoubleCoinActive());
        }
    }

    // Check for power-up collisions
    GameList<PowerUp>& powerUps = trackManager.getPowerUps();
    for (int i = 0; i < powerUps.size(); i++) {
        PowerUp* p = powerUps[i];
        if (p && p->isActive() && playerBounds.intersects(p->getBounds())) {
            if (p->getLane() != player.getCurrentLane()) {
                continue;
            }

            string powerUpType = p->getType();
            bool powerUpAlreadyActive = false;
            int existingPowerUpIndex = -1;

            for (int j = 0; j < activePowerUpCount; j++) {
                if (activePowerUpTypes[j] == powerUpType) {
                    powerUpAlreadyActive = true;
                    existingPowerUpIndex = j;
                    break;
                }
            }

            if (powerUpAlreadyActive) {
                activePowerUpTimers[existingPowerUpIndex] = p->getDuration();
            }
            else {
                p->applyEffect(player);
                if (powerUpType == "jetpack") {
                    isJetpackMode = true;
                    player.setTexture(jackTexture);
                }

                if (activePowerUpCount < 10) {
                    activePowerUpTypes[activePowerUpCount] = powerUpType;
                    activePowerUpTimers[activePowerUpCount] = p->getDuration();
                    activePowerUpDurations[activePowerUpCount] = p->getDuration();
                    activePowerUpCount++;
                }
            }
            p->collect();
        }
    }
}

void GameEngine::checkBoundaryCollision() {
    int currentLane = player.getCurrentLane();
    FloatRect playerBounds = player.getBounds();

    if (currentLane == 0 && playerBounds.left < 0) {
        if (player.hasShieldActive()) {
            player.deactivateShield();
        }
        else {
            currentState = GAME_OVER;
            scoreManager.checkAndUpdateHighScore(playerName);
        }
    }

    if (currentLane == 2 && playerBounds.left + playerBounds.width > 1200) {
        if (player.hasShieldActive()) {
            player.deactivateShield();
        }
        else {
            currentState = GAME_OVER;
            scoreManager.checkAndUpdateHighScore(playerName);
        }
    }
}

void GameEngine::renderGame() {
    if (isJetpackMode) {
        window.clear(Color::Cyan);
        window.draw(skyBackground);
        GameList<Coin>& coins = trackManager.getCoins();
        for (int i = 0; i < coins.size(); i++) {
            if (coins[i] && coins[i]->isActive()) {
                coins[i]->draw(window);
            }
        }
    }
    else {
        window.clear(Color::Black);
        trackManager.draw(window);
    }

    player.draw(window);

    int currentScore = scoreManager.getScore();
    int currentCoins = scoreManager.getCoinsCollected();

    RectangleShape scoreBox(Vector2f(Theme::HUD_WIDTH, Theme::HUD_HEIGHT));
    scoreBox.setFillColor(Theme::PANEL_BG);
    scoreBox.setOutlineThickness(3.0f);
    scoreBox.setOutlineColor(Theme::ACCENT_POSITIVE);
    scoreBox.setPosition(Theme::HUD_X, Theme::HUD_Y);
    window.draw(scoreBox);

    // Score Label
    Text scoreLabel;
    scoreLabel.setFont(font);
    scoreLabel.setCharacterSize(Theme::FONT_SIZE_SMALL);
    scoreLabel.setFillColor(Theme::TEXT_PRIMARY);
    scoreLabel.setString("Score: ");
    scoreLabel.setPosition(Theme::HUD_X + 10, Theme::HUD_Y + 5);
    window.draw(scoreLabel);

    // Score Display
    Text scoreDisplay;
    scoreDisplay.setFont(font);
    scoreDisplay.setCharacterSize(Theme::FONT_SIZE_SMALL);
    scoreDisplay.setFillColor(Theme::ACCENT_DANGER);
    scoreDisplay.setString(to_string(currentScore));
    scoreDisplay.setPosition(Theme::HUD_X + 110, Theme::HUD_Y + 5);
    window.draw(scoreDisplay);

    // Coins Label
    Text coinsLabel;
    coinsLabel.setFont(font);
    coinsLabel.setCharacterSize(Theme::FONT_SIZE_SMALL);
    coinsLabel.setFillColor(Theme::TEXT_PRIMARY);
    coinsLabel.setString("Coins: ");
    coinsLabel.setPosition(Theme::HUD_X + 10, Theme::HUD_Y + 40);
    window.draw(coinsLabel);

    // Coins Display
    Text coinsDisplay;
    coinsDisplay.setFont(font);
    coinsDisplay.setCharacterSize(Theme::FONT_SIZE_SMALL);
    coinsDisplay.setFillColor(Theme::ACCENT_POSITIVE);
    coinsDisplay.setString(to_string(currentCoins));
    coinsDisplay.setPosition(Theme::HUD_X + 110, Theme::HUD_Y + 40);
    window.draw(coinsDisplay);

    // PowerUps
    for (int i = 0; i < activePowerUpCount; i++) {
        float powerUpTimeRemaining = activePowerUpTimers[i];
        float powerUpDuration = activePowerUpDurations[i];
        float progress = (powerUpDuration > 0.0f) ? (powerUpTimeRemaining / powerUpDuration) : 0.0f;
        progress = std::clamp<float>(progress, 0.0f, 1.0f);

        float rowY = 655 - i * 40;

        // Background
        RectangleShape sliderBg(Vector2f(200, 15));
        sliderBg.setFillColor(Theme::PANEL_BG);
        sliderBg.setOutlineThickness(2.0f);
        sliderBg.setOutlineColor(Theme::TEXT_MUTED);
        sliderBg.setPosition(980, rowY);
        window.draw(sliderBg);

        // Color coded by power-up type
        sf::Color powerUpColor = Theme::ACCENT_POSITIVE;
        if (activePowerUpTypes[i] == "magnet")
            powerUpColor = Color::Magenta;
        else if (activePowerUpTypes[i] == "jetpack")
            powerUpColor = Color::Yellow;
        else if (activePowerUpTypes[i] == "shield")
            powerUpColor = Color::Blue;
        else if (activePowerUpTypes[i] == "doublecoin")
            powerUpColor = Color::Cyan;
        else if (activePowerUpTypes[i] == "scoreboost")
            powerUpColor = Color::Green;

        // Progress fill
        RectangleShape sliderFill(Vector2f(200 * progress, 15));
        sliderFill.setFillColor(powerUpColor);
        sliderFill.setPosition(980, rowY);
        window.draw(sliderFill);

        // Label
        Text powerUpLabel;
        powerUpLabel.setFont(font);
        powerUpLabel.setCharacterSize(12);
        powerUpLabel.setFillColor(powerUpColor);
        powerUpLabel.setString(activePowerUpTypes[i]);
        powerUpLabel.setPosition(985, rowY - 20);
        window.draw(powerUpLabel);

        // Time remaining
        Text timeRemaining;
        timeRemaining.setFont(font);
        timeRemaining.setCharacterSize(12);
        timeRemaining.setFillColor(Theme::TEXT_PRIMARY);
        stringstream ssTime;
        ssTime.precision(1);
        ssTime << fixed << powerUpTimeRemaining << "s";
        timeRemaining.setString(ssTime.str());
        timeRemaining.setPosition(1120, rowY - 20);
        window.draw(timeRemaining);
    }
}

void GameEngine::renderStartMenu() {
    window.clear(Color(20, 20, 40));

    // Gradient-like background
    for (int i = 0; i < 10; i++) {
        RectangleShape bg(Vector2f(1200, 80));
        bg.setPosition(0, i * 80);
        int colorValue = 20 + (i * 5);
        bg.setFillColor(Color(colorValue, colorValue, colorValue + 20));
        window.draw(bg);
    }

    // Animated title
    menuAnimationTimer += 0.016f;
    float titleScale = 0.8f + 0.05f * sin(menuAnimationTimer * 2.0f);
    titleSprite.setScale(titleScale, titleScale);
    window.draw(titleSprite);

    // Add subtitle
    Text subtitle;
    subtitle.setFont(font);
    subtitle.setCharacterSize(24);
    subtitle.setFillColor(Color::Cyan);
    subtitle.setString("Run, Jump, Collect Coins!");
    subtitle.setOrigin(subtitle.getLocalBounds().width / 2.0f, subtitle.getLocalBounds().height / 2.0f);
    subtitle.setPosition(600, 300);
    window.draw(subtitle);

    // Animated start button
    float buttonScale = 0.5f + 0.05f * sin(menuAnimationTimer * 1.5f);
    startButtonSprite.setScale(buttonScale, buttonScale);
    window.draw(startButtonSprite);

    Text exitText;
    exitText.setFont(font);
    exitText.setCharacterSize(20);
    exitText.setFillColor(Color(150, 150, 150));
    exitText.setString("Press ESC to Exit");
    exitText.setOrigin(exitText.getLocalBounds().width / 2.0f, exitText.getLocalBounds().height / 2.0f);
    exitText.setPosition(600, 700);
    window.draw(menuLeaderboard);
    window.draw(exitText);
}

void GameEngine::renderNameEntry() {
    window.clear(Color(30, 30, 50));

    //Background pattern
    for (int i = 0; i < 10; i++) {
        RectangleShape bg(Vector2f(1200, 80));
        bg.setPosition(0, i * 80);
        bg.setFillColor(Color(30 + (i % 2) * 5, 30 + (i % 2) * 5, 50 + (i % 2) * 5));
        window.draw(bg);
    }

    Text welcomeText;
    welcomeText.setFont(font);
    welcomeText.setCharacterSize(48);
    welcomeText.setFillColor(Color::Cyan);
    welcomeText.setString("Welcome!");
    welcomeText.setOrigin(welcomeText.getLocalBounds().width / 2.0f, welcomeText.getLocalBounds().height / 2.0f);
    welcomeText.setPosition(600, 120);
    window.draw(welcomeText);

    window.draw(nameEntryPrompt);

    // Styled input box with glow effect
    RectangleShape inputBoxBorder(Vector2f(510, 70));
    inputBoxBorder.setFillColor(Color::Transparent);
    inputBoxBorder.setOutlineThickness(3.0f);
    inputBoxBorder.setOutlineColor(Color::Cyan);
    inputBoxBorder.setOrigin(inputBoxBorder.getLocalBounds().width / 2.0f, inputBoxBorder.getLocalBounds().height / 2.0f);
    inputBoxBorder.setPosition(600, 350);
    window.draw(inputBoxBorder);

    RectangleShape inputBox(Vector2f(500, 60));
    inputBox.setFillColor(Theme::PANEL_BG);
    inputBox.setOutlineThickness(1.0f);
    inputBox.setOutlineColor(Theme::ACCENT_POSITIVE);
    inputBox.setOrigin(inputBox.getLocalBounds().width / 2.0f, inputBox.getLocalBounds().height / 2.0f);
    inputBox.setPosition(600, 350);
    window.draw(inputBox);

    nameEntryInput.setString(playerName.empty() ? "_" : playerName + "_");
    nameEntryInput.setOrigin(nameEntryInput.getLocalBounds().width / 2.0f, nameEntryInput.getLocalBounds().height / 2.0f);
    nameEntryInput.setPosition(600, 350);
    window.draw(nameEntryInput);

    Text instructions;
    instructions.setFont(font);
    instructions.setCharacterSize(20);
    instructions.setFillColor(Theme::TEXT_MUTED);
    instructions.setString("Type your name and press ENTER (max 20 characters)");
    instructions.setOrigin(instructions.getLocalBounds().width / 2.0f, instructions.getLocalBounds().height / 2.0f);
    instructions.setPosition(600, 500);
    window.draw(instructions);

    // Character counter
    Text charCount;
    charCount.setFont(font);
    charCount.setCharacterSize(16);
    charCount.setFillColor(Color(150, 150, 150));
    charCount.setString(to_string(playerName.length()) + " / 20");
    charCount.setOrigin(charCount.getLocalBounds().width / 2.0f, 0);
    charCount.setPosition(600, 560);
    window.draw(charCount);
}

void GameEngine::renderGameOver() {
    window.clear(Color(40, 0, 0));

    // Draw semi-transparent overlay
    for (int i = 0; i < 10; i++) {
        RectangleShape overlay(Vector2f(1200, 80));
        overlay.setPosition(0, i * 80);
        overlay.setFillColor(Color(50, 20, 20));
        window.draw(overlay);
    }

    // Animated "GAME OVER" text
    gameOverAnimationTimer += 0.016f;
    float wobble = 5.0f * sin(gameOverAnimationTimer * 3.0f);
    gameOverText.setPosition(600 + wobble, 100);
    window.draw(gameOverText);

    // Final Score Panel
    Text finalScoreLabel;
    finalScoreLabel.setFont(font);
    finalScoreLabel.setCharacterSize(20);
    finalScoreLabel.setFillColor(Color(200, 200, 200));
    finalScoreLabel.setString("FINAL SCORE");
    finalScoreLabel.setOrigin(finalScoreLabel.getLocalBounds().width / 2.0f, 0);
    finalScoreLabel.setPosition(600, 220);
    window.draw(finalScoreLabel);

    Text finalScore;
    finalScore.setFont(font);
    finalScore.setCharacterSize(48);
    finalScore.setFillColor(Theme::ACCENT_DANGER);
    finalScore.setString(to_string(scoreManager.getScore()));
    finalScore.setOrigin(finalScore.getLocalBounds().width / 2.0f, 0);
    finalScore.setPosition(600, 250);
    window.draw(finalScore);

    // Coins collected
    Text coinsLabel;
    coinsLabel.setFont(font);
    coinsLabel.setCharacterSize(18);
    coinsLabel.setFillColor(Color(200, 200, 200));
    coinsLabel.setString("Coins Collected: ");
    coinsLabel.setPosition(250, 340);
    window.draw(coinsLabel);

    Text coinsValue;
    coinsValue.setFont(font);
    coinsValue.setCharacterSize(24);
    coinsValue.setFillColor(Color::Yellow);
    coinsValue.setString(to_string(scoreManager.getCoinsCollected()));
    coinsValue.setPosition(600, 335);
    window.draw(coinsValue);

    Text highScoreTitle;
    highScoreTitle.setFont(font);
    highScoreTitle.setCharacterSize(20);
    highScoreTitle.setFillColor(Color(200, 200, 200));
    highScoreTitle.setString("BEST SCORE");
    highScoreTitle.setOrigin(highScoreTitle.getLocalBounds().width / 2.0f, 0);
    highScoreTitle.setPosition(600, 410);
    window.draw(highScoreTitle);

    Text highScore;
    highScore.setFont(font);
    highScore.setCharacterSize(32);

    if (scoreManager.getHighScore() == 0) {
        highScore.setFillColor(Color(150, 150, 150));
        highScore.setString("No high score yet");
    }
    else {
        highScore.setFillColor(Theme::ACCENT_POSITIVE);
        highScore.setString(to_string(scoreManager.getHighScore()) + " by " + scoreManager.getHighScorePlayerName());
    }

    highScore.setOrigin(highScore.getLocalBounds().width / 2.0f, 0);
    highScore.setPosition(600, 445);
    window.draw(highScore);

    // Check if this is a new high score
    if (scoreManager.getScore() >= scoreManager.getHighScore() && scoreManager.getHighScore() > 0) {
        Text newHighScore;
        newHighScore.setFont(font);
        newHighScore.setCharacterSize(22);
        newHighScore.setFillColor(Color::Yellow);
        newHighScore.setString(" NEW HIGH SCORE! ");
        newHighScore.setOrigin(newHighScore.getLocalBounds().width / 2.0f, 0);
        newHighScore.setPosition(600, 490);
        window.draw(newHighScore);
    }

    Text leaderboardText;
    leaderboardText.setFont(font);
    leaderboardText.setCharacterSize(24);
    leaderboardText.setFillColor(Color::Cyan);
    leaderboardText.setString(" PRESS SPACE FOR LEADERBOARD ");
    leaderboardText.setOrigin(leaderboardText.getLocalBounds().width / 2.0f, 0);
    leaderboardText.setPosition(600, 590);
    window.draw(leaderboardText);

    Text retryText;
    retryText.setFont(font);
    retryText.setCharacterSize(18);
    retryText.setFillColor(Color(150, 150, 150));
    retryText.setString("Or press ENTER from leaderboard to play again");
    retryText.setOrigin(retryText.getLocalBounds().width / 2.0f, 0);
    retryText.setPosition(600, 690);
    window.draw(retryText);
}

void GameEngine::renderLeaderboard() {
    window.clear(Color(30, 30, 50));

    // Background pattern
    for (int i = 0; i < 10; i++) {
        RectangleShape bg(Vector2f(1200, 80));
        bg.setPosition(0, i * 80);
        bg.setFillColor(Color(30 + (i % 2) * 5, 30 + (i % 2) * 5, 50 + (i % 2) * 5));
        window.draw(bg);
    }

    Text title;
    title.setFont(font);
    title.setCharacterSize(60);
    title.setFillColor(Theme::ACCENT_DANGER);
    title.setString("LEADERBOARD");
    title.setOrigin(title.getLocalBounds().width / 2.0f, title.getLocalBounds().height / 2.0f);
    title.setPosition(600, 60);
    window.draw(title);

    vector<LeaderboardEntry> leaderboard = scoreManager.getLeaderboard();

    if (leaderboard.empty()) {
        Text noData;
        noData.setFont(font);
        noData.setCharacterSize(32);
        noData.setFillColor(Theme::TEXT_MUTED);
        noData.setString("No scores yet! Be the first!");
        noData.setOrigin(noData.getLocalBounds().width / 2.0f, noData.getLocalBounds().height / 2.0f);
        noData.setPosition(600, 400);
        window.draw(noData);
    }
    else {
        // Column headers
        Text rankHeader;
        rankHeader.setFont(font);
        rankHeader.setCharacterSize(20);
        rankHeader.setFillColor(Color(150, 150, 150));
        rankHeader.setString("RANK");
        rankHeader.setPosition(250, 180);
        window.draw(rankHeader);

        Text nameHeader;
        nameHeader.setFont(font);
        nameHeader.setCharacterSize(20);
        nameHeader.setFillColor(Color(150, 150, 150));
        nameHeader.setString("PLAYER");
        nameHeader.setPosition(400, 180);
        window.draw(nameHeader);

        Text scoreHeader;
        scoreHeader.setFont(font);
        scoreHeader.setCharacterSize(20);
        scoreHeader.setFillColor(Color(150, 150, 150));
        scoreHeader.setString("SCORE");
        scoreHeader.setPosition(800, 180);
        window.draw(scoreHeader);
          

        // Leaderboard entries with styling
        for (int i = 0; i < leaderboard.size() && i < 10; i++) {
            float yPos = 250 + i * 60;

            // Background for each entry
            RectangleShape entryBg(Vector2f(800, 50));
            entryBg.setPosition(200, yPos);
            if (i == 0) {
                entryBg.setFillColor(Color(255, 215, 0, 50));  // Gold for 1st
            }
            else if (i == 1) {
                entryBg.setFillColor(Color(192, 192, 192, 50));  // Silver for 2nd
            }
            else if (i == 2) {
                entryBg.setFillColor(Color(205, 127, 50, 50));  // Bronze for 3rd
            }
            else {
                entryBg.setFillColor(Color(60, 60, 80, 50));
            }
            window.draw(entryBg);
            // Rank number
            Text rankText;
            rankText.setFont(font);
            rankText.setCharacterSize(32);
            if (i == 0) {
                rankText.setFillColor(Color(255, 215, 0));  // Gold
                rankText.setString(" " + to_string(i + 1));
            } else if (i == 1) {
                rankText.setFillColor(Color(192, 192, 192));  // Silver
                rankText.setString(" " + to_string(i + 1));
            } else if (i == 2) {
                rankText.setFillColor(Color(205, 127, 50));  // Bronze
                rankText.setString(" " + to_string(i + 1));
            } else {
                rankText.setFillColor(Theme::TEXT_PRIMARY);
                rankText.setString(to_string(i + 1) + ".");
            }
            rankText.setPosition(250, yPos + 5);
            window.draw(rankText);

            // Player name
            Text nameText;
            nameText.setFont(font);
            nameText.setCharacterSize(26);
            nameText.setFillColor(Theme::ACCENT_POSITIVE);
            nameText.setString(leaderboard[i].playerName);
            nameText.setPosition(400, yPos + 8);
            window.draw(nameText);

            // Score
            Text scoreText;
            scoreText.setFont(font);
            scoreText.setCharacterSize(26);
            scoreText.setFillColor(Theme::TEXT_PRIMARY);
            scoreText.setString(to_string(leaderboard[i].score));
            scoreText.setPosition(800, yPos + 8);
            window.draw(scoreText);
        }
    }


    Text instructions;
    instructions.setFont(font);
    instructions.setCharacterSize(20);
    instructions.setFillColor(Color(150, 150, 150));
    instructions.setString("Press ENTER to play again | Press ESC to exit");
    instructions.setOrigin(instructions.getLocalBounds().width / 2.0f, 0);
    instructions.setPosition(600, 750);
    window.draw(instructions);
}

void GameEngine::reset() {
    player.reset();
    trackManager.clearAll();
    scoreManager.reset();
    gameSpeed = BASE_SPEED;
    speedIncreaseTimer = 0.0f;
    backgroundOffset = 0.0f;
    player.resetSlightCollisions();

    for (int i = 0; i < activePowerUpCount; i++) {
        string type = activePowerUpTypes[i];
        if (type == "magnet")
            player.deactivateMagnet();
        else if (type == "jetpack")
            player.deactivateJetpack();
        else if (type == "shield")
            player.deactivateShield();
        else if (type == "doublecoin")
            player.deactivateDoubleCoin();
        else if (type == "scoreboost")
            player.deactivateScoreBoost();
    }

    activePowerUpCount = 0;
    isJetpackMode = false;
    clock.restart();
}

void GameEngine::run() {
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        deltaTime = std::clamp<float>(deltaTime, 0.0f, 0.1f);

        handleInput();
        updateGame(deltaTime);

        window.clear(Theme::BG_DARK);

        if (currentState == START_MENU) {
            renderStartMenu();
        }
        else if (currentState == NAME_ENTRY) {
            renderNameEntry();
        }
        else if (currentState == PLAYING) {
            renderGame();
        }
        else if (currentState == PAUSED) {
            renderGame();

            RectangleShape pauseOverlay(Vector2f(1200, 800));
            pauseOverlay.setFillColor(Color(0, 0, 0, 150));
            window.draw(pauseOverlay);

            Text pausedText;
            pausedText.setFont(font);
            pausedText.setCharacterSize(72);
            pausedText.setFillColor(Theme::ACCENT_DANGER);
            pausedText.setString("PAUSED");
            pausedText.setOrigin(pausedText.getLocalBounds().width / 2.0f, pausedText.getLocalBounds().height / 2.0f);
            pausedText.setPosition(600, 300);
            window.draw(pausedText);

            Text resumeHint;
            resumeHint.setFont(font);
            resumeHint.setCharacterSize(24);
            resumeHint.setFillColor(Theme::TEXT_MUTED);
            resumeHint.setString("Press P or ESC to Resume");
            resumeHint.setOrigin(resumeHint.getLocalBounds().width / 2.0f, resumeHint.getLocalBounds().height / 2.0f);
            resumeHint.setPosition(600, 400);
            window.draw(resumeHint);
        }
        else if (currentState == GAME_OVER) {
            renderGameOver();
        }
        else if (currentState == LEADERBOARD) {
            renderLeaderboard();
        }

        window.display();
    }
}