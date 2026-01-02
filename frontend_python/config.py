# Конфігурація шляхів
import os

# Директорія де знаходиться цей файл
SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
PROJECT_DIR = os.path.dirname(SCRIPT_DIR)

# Альтернативні шляхи для різних варіантів збірки (абсолютні)
BACKEND_PATHS = [
    os.path.join(PROJECT_DIR, "backend_cpp", "bin", "backend.exe"),
    os.path.join(PROJECT_DIR, "backend_cpp", "build", "Debug", "backend.exe"),
    os.path.join(PROJECT_DIR, "backend_cpp", "build", "Release", "backend.exe"),
    os.path.join(PROJECT_DIR, "backend_cpp", "build", "backend.exe"),
    os.path.join(PROJECT_DIR, "backend_cpp", "out", "build", "x64-Debug", "backend.exe"),
    os.path.join(PROJECT_DIR, "backend_cpp", "out", "build", "x64-Release", "backend.exe"),
]

def find_backend():
    """Знайти backend.exe серед можливих шляхів"""
    for path in BACKEND_PATHS:
        if os.path.exists(path):
            return path
    return None
