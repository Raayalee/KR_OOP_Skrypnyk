#include "CommandProcessor.h"
#include <iostream>
#include <algorithm>

CommandProcessor::CommandProcessor() {
}

std::string CommandProcessor::serializeState(const GameState& state) const {
    std::stringstream ss;
    const Board& board = state.getBoard();
    
    // Початок state
    ss << "\"state\":{";
    
    // Board
    ss << "\"board\":[";
    for (int y = 0; y < 4; y++) {
        ss << "[";
        for (int x = 0; x < 4; x++) {
            ss << "\"" << cellToChar(board.getCell(x, y)) << "\"";
            if (x < 3) ss << ",";
        }
        ss << "]";
        if (y < 3) ss << ",";
    }
    ss << "],";
    
    // Turn
    ss << "\"turn\":\"" << (state.getCurrentPlayer() == Player::White ? "W" : "B") << "\",";
    
    // Winner
    ss << "\"winner\":";
    if (state.getHasWinner()) {
        ss << "\"" << (state.getWinner() == Player::White ? "W" : "B") << "\"";
    } else {
        ss << "null";
    }
    
    ss << "}";
    
    return ss.str();
}

std::string CommandProcessor::extractCommand(const std::string& json) const {
    // Простий парсинг "cmd":"..."
    size_t pos = json.find("\"cmd\"");
    if (pos == std::string::npos) return "";
    
    pos = json.find("\"", pos + 5);
    if (pos == std::string::npos) return "";
    
    size_t end = json.find("\"", pos + 1);
    if (end == std::string::npos) return "";
    
    return json.substr(pos + 1, end - pos - 1);
}

int CommandProcessor::extractInt(const std::string& json, const std::string& key) const {
    // Простий парсинг "key":value
    size_t pos = json.find("\"" + key + "\"");
    if (pos == std::string::npos) return -1;
    
    pos = json.find(":", pos);
    if (pos == std::string::npos) return -1;
    
    // Пропустити пробіли
    pos++;
    while (pos < json.length() && (json[pos] == ' ' || json[pos] == '\t')) pos++;
    
    return std::stoi(json.substr(pos));
}

