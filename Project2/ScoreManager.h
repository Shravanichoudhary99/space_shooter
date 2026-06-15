#pragma once
#include <string>
#include <fstream>   // FILE HANDLING

class Game;  // Forward declaration

// ENCAPSULATION: Score data is private, only Game can access via friend
class ScoreManager {
private:
    int currentScore;
    int highScore;
    const std::string filename = "highscore.txt";  // CONSTANT VARIABLE

    // FILE HANDLING: Load high score from file
    void loadHighScore() {
        std::ifstream file(filename);
        if (file.is_open()) {
            file >> highScore;
            file.close();
        }
        else {
            highScore = 0;
        }
    }

    // FILE HANDLING: Save high score to file
    void saveHighScore() {
        std::ofstream file(filename);
        if (file.is_open()) {
            file << highScore;
            file.close();
        }
    }

public:
    // FRIEND CLASS: Game class can access private members directly
    friend class Game;

    // CONSTRUCTOR
    ScoreManager() : currentScore(0), highScore(0) {
        loadHighScore();
    }

    // DESTRUCTOR
    ~ScoreManager() {
        saveHighScore();
    }

    void addPoints(int pts) {
        currentScore += pts;
        if (currentScore > highScore)
            highScore = currentScore;
    }

    void reset() {
        currentScore = 0;
    }

    int getScore() const { return currentScore; }
    int getHighScore() const { return highScore; }
};



