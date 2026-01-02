#include "AIPlayer.h"
#include <algorithm>

AIPlayer::AIPlayer(Player player, int depth) 
    : aiPlayer(player), maxDepth(depth), difficultyLevel(2), rng(std::time(nullptr)) {
}

std::vector<Move> AIPlayer::getAllLegalMoves(const GameState& state) const {
    std::vector<Move> allMoves;
    const Board& board = state.getBoard();
    Player currentPlayer = state.getCurrentPlayer();
    
    // Перебрати всі клітинки
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            Position from(x, y);
            Cell cell = board.getCell(x, y);
            
            // Якщо це фішка поточного гравця
            if ((currentPlayer == Player::White && cell == Cell::White) ||
                (currentPlayer == Player::Black && cell == Cell::Black)) {
                
                // Перевірити 4 сусідні клітинки (простіший і швидший спосіб)
                int dx[] = {-1, 1, 0, 0};
                int dy[] = {0, 0, -1, 1};
                
                for (int i = 0; i < 4; i++) {
                    int tx = x + dx[i];
                    int ty = y + dy[i];
                    
                    // Перевірити межі та чи клітинка порожня
                    if (tx >= 0 && tx < 4 && ty >= 0 && ty < 4 && 
                        board.getCell(tx, ty) == Cell::Empty) {
                        Position to(tx, ty);
                        Move move(from, to);
                        allMoves.push_back(move);
                    }
                }
            }
        }
    }
    
    return allMoves;
}

int AIPlayer::evaluatePosition(const GameState& state) const {
    // Якщо є переможець - максимальна оцінка
    if (state.getHasWinner()) {
        if (state.getWinner() == aiPlayer) {
            return 10000; // AI виграв
        } else {
            return -10000; // Противник виграв
        }
    }
    
    // Оцінка позиції за кількістю фішок та можливостями
    const Board& board = state.getBoard();
    int score = 0;
    
    // Підрахувати фішки
    int aiPieces = 0;
    int opponentPieces = 0;
    Player opponent = oppositePlayer(aiPlayer);
    
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            Cell cell = board.getCell(x, y);
            if ((aiPlayer == Player::White && cell == Cell::White) ||
                (aiPlayer == Player::Black && cell == Cell::Black)) {
                aiPieces++;
            } else if ((opponent == Player::White && cell == Cell::White) ||
                      (opponent == Player::Black && cell == Cell::Black)) {
                opponentPieces++;
            }
        }
    }
    
    // Оцінка за кількістю фішок
    score += (aiPieces - opponentPieces) * 10;
    
    // Оцінка за мобільністю (кількість можливих ходів)
    std::vector<Move> aiMoves = getAllLegalMoves(state);
    score += aiMoves.size() * 2;
    
    // Бонус за центральні позиції
    for (int y = 1; y <= 2; y++) {
        for (int x = 1; x <= 2; x++) {
            Cell cell = board.getCell(x, y);
            if ((aiPlayer == Player::White && cell == Cell::White) ||
                (aiPlayer == Player::Black && cell == Cell::Black)) {
                score += 5;
            } else if ((opponent == Player::White && cell == Cell::White) ||
                      (opponent == Player::Black && cell == Cell::Black)) {
                score -= 5;
            }
        }
    }
    
    return score;
}

void AIPlayer::applyMoveInternal(GameState& state, const Move& move) {
    Board& board = state.getBoard();
    Cell fromCell = board.getCell(move.from.x, move.from.y);
    
    // Виконати хід
    board.setCell(move.to.x, move.to.y, fromCell);
    board.setCell(move.from.x, move.from.y, Cell::Empty);
    
    // Перевірити на перемогу
    Cell winner = winChecker.checkWinner(board);
    if (winner != Cell::Empty) {
        state.setWinner(state.getCurrentPlayer());
    } else {
        // Змінити гравця
        state.switchPlayer();
    }
}

void AIPlayer::undoMoveInternal(GameState& state, const Move& move, Cell fromCell, Cell toCell, Player prevPlayer) {
    Board& board = state.getBoard();
    
    // Відмінити хід
    board.setCell(move.from.x, move.from.y, fromCell);
    board.setCell(move.to.x, move.to.y, toCell);
    
    // Відновити стан
    GameState& mutableState = const_cast<GameState&>(state);
    mutableState = GameState(); // Скинути переможця
    mutableState.getBoard() = board;
    
    // Встановити попереднього гравця (хитрість - змінити двічі)
    if (mutableState.getCurrentPlayer() != prevPlayer) {
        mutableState.switchPlayer();
    }
}

