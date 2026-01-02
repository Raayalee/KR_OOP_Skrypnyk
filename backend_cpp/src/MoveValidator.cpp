#include "MoveValidator.h"

bool MoveValidator::validate(const GameState& state, const Move& move, std::string& errorMsg) const {
    const Board& board = state.getBoard();
    
    // 1. Перевірка чи координати валідні
    if (!move.from.isValid()) {
        errorMsg = "Invalid 'from' position";
        return false;
    }
    if (!move.to.isValid()) {
        errorMsg = "Invalid 'to' position";
        return false;
    }
    
    // 2. Перевірка чи from і to сусідні
    if (!move.from.isAdjacentTo(move.to)) {
        errorMsg = "Positions are not adjacent";
        return false;
    }
    
    // 3. Перевірка чи from не пустий
    Cell fromCell = board.getCell(move.from);
    if (fromCell == Cell::Empty) {
        errorMsg = "Source cell is empty";
        return false;
    }
    
    // 4. Перевірка чи фішка належить поточному гравцю
    Player currentPlayer = state.getCurrentPlayer();
    Cell expectedCell = playerToCell(currentPlayer);
    if (fromCell != expectedCell) {
        errorMsg = "Piece does not belong to current player";
        return false;
    }
    
    // 5. Перевірка чи to пустий
    if (!board.isEmpty(move.to)) {
        errorMsg = "Target cell is not empty";
        return false;
    }
    
    // Хід валідний
    errorMsg = "";
    return true;
}
