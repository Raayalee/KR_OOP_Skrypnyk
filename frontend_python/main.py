"""
Головний файл для запуску гри "Так-Тікль"
"""
import sys
import os
from engine_client import EngineClient
from game_gui import GameGUI
from config import find_backend


def main():
    # Знайти backend
    backend_path = find_backend()
    
    if backend_path is None:
        print("ERROR: Backend not found!", file=sys.stderr)
        print("Please build the backend first:", file=sys.stderr)
        print("  cd backend_cpp", file=sys.stderr)
        print("  mkdir build && cd build", file=sys.stderr)
        print("  cmake .. && cmake --build .", file=sys.stderr)
        sys.exit(1)
    
    print(f"Using backend: {backend_path}", file=sys.stderr)
    
    try:
        # Створити клієнт для зв'язку з backend
        client = EngineClient(backend_path)
        
        # Створити і запустити GUI
        gui = GameGUI(client)
        gui.run()
        
    except Exception as e:
        print(f"ERROR: {e}", file=sys.stderr)
        import traceback
        traceback.print_exc()
        sys.exit(1)


if __name__ == "__main__":
    main()
