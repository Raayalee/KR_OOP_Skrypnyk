#pragma once
#include "Types.h"
#include "Position.h"

class Board {
private:
    Cell cells[4][4];
    
public:
    Board();
    
    // Очистити поле
    void clear();
    
    // Ініціалізувати стартову позицію
    // Білі (W) внизу: y=3
    // Чорні (B) вгорі: y=0
    void initialize();
    
    // Отримати вміст клітинки
    Cell getCell(const Position& pos) const;
    Cell getCell(int x, int y) const;
    
    // Встановити вміст клітинки
    void setCell(const Position& pos, Cell cell);
    void setCell(int x, int y, Cell cell);
    
    // Перевірки
    bool isEmpty(const Position& pos) const;
    bool isEmpty(int x, int y) const;
    
    // Конвертація в рядок для відлагодження
    void print() const;
};
