# Backend C++ для гри "Так-Тікль"

## Збірка проекту

### Використовуючи CMake
```bash
cd backend_cpp
mkdir build
cd build
cmake ..
cmake --build .
```

### Використовуючи Visual Studio
Відкрийте `backend_cpp` як папку у Visual Studio 2019+ (CMake підтримується автоматично).

## Запуск

```bash
./backend.exe
```

Backend чекає команди у форматі JSON через stdin і видає відповіді через stdout.

## Тестування

```bash
./backend.exe --run-tests
```

## Структура проекту

```
backend_cpp/
├── include/          # Заголовкові файли (.h)
│   ├── Position.h
│   ├── Move.h
│   ├── Board.h
│   ├── GameState.h
│   ├── MoveValidator.h
│   ├── WinChecker.h
│   ├── GameEngine.h
│   └── CommandProcessor.h
├── src/              # Реалізація (.cpp)
│   ├── Position.cpp
│   ├── Board.cpp
│   ├── GameState.cpp
│   ├── MoveValidator.cpp
│   ├── WinChecker.cpp
│   ├── GameEngine.cpp
│   ├── CommandProcessor.cpp
│   └── main.cpp
└── CMakeLists.txt
```
