#pragma once

// Типи клітинок на полі
enum class Cell {
    Empty,  // Порожня клітинка
    White,  // Біла фішка
    Black   // Чорна фішка
};

// Гравці
enum class Player {
    White,
    Black
};

// Допоміжні функції для конвертації
inline Cell playerToCell(Player player) {
    return (player == Player::White) ? Cell::White : Cell::Black;
}

inline Player cellToPlayer(Cell cell) {
    return (cell == Cell::White) ? Player::White : Player::Black;
}

inline Player oppositePlayer(Player player) {
    return (player == Player::White) ? Player::Black : Player::White;
}

inline char cellToChar(Cell cell) {
    switch (cell) {
        case Cell::Empty: return '.';
        case Cell::White: return 'W';
        case Cell::Black: return 'B';
        default: return '?';
    }
}

inline Cell charToCell(char c) {
    switch (c) {
        case 'W': return Cell::White;
        case 'B': return Cell::Black;
        default: return Cell::Empty;
    }
}
