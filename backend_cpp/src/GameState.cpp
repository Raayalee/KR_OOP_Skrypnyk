#include "GameState.h"
#include <sstream>

GameState::GameState() {
    reset();
}

void GameState::reset() {
    board.initialize();
    currentPlayer = Player::White;
    hasWinner = false;
    winner = Player::White; // не важливо, поки hasWinner = false
}

void GameState::setWinner(Player p) {
    hasWinner = true;
    winner = p;
}

void GameState::switchPlayer() {
    currentPlayer = oppositePlayer(currentPlayer);
}

std::string GameState::serialize() const {
    std::stringstream ss;
    
    // Формат: board(16 chars)|currentPlayer|hasWinner|winner
    // Board: 16 символів (W, B, .) для кожної клітинки
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            ss << cellToChar(board.getCell(x, y));
        }
    }
    
    ss << "|";
    ss << (currentPlayer == Player::White ? "W" : "B");
    ss << "|";
    ss << (hasWinner ? "1" : "0");
    ss << "|";
    ss << (winner == Player::White ? "W" : "B");
    
    return ss.str();
}

bool GameState::deserialize(const std::string& data) {
    // Перевірити довжину (мінімум 16+1+1+1+1 = 20 символів)
    if (data.length() < 20) {
        return false;
    }
    
    try {
        // Розпарсити board (перші 16 символів)
        int idx = 0;
        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                char c = data[idx++];
                Cell cell;
                if (c == 'W') cell = Cell::White;
                else if (c == 'B') cell = Cell::Black;
                else if (c == '.') cell = Cell::Empty;
                else return false;
                
                board.setCell(x, y, cell);
            }
        }
        
        // Пропустити |
        if (data[idx++] != '|') return false;
        
        // Розпарсити currentPlayer
        char playerChar = data[idx++];
        if (playerChar == 'W') currentPlayer = Player::White;
        else if (playerChar == 'B') currentPlayer = Player::Black;
        else return false;
        
        // Пропустити |
        if (data[idx++] != '|') return false;
        
        // Розпарсити hasWinner
        char hasWinnerChar = data[idx++];
        hasWinner = (hasWinnerChar == '1');
        
        // Пропустити |
        if (data[idx++] != '|') return false;
        
        // Розпарсити winner
        char winnerChar = data[idx++];
        if (winnerChar == 'W') winner = Player::White;
        else if (winnerChar == 'B') winner = Player::Black;
        else return false;
        
        return true;
    } catch (...) {
        return false;
    }
}
