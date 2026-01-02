#pragma once
#include "Board.h"
#include "Position.h"
#include "Types.h"
#include <vector>

// Трійка - три позиції в ряд
struct Triple {
    Position p1, p2, p3;
    Triple(int x1, int y1, int x2, int y2, int x3, int y3)
        : p1(x1, y1), p2(x2, y2), p3(x3, y3) {}
};

class WinChecker {
private:
    std::vector<Triple> allTriples;
    
    void initializeTriples();
    
public:
    WinChecker();
    
    // Перевірити чи є переможець
    // Повертає Cell::White, Cell::Black або Cell::Empty (немає переможця)
    Cell checkWinner(const Board& board) const;
};
