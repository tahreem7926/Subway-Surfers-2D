#ifndef GAMEENGINE_H
#define GAMEENGINE_H
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Player.h"
#include "TrackManager.h"
#include "ScoreManager.h"
#include "Button.h"
#include "UIUtils.h"

using namespace sf;
using namespace std;

enum GameState {
    START_MENU,
    NAME_ENTRY,
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER,
    LEADERBOARD
};
class GameEngine {
private:
    SoundBuffer musicBuffer;
    Sound backgroundMusic;
    RenderWindow window;
    GameState currentState;
    Clock clock;
    Font font;
    Texture backgroundTexture;
    Texture playerTexture;
    Texture trainTexture;
    Texture barrierTexture;
    Texture coneTexture;
    Texture fenceTexture;
    Texture obstacleTexture;
    Texture coinTexture;
    Texture magnetTexture;
    Texture jetpackTexture;
    Texture shieldTexture;
    Texture doubleCoinTexture;
    Texture scoreBoosterTexture;
    Texture jackTexture;
    Texture skyTexture;
    Texture titleTexture;
    Texture startButtonTexture;
    Texture trackTexture;
    Sprite backgroundSprite;
    Sprite titleSprite;
    Sprite startButtonSprite;
    Sprite skyBackground;
    Text scoreText;
    Text coinText;
    Text gameOverText;
    Text menuText;
    Text startMenuTitle;
    Text startMenuPlay;
    Text startMenuExit;
    Text menuLeaderboard;
    Text nameEntryPrompt;
    Text nameEntryInput;
    Player player;
    TrackManager trackManager;
    ScoreManager scoreManager;
    float gameSpeed;
    float speedIncrement;
    float speedIncreaseTimer;
    float backgroundOffset;
    string playerName;
    string activePowerUpTypes[10];
    float activePowerUpTimers[10];
    float activePowerUpDurations[10];
    int activePowerUpCount;
    bool isJetpackMode;
    float menuAnimationTimer;
    float gameOverAnimationTimer;
    const float BASE_SPEED = 2.0f;
    const float MAX_SPEED = 8.0f;
    const float SPEED_INCREASE_INTERVAL = 10.0f;
    void loadResources();
    void handleInput();
    void updateGame(float deltaTime);
    void increaseSpeed(float deltaTime);
    void updatePowerUps(float deltaTime);
    void checkCollisions();
    void checkBoundaryCollision();
    void renderGame();
    void renderStartMenu();
    void renderNameEntry();
    void renderMenu();
    void renderGameOver();
    void renderLeaderboard();
    void reset();
public:
    GameEngine();
    void run();
};
#endif
