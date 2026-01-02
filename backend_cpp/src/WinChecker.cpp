#include "WinChecker.h"

WinChecker::WinChecker() {
    initializeTriples();
}

void WinChecker::initializeTriples() {
    allTriples.clear();
    
    // Горизонтальні трійки (8 штук)
    // Кожен ряд має 2 трійки: (0,1,2) і (1,2,3)
    for (int y = 0; y < 4; y++) {
        allTriples.push_back(Triple(0, y, 1, y, 2, y));
        allTriples.push_back(Triple(1, y, 2, y, 3, y));
    }
    
    // Вертикальні трійки (8 штук)
    // Кожен стовпчик має 2 трійки: (0,1,2) і (1,2,3)
    for (int x = 0; x < 4; x++) {
        allTriples.push_back(Triple(x, 0, x, 1, x, 2));
        allTriples.push_back(Triple(x, 1, x, 2, x, 3));
    }
    
    // Діагональні трійки (8 штук)
    // Головні діагоналі (↘)
    allTriples.push_back(Triple(0, 0, 1, 1, 2, 2)); // верхній лівий
    allTriples.push_back(Triple(1, 1, 2, 2, 3, 3)); // центр-правий нижній
    allTriples.push_back(Triple(1, 0, 2, 1, 3, 2)); // верхній правий край
    allTriples.push_back(Triple(0, 1, 1, 2, 2, 3)); // лівий нижній край
    
    // Побічні діагоналі (↙)
    allTriples.push_back(Triple(2, 0, 1, 1, 0, 2)); // верхній правий
    allTriples.push_back(Triple(3, 0, 2, 1, 1, 2)); // правий верхній край
    allTriples.push_back(Triple(3, 1, 2, 2, 1, 3)); // правий нижній
    allTriples.push_back(Triple(2, 1, 1, 2, 0, 3)); // центр-лівий нижній
}

Cell WinChecker::checkWinner(const Board& board) const {
    for (const Triple& triple : allTriples) {
        Cell c1 = board.getCell(triple.p1);
        Cell c2 = board.getCell(triple.p2);
        Cell c3 = board.getCell(triple.p3);
        
        // Якщо всі три клітинки однакові і не пусті
        if (c1 != Cell::Empty && c1 == c2 && c2 == c3) {
            return c1;
        }
    }
    
    return Cell::Empty; // Переможця немає
}
