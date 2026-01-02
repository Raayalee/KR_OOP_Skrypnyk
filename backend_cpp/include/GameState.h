#pragma once
#include "Board.h"
#include "Types.h"
#include <string>

class GameState {
private:
    Board board;
    Player currentPlayer;
    bool hasWinner;
    Player winner;
    
public:
    GameState();
    
    // Нова гра
    void reset();
    
    // Геттери
    const Board& getBoard() const { return board; }
    Board& getBoard() { return board; }
    Player getCurrentPlayer() const { return currentPlayer; }
    bool getHasWinner() const { return hasWinner; }
    Player getWinner() const { return winner; }
    
    // Сеттери
    void setWinner(Player p);
    void switchPlayer();
    
    // Серіалізація для Save/Load
    std::string serialize() const;
    bool deserialize(const std::string& data);
};
