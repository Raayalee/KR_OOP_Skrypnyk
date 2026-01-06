#pragma once
#include "GameState.h"
#include "Move.h"
#include <string>

class MoveValidator {
public:
    // Перевірити, чи хід валідний
    // Повертає true, якщо хід можливий, інакше false
    // errorMsg заповнюється у випадку помилки
    bool validate(const GameState& state, const Move& move, std::string& errorMsg) const;
};