int AIPlayer::minimax(GameState& state, int depth, int alpha, int beta, bool isMaximizing) {
    // Базовий випадок
    if (depth == 0 || state.getHasWinner()) {
        return evaluatePosition(state);
    }
    
    std::vector<Move> moves = getAllLegalMoves(state);
    
    // Якщо немає ходів - нічия або програш
    if (moves.empty()) {
        return 0;
    }
    
    if (isMaximizing) {
        int maxEval = std::numeric_limits<int>::min();
        
        for (const Move& move : moves) {
            // Зберегти стан
            Board savedBoard = state.getBoard();
            bool savedHasWinner = state.getHasWinner();
            Player savedWinner = state.getWinner();
            Player savedPlayer = state.getCurrentPlayer();
            Cell fromCell = savedBoard.getCell(move.from.x, move.from.y);
            Cell toCell = savedBoard.getCell(move.to.x, move.to.y);
            
            // Застосувати хід
            applyMoveInternal(state, move);
            
            // Рекурсивний виклик
            int eval = minimax(state, depth - 1, alpha, beta, false);
            
            // Відновити стан
            state.getBoard() = savedBoard;
            GameState tempState;
            tempState.getBoard() = savedBoard;
            if (savedHasWinner) {
                tempState.setWinner(savedWinner);
            }
            if (tempState.getCurrentPlayer() != savedPlayer) {
                tempState.switchPlayer();
            }
            state = tempState;
            
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            
            if (beta <= alpha) {
                break; // Альфа-бета відсікання
            }
        }
        
        return maxEval;
    } else {
        int minEval = std::numeric_limits<int>::max();
        
        for (const Move& move : moves) {
            // Зберегти стан
            Board savedBoard = state.getBoard();
            bool savedHasWinner = state.getHasWinner();
            Player savedWinner = state.getWinner();
            Player savedPlayer = state.getCurrentPlayer();
            Cell fromCell = savedBoard.getCell(move.from.x, move.from.y);
            Cell toCell = savedBoard.getCell(move.to.x, move.to.y);
            
            // Застосувати хід
            applyMoveInternal(state, move);
            
            // Рекурсивний виклик
            int eval = minimax(state, depth - 1, alpha, beta, true);
            
            // Відновити стан
            state.getBoard() = savedBoard;
            GameState tempState;
            tempState.getBoard() = savedBoard;
            if (savedHasWinner) {
                tempState.setWinner(savedWinner);
            }
            if (tempState.getCurrentPlayer() != savedPlayer) {
                tempState.switchPlayer();
            }
            state = tempState;
            
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            
            if (beta <= alpha) {
                break; // Альфа-бета відсікання
            }
        }
        
        return minEval;
    }
}

Move AIPlayer::findBestMove(GameState& state) {
    std::vector<Move> moves = getAllLegalMoves(state);
    
    if (moves.empty()) {
        return Move(Position(0, 0), Position(0, 0)); // Помилка - немає ходів
    }
    
    // Легкий рівень - випадковий хід з невеликим шансом на хороший хід
    if (difficultyLevel == 1) {
        // 70% шанс на повністю випадковий хід
        std::uniform_int_distribution<int> chanceDist(1, 100);
        if (chanceDist(rng) <= 70) {
            std::uniform_int_distribution<int> moveDist(0, moves.size() - 1);
            return moves[moveDist(rng)];
        }
        // 30% шанс - обрати середній хід (не найкращий і не найгірший)
        maxDepth = 1;
    }
    
    // Середній рівень - іноді робить помилки
    if (difficultyLevel == 2) {
        // 30% шанс на випадковий хід
        std::uniform_int_distribution<int> chanceDist(1, 100);
        if (chanceDist(rng) <= 30) {
            std::uniform_int_distribution<int> moveDist(0, moves.size() - 1);
            return moves[moveDist(rng)];
        }
        maxDepth = 2;
    }
    
    // Важкий рівень - грає оптимально
    if (difficultyLevel == 3) {
        maxDepth = 4;
    }
    
    Move bestMove = moves[0];
    int bestValue = std::numeric_limits<int>::min();
    bool isMaximizing = (state.getCurrentPlayer() == aiPlayer);
    
    // Зберігаємо всі ходи з їх оцінками для можливого вибору неоптимального
    std::vector<std::pair<Move, int>> moveValues;
    
    for (const Move& move : moves) {
        // Зберегти стан
        Board savedBoard = state.getBoard();
        bool savedHasWinner = state.getHasWinner();
        Player savedWinner = state.getWinner();
        Player savedPlayer = state.getCurrentPlayer();
        
        // Застосувати хід
        applyMoveInternal(state, move);
        
        // Оцінити позицію
        int moveValue = minimax(state, maxDepth - 1, 
                               std::numeric_limits<int>::min(), 
                               std::numeric_limits<int>::max(), 
                               !isMaximizing);
        
        // Відновити стан
        state.getBoard() = savedBoard;
        GameState tempState;
        tempState.getBoard() = savedBoard;
        if (savedHasWinner) {
            tempState.setWinner(savedWinner);
        }
        if (tempState.getCurrentPlayer() != savedPlayer) {
            tempState.switchPlayer();
        }
        state = tempState;
        
        moveValues.push_back({move, moveValue});
        
        // Оновити найкращий хід
        if (moveValue > bestValue) {
            bestValue = moveValue;
            bestMove = move;
        }
    }
    
    // Для легкого та середнього рівня - іноді обираємо не найкращий хід
    if (difficultyLevel <= 2 && moveValues.size() > 1) {
        // Сортуємо по оцінці
        std::sort(moveValues.begin(), moveValues.end(), 
                  [](const auto& a, const auto& b) { return a.second > b.second; });
        
        // Легкий рівень - обираємо з нижньої половини ходів
        if (difficultyLevel == 1) {
            size_t startIdx = moveValues.size() / 2;
            if (startIdx < moveValues.size()) {
                std::uniform_int_distribution<size_t> dist(startIdx, moveValues.size() - 1);
                return moveValues[dist(rng)].first;
            }
        }
        // Середній рівень - обираємо з верхньої 2/3 ходів
        else if (difficultyLevel == 2) {
            size_t endIdx = (moveValues.size() * 2) / 3;
            if (endIdx == 0) endIdx = 1;
            std::uniform_int_distribution<size_t> dist(0, endIdx - 1);
            return moveValues[dist(rng)].first;
        }
    }
    
    return bestMove;
}
