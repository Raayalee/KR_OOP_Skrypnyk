#pragma once
#include <cstdlib>

struct Position {
    int x; // стовпчик (0..3)
    int y; // рядок (0..3)
    
    Position() : x(0), y(0) {}
    Position(int x, int y) : x(x), y(y) {}
    
    // Перевірка, чи координати в межах поля 4×4
    bool isValid() const {
        return x >= 0 && x < 4 && y >= 0 && y < 4;
    }
    
    // Перевірка, чи дві позиції сусідні (відстань 1)
    bool isAdjacentTo(const Position& other) const {
        int dx = std::abs(x - other.x);
        int dy = std::abs(y - other.y);
        return (dx == 1 && dy == 0) || (dx == 0 && dy == 1);
    }
    
    // Оператори порівняння
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
    
    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};
