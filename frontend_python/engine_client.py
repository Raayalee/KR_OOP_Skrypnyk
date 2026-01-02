"""
Клієнт для комунікації з C++ backend через stdin/stdout
"""
import subprocess
import json
import sys


class EngineClient:
    def __init__(self, backend_path):
        """
        Запустити backend процес
        
        Args:
            backend_path: Шлях до backend.exe
        """
        self.process = None
        self.backend_path = backend_path
        self._start_process()
    
    def _start_process(self):
        """Запустити backend процес"""
        try:
            self.process = subprocess.Popen(
                [self.backend_path],
                stdin=subprocess.PIPE,
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                text=True,
                bufsize=1
            )
            print(f"Backend started: {self.backend_path}", file=sys.stderr)
        except Exception as e:
            print(f"ERROR: Failed to start backend: {e}", file=sys.stderr)
            raise
    
    def send_command(self, cmd_dict):
        """
        Надіслати команду в backend і отримати відповідь
        
        Args:
            cmd_dict: Словник з командою (буде серіалізовано в JSON)
            
        Returns:
            dict: Відповідь від backend (розпарсений JSON)
        """
        if not self.process or self.process.poll() is not None:
            raise RuntimeError("Backend process is not running")
        
        # Серіалізувати команду в JSON
        cmd_json = json.dumps(cmd_dict)
        
        # Надіслати команду
        print(f"Sending: {cmd_json}", file=sys.stderr)
        self.process.stdin.write(cmd_json + "\n")
        self.process.stdin.flush()
        
        # Прочитати відповідь
        response_line = self.process.stdout.readline()
        if not response_line:
            raise RuntimeError("Backend returned empty response")
        
        print(f"Received: {response_line.strip()}", file=sys.stderr)
        
        # Розпарсити JSON
        try:
            response = json.loads(response_line)
            return response
        except json.JSONDecodeError as e:
            print(f"ERROR: Failed to parse JSON: {e}", file=sys.stderr)
            print(f"Response was: {response_line}", file=sys.stderr)
            raise
    
    def new_game(self):
        """Почати нову гру"""
        return self.send_command({"cmd": "new_game"})
    
    def get_state(self):
        """Отримати поточний стан гри"""
        return self.send_command({"cmd": "get_state"})
    
    def get_legal_moves(self, x, y):
        """Отримати дозволені ходи для фішки на позиції (x, y)"""
        return self.send_command({
            "cmd": "legal_moves",
            "pos": {"x": x, "y": y}
        })
    
    def make_move(self, from_x, from_y, to_x, to_y):
        """Зробити хід"""
        return self.send_command({
            "cmd": "move",
            "from": {"x": from_x, "y": from_y},
            "to": {"x": to_x, "y": to_y}
        })
    
    def save_game(self):
        """Зберегти гру"""
        return self.send_command({"cmd": "save_game"})
    
    def load_game(self, save_data):
        """Завантажити гру"""
        return self.send_command({
            "cmd": "load_game",
            "save_data": save_data
        })
    
    def enable_ai(self, player="B", difficulty=2):
        """Увімкнути AI (W або B) з рівнем складності (1-легкий, 2-середній, 3-важкий)"""
        return self.send_command({
            "cmd": "enable_ai",
            "player": player,
            "difficulty": difficulty
        })
    
    def disable_ai(self):
        """Вимкнути AI"""
        return self.send_command({"cmd": "disable_ai"})
    
    def get_ai_move(self):
        """Отримати хід від AI"""
        return self.send_command({"cmd": "get_ai_move"})
    
    def close(self):
        """Закрити backend процес"""
        if self.process:
            self.process.stdin.close()
            self.process.terminate()
            self.process.wait(timeout=5)
            print("Backend closed", file=sys.stderr)
