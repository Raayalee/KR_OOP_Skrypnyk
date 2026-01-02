#pragma once
#include "GameEngine.h"
#include <string>
#include <sstream>

class CommandProcessor {
private:
    GameEngine engine;
    
    // Серіалізація стану в JSON
    std::string serializeState(const GameState& state) const;
    
    // Парсинг простих JSON команд (без сторонніх бібліотек)
    std::string extractCommand(const std::string& json) const;
    int extractInt(const std::string& json, const std::string& key) const;
    
public:
    CommandProcessor();
    
    // Обробити команду і повернути відповідь у JSON
    std::string processCommand(const std::string& jsonCommand);
};
