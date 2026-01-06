#pragma once
#include "Position.h"

struct Move {
    Position from;
    Position to;
    
    Move() {}
    Move(const Position& from, const Position& to) : from(from), to(to) {}
    Move(int x1, int y1, int x2, int y2) : from(x1, y1), to(x2, y2) {}
    
    // Перевірка, чи хід валідний за координатами
    bool isValid() const {
        return from.isValid() && to.isValid() && from.isAdjacentTo(to);
    }
};
