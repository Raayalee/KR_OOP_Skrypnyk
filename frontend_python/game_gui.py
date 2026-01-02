"""
GUI для гри "Так-Тікль" на Tkinter
"""
import tkinter as tk
from tkinter import messagebox, filedialog
import sys
import os


class GameGUI:
    def __init__(self, engine_client):
        """
        Створити GUI
        
        Args:
            engine_client: Екземпляр EngineClient для зв'язку з backend
        """
        self.engine = engine_client
        self.selected_pos = None
        self.legal_moves = []
        self.timer_seconds = 30
        self.timer_id = None
        self.ai_enabled = False
        self.ai_player = "B"
        self.move_history = []  # Історія ходів
        self.move_count = 0  # Лічильник ходів
        self.game_started = False  # Чи гра почалася
        self.game_mode = None  # "1v1" або "ai"
        self.ai_difficulty = 2  # Рівень складності AI (1-легкий, 2-середній, 3-важкий)
        self.player_color = "W"  # Колір гравця при грі з AI
        
        # Створити вікно
        self.root = tk.Tk()
        self.root.title("Так-Тікль")
        self.root.resizable(False, False)
        
        # Верхня панель з інфо та кнопками
        top_frame = tk.Frame(self.root)
        top_frame.pack(pady=10)
        
        self.status_label = tk.Label(top_frame, text="", font=("Arial", 14, "bold"))
        self.status_label.pack(side=tk.LEFT, padx=10)
        
        self.timer_label = tk.Label(top_frame, text="[30]", font=("Arial", 14), fg="blue")
        self.timer_label.pack(side=tk.LEFT, padx=10)
        
        # Кнопки керування
        button_frame = tk.Frame(self.root)
        button_frame.pack(pady=5)
        
        self.new_game_btn = tk.Button(button_frame, text="Почати гру", command=self.start_game, font=("Arial", 12))
        self.new_game_btn.grid(row=0, column=0, padx=5)
        
        self.history_btn = tk.Button(button_frame, text="Зберегти історію", command=self.save_history, font=("Arial", 12), state="disabled")
        self.history_btn.grid(row=0, column=1, padx=5)
        
        self.mode_label = tk.Label(button_frame, text="Режим: не обрано", font=("Arial", 12), fg="blue")
        self.mode_label.grid(row=0, column=2, padx=5)
        
        self.surrender_btn = tk.Button(button_frame, text="Здатися", command=self.surrender, font=("Arial", 12), fg="red")
        self.surrender_btn.grid(row=0, column=3, padx=5)
        
        # Поле гри
        board_frame = tk.Frame(self.root)
        board_frame.pack(pady=10, padx=10)
        
        # Створити кнопки для клітинок
        self.cells = []
        cell_size = 80
        
        for y in range(4):
            row = []
            for x in range(4):
                btn = tk.Button(
                    board_frame,
                    text="",
                    width=8,
                    height=4,
                    font=("Arial", 16, "bold"),
                    command=lambda px=x, py=y: self.on_cell_click(px, py)
                )
                btn.grid(row=y, column=x, padx=2, pady=2)
                row.append(btn)
            self.cells.append(row)
        
        # Показати екран вибору режиму
        self.show_mode_selection()
    
    def show_mode_selection(self):
        """Показати покращене вікно вибору режиму гри"""
        # Створити діалогове вікно
        mode_window = tk.Toplevel(self.root)
        mode_window.title("Налаштування гри")
        mode_window.geometry("450x500")
        mode_window.resizable(False, False)
        
        # Центрувати вікно
        mode_window.update_idletasks()
        x = (mode_window.winfo_screenwidth() // 2) - (450 // 2)
        y = (mode_window.winfo_screenheight() // 2) - (500 // 2)
        mode_window.geometry(f"+{x}+{y}")
        
        # При кліку на вікно - підняти його на передній план
        mode_window.bind('<Button-1>', lambda e: mode_window.lift())
        mode_window.bind('<FocusIn>', lambda e: mode_window.lift())
        
        # Встановити фон
        mode_window.configure(bg="#f0f0f0")
        
        # Заголовок
        title_frame = tk.Frame(mode_window, bg="#2c3e50", height=60)
        title_frame.pack(fill=tk.X)
        title_frame.pack_propagate(False)
        
        title_label = tk.Label(title_frame, text="Налаштування гри Так-Тікль", 
                              font=("Arial", 16, "bold"), fg="white", bg="#2c3e50")
        title_label.pack(expand=True)
        
        # Основний контент
        content_frame = tk.Frame(mode_window, bg="#f0f0f0")
        content_frame.pack(fill=tk.BOTH, expand=True, padx=20, pady=20)
        
        # Вибір режиму
        mode_label = tk.Label(content_frame, text="Оберіть режим гри:", 
                             font=("Arial", 12, "bold"), bg="#f0f0f0")
        mode_label.pack(pady=(0, 10))
        
        mode_var = tk.StringVar(value=self.game_mode if self.game_mode else "1v1")
        
        # Радіо-кнопки для режиму
        radio_frame = tk.Frame(content_frame, bg="#f0f0f0")
        radio_frame.pack(pady=5)
        
        radio_1v1 = tk.Radiobutton(radio_frame, text="Гравець проти Гравця", 
                                   variable=mode_var, value="1v1",
                                   font=("Arial", 11), bg="#f0f0f0", 
                                   activebackground="#f0f0f0")
        radio_1v1.pack(anchor=tk.W, pady=5)
        
        radio_ai = tk.Radiobutton(radio_frame, text="Гравець проти AI", 
                                  variable=mode_var, value="ai",
                                  font=("Arial", 11), bg="#f0f0f0",
                                  activebackground="#f0f0f0")
        radio_ai.pack(anchor=tk.W, pady=5)
        
        # Рамка з налаштуваннями AI (спочатку прихована)
        ai_settings_frame = tk.LabelFrame(content_frame, text="Налаштування AI", 
                                         font=("Arial", 10, "bold"),
                                         bg="#e8f4f8", fg="#2c3e50", 
                                         relief=tk.GROOVE, borderwidth=2)
        
        # Вибір кольору
        color_frame = tk.Frame(ai_settings_frame, bg="#e8f4f8")
        color_frame.pack(pady=10, padx=10, fill=tk.X)
        
        tk.Label(color_frame, text="Ваш колір:", font=("Arial", 10), 
                bg="#e8f4f8").pack(side=tk.LEFT, padx=(0, 10))
        
        color_var = tk.StringVar(value=self.player_color if hasattr(self, 'player_color') else "W")
        
        color_white = tk.Radiobutton(color_frame, text="Білий (перший хід)", 
                                    variable=color_var, value="W",
                                    font=("Arial", 10), bg="#e8f4f8",
                                    activebackground="#e8f4f8")
        color_white.pack(side=tk.LEFT, padx=5)
        
        color_black = tk.Radiobutton(color_frame, text="Чорний", 
                                    variable=color_var, value="B",
                                    font=("Arial", 10), bg="#e8f4f8",
                                    activebackground="#e8f4f8")
        color_black.pack(side=tk.LEFT, padx=5)
        
        # Вибір складності
        difficulty_frame = tk.Frame(ai_settings_frame, bg="#e8f4f8")
        difficulty_frame.pack(pady=10, padx=10, fill=tk.X)
        
        tk.Label(difficulty_frame, text="Складність AI:", font=("Arial", 10), 
                bg="#e8f4f8").pack(anchor=tk.W)
        
        difficulty_var = tk.IntVar(value=self.ai_difficulty if hasattr(self, 'ai_difficulty') else 2)
        
        diff_easy = tk.Radiobutton(difficulty_frame, text="Легкий", 
                                  variable=difficulty_var, value=1,
                                  font=("Arial", 10), bg="#e8f4f8",
                                  activebackground="#e8f4f8")
        diff_easy.pack(anchor=tk.W, padx=20)
        
        diff_medium = tk.Radiobutton(difficulty_frame, text="Середній", 
                                    variable=difficulty_var, value=2,
                                    font=("Arial", 10), bg="#e8f4f8",
                                    activebackground="#e8f4f8")
        diff_medium.pack(anchor=tk.W, padx=20)
        
        diff_hard = tk.Radiobutton(difficulty_frame, text="Важкий", 
                                  variable=difficulty_var, value=3,
                                  font=("Arial", 10), bg="#e8f4f8",
                                  activebackground="#e8f4f8")
        diff_hard.pack(anchor=tk.W, padx=20)
        
        # Функція для показу/приховування налаштувань AI
        def toggle_ai_settings(*args):
            if mode_var.get() == "ai":
                ai_settings_frame.pack(pady=15, padx=10, fill=tk.BOTH)
            else:
                ai_settings_frame.pack_forget()
        
        mode_var.trace('w', toggle_ai_settings)
        # Показати меню AI одразу якщо режим вже був ai
        toggle_ai_settings()
        
        # Нижня панель з кнопками
        button_frame = tk.Frame(mode_window, bg="#f0f0f0")
        button_frame.pack(fill=tk.X, padx=20, pady=(0, 20))
        
        # Кнопка "Правила"
        rules_btn = tk.Button(button_frame, text="Правила гри", 
                             command=self.show_rules,
                             font=("Arial", 10), bg="#95a5a6", fg="white",
                             activebackground="#7f8c8d", relief=tk.FLAT,
                             padx=15, pady=8, cursor="hand2")
        rules_btn.pack(side=tk.LEFT)
        
        # Кнопка "Почати"
        def start_selected_game():
            self.game_mode = mode_var.get()
            if self.game_mode == "ai":
                self.player_color = color_var.get()
                self.ai_difficulty = difficulty_var.get()
            mode_window.destroy()
            self.start_new_game()
        
        start_btn = tk.Button(button_frame, text="Почати гру", 
                             command=start_selected_game,
                             font=("Arial", 11, "bold"), bg="#27ae60", fg="white",
                             activebackground="#229954", relief=tk.FLAT,
                             padx=20, pady=10, cursor="hand2")
        start_btn.pack(side=tk.RIGHT)
    
    def start_game(self):
        """Обробник кнопки 'Почати гру'"""
        # Показати вікно вибору режиму
        self.show_mode_selection()
    
    def show_rules(self):
        """Показати правила гри"""
        rules_window = tk.Toplevel(self.root)
        rules_window.title("Правила гри Так-Тікль")
        rules_window.geometry("650x550")
        rules_window.resizable(False, False)
        
        # Центрувати вікно
        rules_window.update_idletasks()
        x = (rules_window.winfo_screenwidth() // 2) - (650 // 2)
        y = (rules_window.winfo_screenheight() // 2) - (550 // 2)
        rules_window.geometry(f"+{x}+{y}")
        
        # Зробити вікно завжди зверху та додати обробку закриття
        rules_window.attributes('-topmost', True)
        rules_window.focus_force()
        
        def close_rules():
            rules_window.destroy()
        
        rules_window.protocol("WM_DELETE_WINDOW", close_rules)
        
        # При кліку на вікно - підняти його на передній план
        rules_window.bind('<Button-1>', lambda e: rules_window.lift())
        rules_window.bind('<FocusIn>', lambda e: rules_window.lift())
        
        # Заголовок
        title_frame = tk.Frame(rules_window, bg="#2c3e50", height=50)
        title_frame.pack(fill=tk.X)
        title_frame.pack_propagate(False)
        
        title_label = tk.Label(title_frame, text="Правила гри Так-Тікль", 
                              font=("Arial", 14, "bold"), fg="white", bg="#2c3e50")
        title_label.pack(expand=True)
        
        # Текст правил
        text_frame = tk.Frame(rules_window, bg="white")
        text_frame.pack(fill=tk.BOTH, expand=True, padx=10, pady=10)
        
        scrollbar = tk.Scrollbar(text_frame)
        scrollbar.pack(side=tk.RIGHT, fill=tk.Y)
        
        rules_text = tk.Text(text_frame, wrap=tk.WORD, font=("Arial", 11), 
                            yscrollcommand=scrollbar.set, bg="white", relief=tk.FLAT)
        rules_text.pack(fill=tk.BOTH, expand=True)
        scrollbar.config(command=rules_text.yview)
        
        # Вміст правил
        rules_content = """
МЕТА ГРИ
===============================================================

Переможцем стає гравець, який першим вишикує свої три фішки в ряд 
(по горизонталі, вертикалі або діагоналі).


ПОЧАТОК ГРИ
===============================================================

- Гра відбувається на полі 4x4
- Кожен гравець має 4 фішки: білий гравець (O) і чорний гравець (X)
- Початкова розстановка:
  
  X  O  X  O
  .  .  .  .
  .  .  .  .
  O  X  O  X

- Білий гравець ходить першим


ХІД ГРАВЦЯ
===============================================================

У свій хід гравець ПОВИНЕН:
1. Обрати одну зі своїх фішок
2. Перемістити її на сусідню порожню клітинку

ВАЖЛИВО:
- Фішку можна пересувати тільки на сусідню клітинку 
  (по горизонталі або вертикалі)
- НЕ можна ходити по діагоналі
- НЕ можна перестрибувати через інші фішки
- НЕ можна стояти на місці


УМОВИ ПЕРЕМОГИ
===============================================================

Гравець перемагає, коли вишиковує ТРИ свої фішки в ряд:

По горизонталі:
  O  O  O  .

По вертикалі:
  O  .  .  .
  O  .  .  .
  O  .  .  .

По діагоналі:
  O  .  .  .
  .  O  .  .
  .  .  O  .


ДОДАТКОВІ ПРАВИЛА
===============================================================

- На кожен хід дається 30 секунд
- Якщо час вичерпано, гравець програє
- Можна здатися в будь-який момент (кнопка "Здатися")
- Після завершення гри можна зберегти історію ходів у файл


РЕЖИМИ ГРИ
===============================================================

Гравець проти Гравця:
  Два гравці грають на одному комп'ютері по черзі

Гравець проти AI:
  Грайте проти комп'ютера з трьома рівнями складності:
  - Легкий - підходить для новачків
  - Середній - для досвідчених гравців
  - Важкий - для справжніх майстрів


СТРАТЕГІЧНІ ПОРАДИ
===============================================================

1. Контроль центру
   Фішки в центрі поля мають більше можливостей для руху

2. Блокування
   Завжди блокуйте суперника, якщо у нього є дві фішки в ряд

3. Подвійна загроза
   Створюйте ситуації, де у вас є дві можливості виграти одночасно

4. Планування
   Обдумуйте свої ходи заздалегідь, використовуйте час розумно
"""
        
        rules_text.insert(1.0, rules_content)
        rules_text.config(state=tk.DISABLED)
        
        # Кнопка закрити
        close_btn = tk.Button(rules_window, text="Закрити", 
                             command=close_rules,
                             font=("Arial", 11), bg="#3498db", fg="white",
                             activebackground="#2980b9", relief=tk.RAISED,
                             padx=20, pady=8, cursor="hand2")
        close_btn.pack(pady=10)
    
    def start_new_game(self):
        """Почати нову гру з обраним режимом"""
        self.stop_timer()
        
        # Налаштувати AI якщо потрібно
        if self.game_mode == "ai":
            # Визначити за кого грає AI (протилежний колір від гравця)
            ai_color = "B" if self.player_color == "W" else "W"
            response = self.engine.enable_ai(ai_color, self.ai_difficulty)
            if response.get("ok"):
                self.ai_enabled = True
                self.ai_player = ai_color
                
                # Визначити назву складності
                difficulty_name = {1: "Легкий", 2: "Середній", 3: "Важкий"}[self.ai_difficulty]
                player_color_name = "Білими" if self.player_color == "W" else "Чорними"
                ai_color_name = "Чорними" if ai_color == "B" else "Білими"
                
                self.mode_label.config(text=f"Режим: Ви ({player_color_name}) vs AI-{difficulty_name} ({ai_color_name})")
        else:
            response = self.engine.disable_ai()
            if response.get("ok"):
                self.ai_enabled = False
                self.mode_label.config(text="Режим: 1 на 1")
        
        # Почати нову гру
        response = self.engine.new_game()
        if response.get("ok"):
            self.selected_pos = None
            self.legal_moves = []
            self.move_history = []
            self.move_count = 0
            self.game_started = True
            self.history_btn.config(state="disabled")
            self.update_display(response.get("state"))
            self.start_timer()
            
            # Якщо AI грає білими (перший хід), зробити хід AI
            if self.ai_enabled and self.ai_player == "W":
                self.root.after(500, self.make_ai_move)
        else:
            messagebox.showerror("Помилка", response.get("error", "Невідома помилка"))
    
    def new_game(self):
        """Застаріла функція - перенаправлення на start_game"""
        self.start_game()
    
    
    def save_history(self):
        """Зберегти історію ходів у файл"""
        if not self.move_history:
            messagebox.showinfo("Історія порожня", "Немає ходів для збереження.")
            return
        
        # Отримати стан для визначення переможця
        response = self.engine.get_state()
        if not response.get("ok"):
            return
        
        state = response.get("state")
        winner = state.get("winner")
        winner_name = "Білі" if winner == "W" else "Чорні" if winner == "B" else "Немає"
        
        # Створити текст історії
        from datetime import datetime
        date_str = datetime.now().strftime("%Y-%m-%d")
        
        history_text = f"Гра: Так-Тікль\nДата: {date_str}\n\n"
        for i, move in enumerate(self.move_history, 1):
            # Перекласти White/Black на Білі/Чорні
            move_ua = move.replace("White:", "Білі:").replace("Black:", "Чорні:")
            history_text += f"{i}. {move_ua}\n"
        history_text += f"\nПереможець: {winner_name}"
        
        # Діалог збереження
        file_path = filedialog.asksaveasfilename(
            defaultextension=".txt",
            filetypes=[("Text files", "*.txt"), ("All files", "*.*")],
            initialfile="game_history.txt"
        )
        
        if file_path:
            try:
                with open(file_path, 'w', encoding='utf-8') as f:
                    f.write(history_text)
                messagebox.showinfo("Успіх", "Історію гри збережено!")
            except Exception as e:
                messagebox.showerror("Помилка", f"Не вдалося зберегти файл: {e}")
    
    def make_ai_move(self):
        """Зробити хід AI"""
        if not self.ai_enabled:
            return
        
        # Отримати хід від AI
        response = self.engine.get_ai_move()
        if not response.get("ok"):
            return
        
        move = response.get("move")
        if not move:
            return
        
        from_pos = move.get("from")
        to_pos = move.get("to")
        
        # Виконати хід
        move_response = self.engine.make_move(
            from_pos.get("x"), from_pos.get("y"),
            to_pos.get("x"), to_pos.get("y")
        )
        
        if move_response.get("ok"):
            # Залогувати хід AI
            self.move_count += 1
            move_text = f"Black: ({from_pos.get('x')},{from_pos.get('y')}) -> ({to_pos.get('x')},{to_pos.get('y')})"
            self.move_history.append(move_text)
            
            self.stop_timer()
            self.update_display(move_response.get("state"))
            
            # Перевірити переможця
            new_state = move_response.get("state")
            if new_state.get("winner"):
                winner_name = "Білі" if new_state.get("winner") == "W" else "Чорні"
                self.history_btn.config(state="normal")  # Активувати кнопку історії
                messagebox.showinfo("Перемога!", f"Вітаємо! Переможець: {winner_name}!")
            else:
                self.start_timer()
    
    def start_timer(self):
        """Запустити таймер на хід"""
        self.stop_timer()
        self.timer_seconds = 30
        self.update_timer()
    
    def stop_timer(self):
        """Зупинити таймер"""
        if self.timer_id:
            self.root.after_cancel(self.timer_id)
            self.timer_id = None
    
    def update_timer(self):
        """Оновити таймер"""
        # Перевірити чи гра не закінчена
        response = self.engine.get_state()
        if response.get("ok"):
            state = response.get("state")
            if state.get("winner"):
                self.timer_label.config(text="[--]")
                return
        
        self.timer_label.config(text=f"[{self.timer_seconds}]")
        
        if self.timer_seconds > 0:
            self.timer_seconds -= 1
            self.timer_id = self.root.after(1000, self.update_timer)
        else:
            # Час вийшов - автоматичний програш
            response = self.engine.get_state()
            if response.get("ok"):
                state = response.get("state")
                current_player = state.get("turn", "W")
                # Опонент виграє
                winner = "B" if current_player == "W" else "W"
                winner_name = "Чорні" if winner == "B" else "Білі"
                self.stop_timer()
                # Оновити відображення
                state["winner"] = winner
                self.update_display(state)
                self.history_btn.config(state="normal")  # Активувати кнопку історії
                messagebox.showwarning("Час вийшов!", f"Час на хід закінчився!\nПеремогу здобувають: {winner_name}!")
            else:
                self.stop_timer()
    
    def update_display(self, state=None):
        """Оновити відображення поля"""
        if state is None:
            response = self.engine.get_state()
            if not response.get("ok"):
                messagebox.showerror("Помилка", "Не вдалося отримати стан гри")
                return
            state = response.get("state")
        
        board = state.get("board", [])
        turn = state.get("turn", "W")
        winner = state.get("winner")
        
        # Оновити поле
        for y in range(4):
            for x in range(4):
                cell_value = board[y][x] if y < len(board) and x < len(board[y]) else "."
                btn = self.cells[y][x]
                
                # Встановити текст
                if cell_value == "W":
                    btn.config(text="O", bg="white", fg="black")
                elif cell_value == "B":
                    btn.config(text="X", bg="gray", fg="white")
                else:
                    btn.config(text="", bg="lightgray")
                
                # Підсвітка вибраної фішки
                if self.selected_pos and self.selected_pos == (x, y):
                    btn.config(bg="yellow")
                
                # Підсвітка дозволених ходів
                if (x, y) in self.legal_moves:
                    btn.config(bg="lightgreen")
        
        # Оновити статус
        if winner:
            player_name = "Білі" if winner == "W" else "Чорні"
            self.status_label.config(text=f"Переможець: {player_name}!")
            self.stop_timer()
        else:
            player_name = "Білих" if turn == "W" else "Чорних"
            self.status_label.config(text=f"Хід: {player_name}")
    
    def on_cell_click(self, x, y):
        """Обробка кліку на клітинку"""
        response = self.engine.get_state()
        if not response.get("ok"):
            return
        
        state = response.get("state")
        board = state.get("board", [])
        winner = state.get("winner")
        
        # Якщо гра закінчена - нічого не робимо
        if winner:
            messagebox.showinfo("Гра завершена", "Гра вже закінчена. Почніть нову гру.")
            return
        
        cell_value = board[y][x] if y < len(board) and x < len(board[y]) else "."
        current_player = state.get("turn", "W")
        
        # Якщо зараз хід AI - не дозволяти клік
        if self.ai_enabled and current_player == self.ai_player:
            return
        
        # Якщо нічого не вибрано
        if self.selected_pos is None:
            # Перевірка чи клік на свою фішку (не можна обирати чужу)
            if cell_value != "." and cell_value != current_player:
                player_name = "білих" if current_player == "W" else "чорних"
                messagebox.showinfo("Не ваш хід", f"Зараз хід {player_name}!")
                return
            # Клік на свою фішку - вибрати її
            if cell_value == current_player:
                self.selected_pos = (x, y)
                # Отримати дозволені ходи
                moves_response = self.engine.get_legal_moves(x, y)
                if moves_response.get("ok"):
                    moves = moves_response.get("moves", [])
                    self.legal_moves = [(m["x"], m["y"]) for m in moves]
                    self.update_display(state)
            return
        
        # Якщо щось вже вибрано
        from_x, from_y = self.selected_pos
        
        # Клік на ту ж фішку - скасувати вибір
        if (x, y) == self.selected_pos:
            self.selected_pos = None
            self.legal_moves = []
            self.update_display(state)
            return
        
        # Клік на іншу свою фішку - перевибрати
        if cell_value == current_player:
            self.selected_pos = (x, y)
            moves_response = self.engine.get_legal_moves(x, y)
            if moves_response.get("ok"):
                moves = moves_response.get("moves", [])
                self.legal_moves = [(m["x"], m["y"]) for m in moves]
                self.update_display(state)
            return
        
        # Клік на порожню клітинку - спроба ходу
        if (x, y) in self.legal_moves:
            move_response = self.engine.make_move(from_x, from_y, x, y)
            if move_response.get("ok"):
                # Хід успішний
                # Залогувати хід
                prev_state = state
                prev_player = prev_state.get("turn", "W")
                player_name = "White" if prev_player == "W" else "Black"
                self.move_count += 1
                move_text = f"{player_name}: ({from_x},{from_y}) -> ({x},{y})"
                self.move_history.append(move_text)
                
                self.selected_pos = None
                self.legal_moves = []
                self.stop_timer()
                self.update_display(move_response.get("state"))
                
                # Перевірити переможця
                new_state = move_response.get("state")
                if new_state.get("winner"):
                    winner_name = "Білі" if new_state.get("winner") == "W" else "Чорні"
                    self.history_btn.config(state="normal")  # Активувати кнопку історії
                    messagebox.showinfo("Перемога!", f"Вітаємо! Переможець: {winner_name}!")
                else:
                    # Запустити таймер
                    self.start_timer()
                    
                    # Якщо AI увімкнено і зараз його хід - зробити хід
                    if self.ai_enabled and new_state.get("turn") == self.ai_player:
                        self.root.after(500, self.make_ai_move)
            else:
                error = move_response.get("error", "Невідома помилка")
                messagebox.showerror("Помилка", f"Недозволений хід: {error}")
                self.selected_pos = None
                self.legal_moves = []
                self.update_display(state)
    
    def surrender(self):
        """Здатися - поточний гравець програє"""
        response = self.engine.get_state()
        if not response.get("ok"):
            return
        
        state = response.get("state")
        if state.get("winner"):
            messagebox.showinfo("Гра завершена", "Гра вже закінчена.")
            return
        
        # Підтвердження
        current_player = state.get("turn", "W")
        player_name_nom = "білі" if current_player == "W" else "чорні"
        player_name_who = "Білі" if current_player == "W" else "Чорні"
        confirm = messagebox.askyesno("Здатися", f"Ви впевнені що {player_name_nom} хочуть здатися?")
        
        if confirm:
            # Опонент виграє
            winner = "B" if current_player == "W" else "W"
            winner_name = "Чорні" if winner == "B" else "Білі"
            self.stop_timer()
            messagebox.showinfo("Гру завершено", f"{player_name_who} здались!\nПеремога: {winner_name}!")
            # Оновити відображення
            state["winner"] = winner
            self.update_display(state)
            # Активувати кнопку збереження історії
            self.history_btn.config(state="normal")
    
    def run(self):
        """Запустити GUI"""
        self.root.protocol("WM_DELETE_WINDOW", self.on_close)
        self.root.mainloop()
    
    def on_close(self):
        """Обробка закриття вікна"""
        self.stop_timer()
        self.engine.close()
        self.root.destroy()
