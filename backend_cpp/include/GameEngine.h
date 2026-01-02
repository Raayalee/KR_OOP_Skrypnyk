#pragma once
#include "GameState.h"
#include "WinChecker.h"
#include "MoveValidator.h"
#include "Position.h"
#include "AIPlayer.h"
#include <vector>
#include <string>

class GameEngine {
private:
    GameState state;
    WinChecker winChecker;
    MoveValidator moveValidator;
    AIPlayer aiPlayer;
    bool aiEnabled;
    Player aiPlayerSide;
    
public:
    GameEngine();
    
    // Нова гра
    void newGame();
    
    // Отримати поточний стан
    const GameState& getState() const { return state; }
    GameState& getState() { return state; }
    
    // Отримати список дозволених ходів з певної позиції
    std::vector<Position> getLegalMoves(const Position& from) const;
    
    // Зробити хід
    // Повертає true якщо хід успішний, false - якщо помилка
    bool applyMove(const Move& move, std::string& errorMsg);
    
    // AI функції
    void enableAI(Player player, int difficulty = 2);
    void disableAI();
    void setAIDifficulty(int difficulty);
    bool isAIEnabled() const { return aiEnabled; }
    Player getAIPlayer() const { return aiPlayerSide; }
    Move getAIMove();
    
    // Save/Load
    std::string saveGame() const;
    bool loadGame(const std::string& data, std::string& errorMsg);
};
