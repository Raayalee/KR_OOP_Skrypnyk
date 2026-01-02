# Python Frontend для гри "Так-Тікль"

## Вимоги

- Python 3.7+
- Tkinter (зазвичай встановлений разом з Python)

## Запуск

```bash
cd frontend_python
python main.py
```

## Конфігурація

У файлі `config.py` вказано шлях до backend.exe:

```python
BACKEND_PATH = "../backend_cpp/build/Debug/backend.exe"
```

Змініть цей шлях відповідно до розташування зібраного backend.

## Структура проекту

```
frontend_python/
├── main.py              # Точка входу
├── config.py            # Конфігурація (шлях до backend)
├── engine_client.py     # Клієнт для зв'язку з C++
└── game_gui.py          # GUI на Tkinter
```

## Використання

1. Натисніть "New Game" для початку нової гри
2. Клікніть на фішку, щоб побачити можливі ходи (підсвітяться зеленим)
3. Клікніть на зелену клітинку, щоб зробити хід
4. Гра закінчується, коли хтось вишикує 3 фішки в ряд
