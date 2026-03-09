# 📚 Student Library System

```
 ██╗     ██╗██████╗ ██████╗  █████╗ ██████╗ ██╗   ██╗
 ██║     ██║██╔══██╗██╔══██╗██╔══██╗██╔══██╗╚██╗ ██╔╝
 ██║     ██║██████╔╝██████╔╝███████║██████╔╝ ╚████╔╝ 
 ██║     ██║██╔══██╗██╔══██╗██╔══██║██╔══██╗  ╚██╔╝  
 ███████╗██║██████╔╝██║  ██║██║  ██║██║  ██║   ██║   
 ╚══════╝╚═╝╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝  
             S T U D E N T   S Y S T E M
```

A console-based library management system built in **C99** with a full **TUI (Terminal User Interface)** featuring ANSI colors, ASCII art, arrow-key navigation, and CSV file persistence.

---

## ✨ Features

- **Books** — Add, view, search, delete with duplicate ISBN check
- **Students** — Add, view, search, delete with duplicate ID check
- **Borrow / Return** — Issue books, return them, view all active loans with due dates
- **TUI Interface** — Arrow-key navigation, colored output, box-drawing borders, ASCII splash screen
- **CSV Persistence** — All data saved to plain-text CSV files, survives restarts
- **Safety checks** — Cannot delete books or students with active loans; cannot issue unavailable books

---

## 📁 Project Structure

```
library_system/
├── main.c          # Entry point, global arrays
├── library.h       # Structs, constants, function declarations
├── fileio.c        # CSV load/save for all entities
├── books.c         # Book CRUD operations
├── students.c      # Student CRUD operations
├── borrows.c       # Borrow / return operations
├── menus.c         # TUI screen logic and menu flows
├── tui.c           # TUI engine (ANSI, input, tables, splash)
├── tui.h           # TUI definitions and color macros
├── Makefile        # Build configuration
├── books.csv       # Persisted book data (auto-created)
├── students.csv    # Persisted student data (auto-created)
└── borrows.csv     # Persisted borrow records (auto-created)
```

---

## 🔧 Build & Run

### Linux

```bash
make
./library
```

### macOS

```bash
make
./library
```

> Requires Xcode Command Line Tools: `xcode-select --install`

### Windows

Use **WSL (Windows Subsystem for Linux)** for the best experience:

```bash
# Inside WSL terminal
make
./library
```

Alternatively with **MinGW / Git Bash:**

```bash
gcc -Wall -std=c99 -o library.exe main.c books.c students.c borrows.c fileio.c menus.c tui.c
./library.exe
```

> **Note:** Native CMD / PowerShell do not support ANSI escape codes — use WSL, Git Bash, or Windows Terminal for correct TUI rendering.

### Manual compile (no make)

```bash
gcc -Wall -std=c99 -o library main.c books.c students.c borrows.c fileio.c menus.c tui.c
./library
```

> Requires a terminal with UTF-8 support for box-drawing characters. Works out of the box on Linux, macOS Terminal, and WSL.

---

## 🗂️ Data Structures Used

This project is an applied demonstration of core data structure concepts:

| Concept | Implementation |
|---|---|
| **Array of Structs** | Primary in-memory store for Books, Students, Borrows |
| **Linear Search** | Lookup by ID, ISBN, name, student ID |
| **Swap-Delete** | O(1) removal — `arr[i] = arr[--count]` |
| **Relational Linking** | `Borrow` stores `book_id` + `student_id` (foreign key pattern) |
| **Struct Serialization** | CSV file I/O — structs written/read as formatted text |

### Data Models

```c
typedef struct {
    int  id;
    char title[100];
    char author[100];
    char isbn[20];
    int  quantity;
} Book;

typedef struct {
    int  id;
    char name[100];
    char student_id[20];
} Student;

typedef struct {
    int  id;
    int  book_id;       // links to Book.id
    int  student_id;    // links to Student.id
    char borrow_date[12];
    char due_date[12];
    int  returned;      // 0 = active, 1 = returned
} Borrow;
```

---

## 🖥️ TUI Controls

| Key | Action |
|---|---|
| `↑` / `↓` | Navigate menu items |
| `Enter` | Select / confirm |
| `q` or `Esc` | Go back / cancel |
| `y` / `n` | Confirm / deny prompts |

---

## 📄 CSV Format

Data is stored in plain-text CSV files in the working directory.

**books.csv**
```
id,title,author,isbn,quantity
```

**students.csv**
```
id,name,student_id
```

**borrows.csv**
```
id,book_id,student_id,borrow_date,due_date,returned
```

Files are auto-created on first run. You can back them up, open them in any spreadsheet app, or transfer them between machines freely.

---

## 📌 Notes

- Due date is automatically set to **14 days** from the issue date
- Deleting a book or student with active loans is blocked until all loans are returned
- The binary (`library`) is excluded from version control via `.gitignore`

---

## 📜 License

This project is an academic submission for educational purposes.