std::string CommandProcessor::processCommand(const std::string& jsonCommand) {
    std::stringstream response;
    
    std::string cmd = extractCommand(jsonCommand);
    
    if (cmd == "new_game") {
        engine.newGame();
        response << "{\"ok\":true," << serializeState(engine.getState()) << "}";
        
    } else if (cmd == "get_state") {
        response << "{\"ok\":true," << serializeState(engine.getState()) << "}";
        
    } else if (cmd == "legal_moves") {
        // Отримати позицію з "pos":{"x":...,"y":...}
        size_t posStart = jsonCommand.find("\"pos\"");
        int x = -1;
        int y = -1;
        
        if (posStart != std::string::npos) {
            std::string posPart = jsonCommand.substr(posStart);
            x = extractInt(posPart, "x");
            y = extractInt(posPart, "y");
        }
        
        if (x < 0 || y < 0) {
            response << "{\"ok\":false,\"error\":\"Invalid position\"," 
                    << serializeState(engine.getState()) << "}";
        } else {
            Position pos(x, y);
            std::vector<Position> moves = engine.getLegalMoves(pos);
            
            response << "{\"ok\":true,\"moves\":[";
            for (size_t i = 0; i < moves.size(); i++) {
                response << "{\"x\":" << moves[i].x << ",\"y\":" << moves[i].y << "}";
                if (i < moves.size() - 1) response << ",";
            }
            response << "]," << serializeState(engine.getState()) << "}";
        }
        
    } else if (cmd == "move") {
        // Отримати from та to
        // Шукаємо "from":{"x":...,"y":...}
        size_t fromPos = jsonCommand.find("\"from\"");
        size_t toPos = jsonCommand.find("\"to\"");
        
        if (fromPos == std::string::npos || toPos == std::string::npos) {
            response << "{\"ok\":false,\"error\":\"Invalid move format\"," 
                    << serializeState(engine.getState()) << "}";
        } else {
            // Витягнути координати from
            std::string fromPart = jsonCommand.substr(fromPos, toPos - fromPos);
            int fx = extractInt(fromPart, "x");
            int fy = extractInt(fromPart, "y");
            
            // Витягнути координати to
            std::string toPart = jsonCommand.substr(toPos);
            int tx = extractInt(toPart, "x");
            int ty = extractInt(toPart, "y");
            
            if (fx < 0 || fy < 0 || tx < 0 || ty < 0) {
                response << "{\"ok\":false,\"error\":\"Invalid coordinates\"," 
                        << serializeState(engine.getState()) << "}";
            } else {
                Move move(fx, fy, tx, ty);
                std::string errorMsg;
                
                if (engine.applyMove(move, errorMsg)) {
                    response << "{\"ok\":true," << serializeState(engine.getState()) << "}";
                } else {
                    // Екранувати лапки в повідомленні про помилку
                    std::string escapedError = errorMsg;
                    size_t pos = 0;
                    while ((pos = escapedError.find("\"", pos)) != std::string::npos) {
                        escapedError.replace(pos, 1, "\\\"");
                        pos += 2;
                    }
                    response << "{\"ok\":false,\"error\":\"" << escapedError << "\"," 
                            << serializeState(engine.getState()) << "}";
                }
            }
        }
        
    } else if (cmd == "save_game") {
        // Зберегти гру
        std::string saveData = engine.saveGame();
        response << "{\"ok\":true,\"save_data\":\"" << saveData << "\"," 
                << serializeState(engine.getState()) << "}";
        
    } else if (cmd == "load_game") {
        // Завантажити гру
        // Витягнути save_data
        size_t dataPos = jsonCommand.find("\"save_data\"");
        if (dataPos == std::string::npos) {
            response << "{\"ok\":false,\"error\":\"Missing save_data\"," 
                    << serializeState(engine.getState()) << "}";
        } else {
            size_t valueStart = jsonCommand.find("\"", dataPos + 11);
            size_t valueEnd = jsonCommand.find("\"", valueStart + 1);
            
            if (valueStart == std::string::npos || valueEnd == std::string::npos) {
                response << "{\"ok\":false,\"error\":\"Invalid save_data format\"," 
                        << serializeState(engine.getState()) << "}";
            } else {
                std::string saveData = jsonCommand.substr(valueStart + 1, valueEnd - valueStart - 1);
                std::string errorMsg;
                
                if (engine.loadGame(saveData, errorMsg)) {
                    response << "{\"ok\":true," << serializeState(engine.getState()) << "}";
                } else {
                    response << "{\"ok\":false,\"error\":\"" << errorMsg << "\"," 
                            << serializeState(engine.getState()) << "}";
                }
            }
        }
        
    } else if (cmd == "enable_ai") {
        // Увімкнути AI
        // Витягнути player (optional, default Black)
        std::string playerStr = "B";
        size_t playerPos = jsonCommand.find("\"player\"");
        if (playerPos != std::string::npos) {
            size_t valueStart = jsonCommand.find("\"", playerPos + 8);
            size_t valueEnd = jsonCommand.find("\"", valueStart + 1);
            if (valueStart != std::string::npos && valueEnd != std::string::npos) {
                playerStr = jsonCommand.substr(valueStart + 1, valueEnd - valueStart - 1);
            }
        }
        
        // Витягнути difficulty (optional, default 2)
        int difficulty = 2;
        size_t diffPos = jsonCommand.find("\"difficulty\"");
        if (diffPos != std::string::npos) {
            difficulty = extractInt(jsonCommand.substr(diffPos), "difficulty");
            if (difficulty < 1 || difficulty > 3) difficulty = 2;
        }
        
        Player aiPlayer = (playerStr == "W") ? Player::White : Player::Black;
        engine.enableAI(aiPlayer, difficulty);
        response << "{\"ok\":true,\"ai_enabled\":true,\"ai_player\":\"" << playerStr << "\"," 
                << serializeState(engine.getState()) << "}";
        
    } else if (cmd == "disable_ai") {
        // Вимкнути AI
        engine.disableAI();
        response << "{\"ok\":true,\"ai_enabled\":false," 
                << serializeState(engine.getState()) << "}";
        
    } else if (cmd == "get_ai_move") {
        // Отримати хід від AI
        if (!engine.isAIEnabled()) {
            response << "{\"ok\":false,\"error\":\"AI is not enabled\"," 
                    << serializeState(engine.getState()) << "}";
        } else {
            Move aiMove = engine.getAIMove();
            response << "{\"ok\":true,\"move\":{\"from\":{\"x\":" << aiMove.from.x 
                    << ",\"y\":" << aiMove.from.y << "},\"to\":{\"x\":" << aiMove.to.x 
                    << ",\"y\":" << aiMove.to.y << "}}," 
                    << serializeState(engine.getState()) << "}";
        }
        
    } else {
        response << "{\"ok\":false,\"error\":\"Unknown command\"," 
                << serializeState(engine.getState()) << "}";
    }
    
    return response.str();
}
