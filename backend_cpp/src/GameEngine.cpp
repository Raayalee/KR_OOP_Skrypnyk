#include "GameEngine.h"

GameEngine::GameEngine() : aiEnabled(false), aiPlayerSide(Player::Black) {
    newGame();
}

void GameEngine::newGame() {
    state.reset();
}

std::vector<Position> GameEngine::getLegalMoves(const Position& from) const {
    std::vector<Position> moves;
    
    // Перевірити, чи позиція валідна
    if (!from.isValid()) {
        return moves;
    }
    
    // Перевірити, чи фішка належить поточному гравцю
    Cell fromCell = state.getBoard().getCell(from);
    Cell expectedCell = playerToCell(state.getCurrentPlayer());
    if (fromCell != expectedCell) {
        return moves;
    }
    
    // Перевірити всі 4 сусідні клітинки
    Position neighbors[4] = {
        Position(from.x - 1, from.y),     // ліворуч
        Position(from.x + 1, from.y),     // праворуч
        Position(from.x, from.y - 1),     // вгору
        Position(from.x, from.y + 1)      // вниз
    };
    
    for (int i = 0; i < 4; i++) {
        Position& to = neighbors[i];
        if (to.isValid() && state.getBoard().isEmpty(to)) {
            moves.push_back(to);
        }
    }
    
    return moves;
}

bool GameEngine::applyMove(const Move& move, std::string& errorMsg) {
    // Перевірити, чи гра вже закінчена
    if (state.getHasWinner()) {
        errorMsg = "Game is already finished";
        return false;
    }
    
    // Валідувати хід
    if (!moveValidator.validate(state, move, errorMsg)) {
        return false;
    }
    
    // Виконати хід на дошці
    Cell piece = state.getBoard().getCell(move.from);
    state.getBoard().setCell(move.from, Cell::Empty);
    state.getBoard().setCell(move.to, piece);
    
    // Перевірити перемогу
    Cell winner = winChecker.checkWinner(state.getBoard());
    if (winner != Cell::Empty) {
        state.setWinner(cellToPlayer(winner));
    } else {
        // Якщо переможця немає - змінити гравця
        state.switchPlayer();
    }
    
    return true;
}

// AI функції
void GameEngine::enableAI(Player player, int difficulty) {
    aiEnabled = true;
    aiPlayerSide = player;
    aiPlayer.setPlayer(player);
    setAIDifficulty(difficulty);
}

void GameEngine::setAIDifficulty(int difficulty) {
    // Difficulty: 1 (easy), 2 (medium), 3 (hard)
    aiPlayer.setDifficulty(difficulty);
    
    // Також встановлюємо базову глибину (буде модифікована в AI)
    int depth;
    switch(difficulty) {
        case 1: depth = 1; break;  // Легкий - мінімальна глибина
        case 2: depth = 2; break;  // Середній - середня глибина
        case 3: depth = 4; break;  // Важкий - глибока глибина
        default: depth = 2; break;
    }
    aiPlayer.setDepth(depth);
}

void GameEngine::disableAI() {
    aiEnabled = false;
}

Move GameEngine::getAIMove() {
    return aiPlayer.findBestMove(state);
}

// Save/Load
std::string GameEngine::saveGame() const {
    return state.serialize();
}

bool GameEngine::loadGame(const std::string& data, std::string& errorMsg) {
    GameState newState;
    if (!newState.deserialize(data)) {
        errorMsg = "Invalid save data format";
        return false;
    }
    
    state = newState;
    return true;
}
