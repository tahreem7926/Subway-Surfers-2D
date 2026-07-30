#include "ScoreManager.h"
#include <fstream>
#include <string>
#include <iostream>

using namespace std;

ScoreManager::ScoreManager() {
    currentScore = 0;
    coinsCollected = 0;
    scoreMultiplier = 1.0f;
    scoreTimer = 0.0f;
    loadHighScore();
    loadLeaderboard();
}
ScoreManager::~ScoreManager() {
    // Ensure the high score is saved one last time when the game ends
    saveHighScore();
}

void ScoreManager::updateScore(float deltaTime) {
    scoreTimer += deltaTime;
    if (scoreTimer >= 1.0f) {
        int addedPoints = static_cast<int>(POINTS_PER_SECOND * scoreMultiplier);
        currentScore += addedPoints;
        cout << "Score updated to: " << currentScore << endl;
        scoreTimer = 0.0f;  
    }
}
void ScoreManager::addCoinScore(bool isDoubleCoin) {
    coinsCollected++;
    if (isDoubleCoin) {
        coinsCollected++;  // Add extra coin when double coin power-up is active
    }
    // Coin collection only updates coin counter, not score
    // Score increases only from time passage
}

void ScoreManager::addBonusScore(int bonus) {
    currentScore += bonus;
}

void ScoreManager::reset() {
    // Reset all game-specific scores to start a new run
    currentScore = 0;
    coinsCollected = 0;
    scoreMultiplier = 1.0f;
    scoreTimer = 0.0f;
}


void ScoreManager::loadHighScore() {
    ifstream file(HIGHSCORE_FILE);
    if (file.is_open()) {
        file >> highScore;
        file.ignore(); 
        getline(file, highScorePlayerName);
        file.close();
        cout << "Loaded high score: " << highScore << " by " << highScorePlayerName << endl;
    }
    else {
        cout << "highscore.txt not found at startup\n";
        highScore = 0;
        highScorePlayerName = "Unknown";
    }
}

void ScoreManager::saveHighScore() {
    // Overwrite the file with the current high score data
    ofstream file(HIGHSCORE_FILE);
    if (file.is_open()) {
        file << highScore << "\n" << highScorePlayerName;
        file.close();
    }
}

void ScoreManager::checkAndUpdateHighScore(const string& playerName) {
    if (currentScore > highScore) {
        highScore = currentScore;
        highScorePlayerName = playerName;
        // Immediately save the new high score
        saveHighScore();
    }
    
    // Always update leaderboard with current score
    updateLeaderboard(currentScore, playerName);
}

void ScoreManager::loadLeaderboard() {
    ifstream file(LEADERBOARD_FILE);
    leaderboard.clear();
    
    if (file.is_open()) {
        int score;
        string name;
        while (file >> score && getline(file, name)) {
            // Remove leading space from name
            if (!name.empty() && name[0] == ' ') {
                name = name.substr(1);
            }
            leaderboard.push_back({score, name});
            if (leaderboard.size() >= LEADERBOARD_SIZE) {
                break;
            }
        }
        file.close();
    }
    
    // Ensure we have at least placeholder entries
    while (leaderboard.size() < LEADERBOARD_SIZE) {
        leaderboard.push_back({0, "---"});
    }
}

void ScoreManager::saveLeaderboard() {
    ofstream file(LEADERBOARD_FILE);
    if (file.is_open()) {
        for (int i = 0; i < leaderboard.size() && i < LEADERBOARD_SIZE; i++) {
            file << leaderboard[i].score << " " << leaderboard[i].playerName << "\n";
        }
        file.close();
    }
}

void ScoreManager::updateLeaderboard(int score, const string& playerName) {
    cout << "Updating leaderboard - Score: " << score << ", Name: " << playerName << endl;
    
    // Find the correct position to insert the score
    int insertPos = -1;
    for (int i = 0; i < leaderboard.size(); i++) {
        if (score > leaderboard[i].score) {
            insertPos = i;
            break;
        }
    }
    
    // If score qualifies for leaderboard
    if (insertPos != -1) {
        leaderboard.insert(leaderboard.begin() + insertPos, {score, playerName});
        // Keep only top 3
        if (leaderboard.size() > LEADERBOARD_SIZE) {
            leaderboard.pop_back();
        }
        cout << "Score inserted at position: " << insertPos << endl;
        saveLeaderboard();
    } else if (leaderboard.size() < LEADERBOARD_SIZE) {
        // If leaderboard not full, add to the end
        leaderboard.push_back({score, playerName});
        cout << "Score added to leaderboard (not full yet)\n";
        saveLeaderboard();
    }
    
    // Print current leaderboard
    cout << "Current leaderboard:\n";
    for (int i = 0; i < leaderboard.size(); i++) {
        cout << i+1 << ". " << leaderboard[i].playerName << " - " << leaderboard[i].score << "\n";
    }
}
