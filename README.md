# PRISM — Quick Task Opener & Workspace Launcher (Pure C++ Desktop GUI Edition)

PRISM is a modern, high-performance workspace and task opener built **100% in pure C++14** using **DirectX 9 hardware acceleration** and an **Object-Oriented Desktop UI Framework**. It enables users to define, customize, and launch workspace modes (e.g., DSA Practice, Web Dev, Study) that open folders, desktop applications (such as VS Code directly in a target folder), web links, and custom utilities in one click.

---

## 🚀 Quick Start

### 1. Requirements
- **OS**: Windows 10 / 11 (64-bit or 32-bit)
- **Compiler**: MinGW GCC (`g++`) with C++14 support

### 2. Compilation
Run `compile.bat` or compile via command line:
```cmd
compile.bat
```
*(Uses standard MinGW `g++` linking DirectX 9 `d3d9`, `gdi32`, `ole32`, and `advapi32`)*.

### 3. Running PRISM
Run `PRISM.exe` directly or double-click the **PRISM Desktop Shortcut**:
```cmd
PRISM.exe
```
*(The console window is automatically hidden when launched; pass `--console` for debug terminal logging)*.

---

## 📂 Simplified Project Directory Tree

The codebase has been refactored into a clear, modular structure designed specifically for easy comprehension during project evaluation and viva:

```
OOPS/
├── compile.bat                  # One-click g++ build script
├── create_desktop_shortcut.bat  # Automated Windows desktop shortcut generator
├── PRISM.exe                    # Compiled standalone binary
├── README.md                    # Project documentation
├── config/
│   └── config.json              # Persistent workspace modes & settings
└── src/
    ├── main.cpp                 # Main entry point & app coordination
    ├── core/                    # [VIVA FOCUS: ALL SYLLABUS UNITS]
    │   ├── Task.h / .cpp        # Polymorphic Task hierarchy (Unit 1 & 2)
    │   ├── Mode.h / .cpp        # Mode class, static counter & operators (Unit 1, 2, 3)
    │   ├── TaskRunner.h / .cpp  # Task execution engine & exceptions (Unit 4)
    │   ├── ConfigLoader.h / .cpp# File persistence & streams (Unit 4)
    │   ├── Utils.h              # Function templates & Windows APIs (Unit 3)
    │   └── Json.h / .cpp        # Recursive JSON AST tree (Unit 2, 3, 4)
    ├── gui/                     # [DESKTOP GUI PRESENTATION LAYER]
    │   ├── AppWindow.h / .cpp   # Win32 window & DirectX 9 lifecycle (Unit 1)
    │   └── UIViews.h            # Consolidated UI components & manager (Unit 2 & 3)
    └── imgui/                   # Vendor immediate-mode rendering library
```

---

## 🎓 C++ OOPS Syllabus Concept Mapping (Units 1 - 4)

Every file in `src/core/` and `src/gui/` contains clear `[OOPS CONCEPT: Unit X]` tags mapping to the course syllabus:

### Unit 1: Introduction to Object-Oriented Programming
- **Classes & Objects**: `Task`, `Mode`, `ConfigLoader`, `AppWindow`, `UIComponent` encapsulated with `private`/`protected` members and `public` interfaces.
- **Constructors & Destructors**: Default, Parameterized, Copy, and Move constructors in [`src/core/Mode.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/core/Mode.cpp).
- **`this` Pointer**: Used for variable disambiguation and method chaining in [`src/core/Mode.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/core/Mode.cpp).
- **Static Class Members**: `Mode::totalModesCount` and `Mode::getTotalModesCount()` tracking live instances in memory.
- **Friend Class & Functions**: `friend class ConfigLoader` in `Mode.h` and friend `operator<<` for formatted stream printing.

### Unit 2: Object-Oriented Programming Principles
- **Inheritance & Class Hierarchy**: Abstract base class `Task` inherited by `AppTask`, `UrlTask`, `DirectoryTask`, and `VsCodeFolderTask` in [`src/core/Task.h`](file:///c:/VIT/SEM3/CP/OOPS/src/core/Task.h).
- **Virtual Functions & Polymorphism**: Pure virtual `execute()` and `clone()` in `Task`; runtime dynamic dispatch in `TaskRunner::runAll()`.
- **Virtual Destructors**: `virtual ~Task() = default;` prevents undefined behavior and memory leaks during polymorphic pointer cleanup.
- **Upcasting & Downcasting**: Derived task instances stored as `std::unique_ptr<Task>` base pointers.

### Unit 3: Templates, Operator Overloading and Standard Template Library (STL)
- **Function Templates**: `toString<T>()`, `clampValue<T>()`, and `findFirst()` in [`src/core/Utils.h`](file:///c:/VIT/SEM3/CP/OOPS/src/core/Utils.h).
- **Operator Overloading**: `operator+=`, `operator==`, `operator[]`, and stream insertion `operator<<` in [`src/core/Mode.h`](file:///c:/VIT/SEM3/CP/OOPS/src/core/Mode.h).
- **STL Containers**: `std::vector` (modes & tasks), `std::map` (JSON key-value pairs), `std::unique_ptr` (polymorphic resource management).
- **Namespace & Scope Resolution**: `namespace Utils` and scope operator `::`.

### Unit 4: Exception and File Handling in C++
- **Custom Exception Classes**: `TaskExecutionException` and `ConfigFileException` inheriting from `std::runtime_error`.
- **Try, Catch & Throw**: Isolated error handling and stack unwinding during execution in [`src/core/TaskRunner.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/core/TaskRunner.cpp).
- **File Handling Streams**: `std::ifstream` and `std::ofstream` with `.is_open()` and `.fail()` checks in [`src/core/ConfigLoader.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/core/ConfigLoader.cpp).
