# Інструкція по збірці та запуску

## Необхідні інструменти

### Для backend (C++)
- **Варіант 1**: Visual Studio 2019+ (рекомендовано для Windows)
- **Варіант 2**: CMake + компілятор C++ (g++, clang, MSVC)
- **Варіант 3**: MinGW-w64 (g++ для Windows)

### Для frontend (Python)
- Python 3.7+
- Tkinter (зазвичай вже встановлений)

## Збірка backend

### Варіант 1: Visual Studio (найпростіший)

1. Відкрийте Visual Studio
2. File → Open → Folder → виберіть папку `backend_cpp`
3. Visual Studio автоматично визначить CMake проект
4. Build → Build All (або Ctrl+Shift+B)
5. Виконуваний файл буде в `backend_cpp/out/build/x64-Debug/backend.exe`

### Варіант 2: CMake з командного рядка

```bash
cd backend_cpp
mkdir build
cd build
cmake ..
cmake --build .
```

Виконуваний файл: `backend_cpp/build/Debug/backend.exe`

### Варіант 3: Компіляція вручну через g++

```bash
cd backend_cpp
g++ -std=c++17 -Iinclude src/*.cpp -o bin/backend.exe
```

## Тестування backend

Після збірки перевірте backend:

```bash
cd backend_cpp/build/Debug  # або інша папка з backend.exe
./backend.exe --run-tests
```

Ви повинні побачити:
```
=== Testing Position ===
p1(0,0) isValid: YES
p3(5,5) isValid: NO
...
=== All basic tests passed! ===
```

## Запуск гри

### 1. Переконайтесь що backend зібраний

Знайдіть `backend.exe` в одній з папок:
- `backend_cpp/bin/backend.exe`
- `backend_cpp/build/Debug/backend.exe`
- `backend_cpp/out/build/x64-Debug/backend.exe`

### 2. Запустіть frontend

```bash
cd frontend_python
python main.py
```

Python автоматично знайде backend.exe у стандартних місцях.

## Структура файлів після збірки

```
OOP/
├── backend_cpp/
│   ├── build/ або out/build/
│   │   └── Debug/
│   │       └── backend.exe    ← Виконуваний файл
│   ├── include/               ← Заголовкові файли
│   ├── src/                   ← Вихідний код C++
│   └── CMakeLists.txt
├── frontend_python/
│   ├── main.py                ← Запустити звідси
│   ├── config.py
│   ├── engine_client.py
│   └── game_gui.py
└── docs/
    └── TZ.md                  ← Технічне завдання
```

## Можливі проблеми

### Backend не знайдено

Якщо Python пише "Backend not found":
1. Перевірте чи зібраний backend.exe
2. Відредагуйте `frontend_python/config.py` і вкажіть правильний шлях

### Помилка компіляції C++

Переконайтесь що використовуєте C++17:
- Visual Studio: налаштування проекту → C++ Language Standard → C++17
- g++: додайте прапор `-std=c++17`

### Python не знаходить модуль tkinter

Windows:
```bash
python -m pip install tk
```

Linux:
```bash
sudo apt-get install python3-tk
```

## Швидкий тест без GUI

Можна тестувати backend вручну:

```bash
cd backend_cpp/build/Debug
./backend.exe
```

Потім вводити команди:
```json
{"cmd":"new_game"}
{"cmd":"legal_moves","pos":{"x":0,"y":3}}
{"cmd":"move","from":{"x":0,"y":3},"to":{"x":0,"y":2}}
```

Кожна команда має повертати JSON відповідь.
