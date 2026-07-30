#ifndef SCOREMANAGER_H
#define SCOREMANAGER_H

#include <string>
#include <vector>

using namespace std;

struct LeaderboardEntry {
    int score;
    string playerName;
};

class ScoreManager {
private:
    const string HIGHSCORE_FILE = "highscore.txt";
    const string LEADERBOARD_FILE = "leaderboard.txt";
    const int POINTS_PER_SECOND = 10;  // 10 points per second
    const int POINTS_PER_COIN = 50;
    const int LEADERBOARD_SIZE = 3;

    int currentScore;
    int coinsCollected;
    float scoreMultiplier;
    int highScore;
    string highScorePlayerName;
    float scoreTimer;  // Timer to accumulate time until 1 second
    vector<LeaderboardEntry> leaderboard;

    void loadHighScore();
    void saveHighScore();
    void loadLeaderboard();
    void saveLeaderboard();

public:
    ScoreManager();
    ~ScoreManager();

    void updateScore(float deltaTime);
    void setScoreMultiplier(float multiplier) { scoreMultiplier = multiplier; }
    void addCoinScore(bool isDoubleCoin);
    void addBonusScore(int bonus);
    void checkAndUpdateHighScore(const string& playerName);
    void reset();

    // --- Leaderboard Methods ---
    vector<LeaderboardEntry> getLeaderboard() const { return leaderboard; }
    void updateLeaderboard(int score, const string& playerName);

    // --- Getter Methods ---
    int getScore() const { return currentScore; }
    int getCoinsCollected() const { return coinsCollected; }
    int getHighScore() const { return highScore; }
    string getHighScorePlayerName() const { return highScorePlayerName; }
};

#endif
