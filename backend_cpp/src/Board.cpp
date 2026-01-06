#include "Board.h"
#include <iostream>

Board::Board() {
    clear();
}

void Board::clear() {
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            cells[y][x] = Cell::Empty;
        }
    }
}

void Board::initialize() {
    clear();
    
    // Розстановка "через одну" на протилежних сторонах
    // Верхній ряд (y = 0): B W B W
    // Нижній ряд (y = 3): W B W B
    
    for (int x = 0; x < 4; x++) {
        if (x % 2 == 0) {
            // Парні позиції (0, 2): вгорі чорна, внизу біла
            cells[0][x] = Cell::Black;
            cells[3][x] = Cell::White;
        } else {
            // Непарні позиції (1, 3): вгорі біла, внизу чорна
            cells[0][x] = Cell::White;
            cells[3][x] = Cell::Black;
        }
    }
}

Cell Board::getCell(const Position& pos) const {
    if (!pos.isValid()) {
        return Cell::Empty; // захист від виходу за межі
    }
    return cells[pos.y][pos.x];
}

Cell Board::getCell(int x, int y) const {
    return getCell(Position(x, y));
}

void Board::setCell(const Position& pos, Cell cell) {
    if (pos.isValid()) {
        cells[pos.y][pos.x] = cell;
    }
}

void Board::setCell(int x, int y, Cell cell) {
    setCell(Position(x, y), cell);
}

bool Board::isEmpty(const Position& pos) const {
    return getCell(pos) == Cell::Empty;
}

bool Board::isEmpty(int x, int y) const {
    return isEmpty(Position(x, y));
}

void Board::print() const {
    std::cerr << "  0 1 2 3\n";
    for (int y = 0; y < 4; y++) {
        std::cerr << y << " ";
        for (int x = 0; x < 4; x++) {
            std::cerr << cellToChar(cells[y][x]) << " ";
        }
        std::cerr << "\n";
    }
}
