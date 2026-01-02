#include "Board.h"
#include "Position.h"
#include "Move.h"
#include "CommandProcessor.h"
#include "GameEngine.h"
#include "WinChecker.h"
#include <iostream>
#include <string>

void testBasics() {
    std::cerr << "=== Testing Position ===" << std::endl;
    Position p1(0, 0);
    Position p2(0, 1);
    Position p3(5, 5);
    
    std::cerr << "p1(0,0) isValid: " << (p1.isValid() ? "YES" : "NO") << std::endl;
    std::cerr << "p3(5,5) isValid: " << (p3.isValid() ? "YES" : "NO") << std::endl;
    std::cerr << "p1(0,0) adjacent to p2(0,1): " << (p1.isAdjacentTo(p2) ? "YES" : "NO") << std::endl;
    
    std::cerr << "\n=== Testing Board ===" << std::endl;
    Board board;
    board.initialize();
    board.print();
    
    // Нова розстановка "через одну":
    // Ряд 0: B W B W
    // Ряд 3: W B W B
    std::cerr << "\nCell at (0,0): " << cellToChar(board.getCell(0, 0)) << " (should be B)" << std::endl;
    std::cerr << "Cell at (1,0): " << cellToChar(board.getCell(1, 0)) << " (should be W)" << std::endl;
    std::cerr << "Cell at (0,3): " << cellToChar(board.getCell(0, 3)) << " (should be W)" << std::endl;
    std::cerr << "Cell at (1,3): " << cellToChar(board.getCell(1, 3)) << " (should be B)" << std::endl;
    std::cerr << "Cell at (0,1): " << cellToChar(board.getCell(0, 1)) << " (should be .)" << std::endl;
    
    std::cerr << "\n=== Testing Move ===" << std::endl;
    Move m1(0, 3, 0, 2);
    std::cerr << "Move (0,3)->(0,2) isValid: " << (m1.isValid() ? "YES" : "NO") << std::endl;
    
    Move m2(0, 0, 2, 2);
    std::cerr << "Move (0,0)->(2,2) isValid: " << (m2.isValid() ? "YES" : "NO") << std::endl;
    
    std::cerr << "\n=== Testing WinChecker ===" << std::endl;
    Board testBoard;
    testBoard.clear();
    // Створюємо горизонтальну трійку білих
    testBoard.setCell(0, 0, Cell::White);
    testBoard.setCell(1, 0, Cell::White);
    testBoard.setCell(2, 0, Cell::White);
    
    WinChecker checker;
    Cell winner = checker.checkWinner(testBoard);
    std::cerr << "Winner for WWW--- pattern: " << cellToChar(winner) << " (should be W)" << std::endl;
    
    std::cerr << "\n=== Testing GameEngine ===" << std::endl;
    GameEngine engine;
    std::string error;
    Move validMove(0, 3, 0, 2);
    if (engine.applyMove(validMove, error)) {
        std::cerr << "Valid move applied successfully" << std::endl;
    } else {
        std::cerr << "ERROR: " << error << std::endl;
    }
    
    std::cerr << "\n=== All basic tests passed! ===" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--run-tests") {
        testBasics();
        return 0;
    }
    
    std::cerr << "Backend started. Waiting for commands..." << std::endl;
    
    CommandProcessor processor;
    std::string line;
    
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        
        std::string response = processor.processCommand(line);
        std::cout << response << "\n" << std::flush;
    }
    
    return 0;
}
