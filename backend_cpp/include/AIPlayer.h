#pragma once
#include "GameState.h"
#include "MoveValidator.h"
#include "WinChecker.h"
#include "Move.h"
#include <vector>
#include <limits>
#include <random>
#include <ctime>

class AIPlayer {
private:
    WinChecker winChecker;
    MoveValidator moveValidator;
    int maxDepth;
    Player aiPlayer;
    int difficultyLevel;  // 1=easy, 2=medium, 3=hard
    std::mt19937 rng;     // Генератор випадкових чисел
    
    // Допоміжні методи
    std::vector<Move> getAllLegalMoves(const GameState& state) const;
    int evaluatePosition(const GameState& state) const;
    int minimax(GameState& state, int depth, int alpha, int beta, bool isMaximizing);
    void applyMoveInternal(GameState& state, const Move& move);
    void undoMoveInternal(GameState& state, const Move& move, Cell fromCell, Cell toCell, Player prevPlayer);
    
public:
    AIPlayer(Player player = Player::Black, int depth = 4);
    
    // Знайти найкращий хід для AI
    Move findBestMove(GameState& state);
    
    // Встановити глибину пошуку та рівень складності
    void setDepth(int depth) { maxDepth = depth; }
    void setDifficulty(int level) { difficultyLevel = level; }
    void setPlayer(Player player) { aiPlayer = player; }
};
