# PRISM — Quick Task Opener & Workspace Launcher (Pure C++ Desktop GUI Edition)

PRISM is a modern, high-performance workspace and task launcher built **100% in pure C++** using **DirectX 9 hardware acceleration** and an **Object-Oriented UI Component Framework**. It allows users to define, customize, and launch multitasking workspace modes (such as DSA Practice, Video Editing, Web Development) that open directories, desktop applications, web links, and scripts in one click.

---

## 🚀 Quick Start

### 1. Requirements
- **OS**: Windows 10 / 11
- **Compiler**: `g++` (MinGW / GCC) with C++14 support

### 2. Compilation
Simply double-click or run `compile.bat`:
```cmd
compile.bat
```
Or run the manual compilation command:
```cmd
g++ -std=c++14 -Wall -Wextra -I src/imgui src/main.cpp src/Json.cpp src/Task.cpp src/Mode.cpp src/TaskRunner.cpp src/ConfigLoader.cpp src/gui/UIManager.cpp src/gui/AppWindow.cpp src/imgui/imgui.cpp src/imgui/imgui_draw.cpp src/imgui/imgui_tables.cpp src/imgui/imgui_widgets.cpp src/imgui/imgui_impl_win32.cpp src/imgui/imgui_impl_dx9.cpp -ld3d9 -lgdi32 -o PRISM.exe
```

### 3. Running PRISM
Run `PRISM.exe` directly or double-click the **PRISM Desktop Shortcut**:
```cmd
PRISM.exe
```
This directly launches the **pure C++ DirectX 9 desktop application window** running at a smooth 60 FPS. When run normally, the black console window is automatically hidden. (Pass `--console` if you want verbose terminal logging).

---

## 📂 Project Directory Structure

```
PRISM_CPP/
│
├── src/                           # Pure C++ Source Code
│   ├── main.cpp                   # Application entry point, window init & execution loop
│   ├── Task.h / Task.cpp          # Polymorphic Task hierarchy (Link, Folder, App, Script)
│   ├── Mode.h / Mode.cpp          # Mode class with static tracking, this pointer & operators
│   ├── TaskRunner.h / .cpp        # Exception-safe task execution coordinator
│   ├── ConfigLoader.h / .cpp      # File handling (ifstream / ofstream) for config.json
│   ├── Json.h / Json.cpp          # Custom C++ JSON parser & serializer
│   ├── Utils.h                    # Template helpers, Windows shortcut & registry utils
│   │
│   ├── gui/                       # Pure C++ Object-Oriented UI Framework
│   │   ├── UIComponent.h          # Abstract Base Class for all UI views/widgets
│   │   ├── HeaderView.h           # Header view (title, dynamic greeting, settings button)
│   │   ├── ModeCardView.h         # Interactive mode cards (accent glow, action chips, launch)
│   │   ├── Modals.h               # Settings modal & Edit/New Mode modal
│   │   ├── ToastNotification.h    # Floating animated toast notifications
│   │   ├── UIManager.h / .cpp     # Central UI coordinator (Operator Overloading, Polymorphism)
│   │   └── AppWindow.h / .cpp     # Win32 window management & DirectX 9 device
│   │
│   └── imgui/                     # Lightweight immediate-mode rendering primitives
│
├── config/
│   └── config.json                # User settings, persistent modes, and tasks
│
├── compile.bat                    # One-click Windows build script
└── README.md                      # Documentation & OOPS Concept Mapping
```

---

## 🎓 C++ OOPS Syllabus Concept Mapping

This project was built from scratch to demonstrate **all 10 core Object-Oriented Programming (OOPS) concepts** across both the backend logic and the frontend GUI architecture:

### 1. Fundamentals of C++
- **Variables, Data Types & Constants**: Enums such as `enum class TaskType { Link, Folder, App, Script };` in [`src/Task.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Task.h).
- **Console I/O & Encodings**: `SetConsoleOutputCP(CP_UTF8)` and structured logging in [`src/main.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/main.cpp).

### 2. Decision Making and Loops
- **Conditionals**: View switching, modal dialog state machines, and task filtering in [`src/gui/UIManager.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/gui/UIManager.cpp).
- **Loops**: Native 60 FPS Win32 message pump in [`src/gui/AppWindow.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/gui/AppWindow.cpp), task iteration loops in [`src/TaskRunner.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/TaskRunner.cpp).

### 3. Functions and Modular Programming
- Modular decomposition with header (`.h`) and source (`.cpp`) files separation.
- Free functions: `Utils::urlDecode()`, `Utils::getGreeting()`, `Utils::createDesktopShortcut()` in [`src/Utils.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Utils.h).
- Pass-by-reference and `const` correctness used throughout all interfaces.

### 4. Classes and Objects
- Encapsulation: `Task`, `Mode`, `JsonValue`, `ConfigLoader`, `UIManager`, `AppWindow`.
- Data hiding with `private` and `protected` attributes, accessible only via public getters and fluent setters.
- Resource Acquisition Is Initialization (RAII): DirectX 9 devices, window handles, and file streams are safely managed by class constructors and destructors.

### 5. OOP Concepts (Static members, `this` pointer, Friend functions)
- **Static Member & Static Function**:
  - `Mode::totalModesCount` and `Mode::getTotalModesCount()` in [`src/Mode.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Mode.h) and [`src/Mode.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/Mode.cpp).
  - `TaskRunner::totalLaunchedTasks` and `TaskRunner::getTotalLaunchedTasks()` in [`src/TaskRunner.h`](file:///c:/VIT/SEM3/CP/OOPS/src/TaskRunner.h).
- **`this` Pointer**:
  - Fluent method chaining in `Mode` and `UIManager`:
    ```cpp
    UIManager& UIManager::showNotification(const std::string& message) {
        this->toast.show(message);
        return *this;
    }
    ```
  - Self-assignment checks (`if (this != &other)`) in copy/move assignment operators in [`src/Mode.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/Mode.cpp).
- **Friend Functions & Classes**:
  - `friend std::ostream& operator<<(std::ostream& os, const Task& task);` in [`src/Task.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Task.h).
  - `friend std::ostream& operator<<(std::ostream& os, const Mode& mode);` in [`src/Mode.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Mode.h).
  - `friend std::ostream& operator<<(std::ostream& os, const UIComponent& comp);` in [`src/gui/UIComponent.h`](file:///c:/VIT/SEM3/CP/OOPS/src/gui/UIComponent.h).
  - `friend class ConfigLoader;` in [`src/Mode.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Mode.h).

### 6. Operator Overloading
- **Binary Operator `+=`**:
  - Appends a task to a mode (`Mode& operator+=(std::unique_ptr<Task> task)`).
  - Appends a dynamic UI component (`UIManager& operator+=(std::unique_ptr<UIComponent> comp)`).
- **Equality Operator `==`**:
  - Compares modes by identifier (`bool Mode::operator==(const Mode& other) const`).
  - Compares mode cards (`bool ModeCardView::operator==(const ModeCardView& other) const`).
- **Subscript Operator `[]`**:
  - `JsonValue::operator[](const std::string& key)` for key-value dictionary lookup.
  - `JsonValue::operator[](size_t index)` for array element access.
  - `Mode::operator[](size_t index)` for indexed task retrieval.
- **Stream Insertion `<<`**: Overloaded for `Task`, `Mode`, `JsonValue`, and `UIComponent`.

### 7. Inheritance and Polymorphism
- **Abstract Base Class 1: `Task`**
  - Pure virtual function `virtual void execute() const = 0;` and virtual destructor in [`src/Task.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Task.h).
  - Derived classes: `LinkTask`, `FolderTask`, `AppTask`, `ScriptTask`.
  - Dynamic Dispatch: `this->tasks[i]->execute();` calls the correct derived execution at runtime.
- **Abstract Base Class 2: `UIComponent`**
  - Pure virtual function `virtual void render() = 0;` in [`src/gui/UIComponent.h`](file:///c:/VIT/SEM3/CP/OOPS/src/gui/UIComponent.h).
  - Derived classes: `HeaderView`, `ModeCardView`, `SettingsModalView`, `EditModeModalView`, `ToastNotification`.
  - Dynamic Dispatch: UI rendering loop calls `comp->render()` polymorphically across all views.

### 8. Templates and STL
- **Templates**:
  - Type-safe component casting `isComponentType<T>(comp)` in [`src/gui/UIComponent.h`](file:///c:/VIT/SEM3/CP/OOPS/src/gui/UIComponent.h).
  - Generic search algorithm `Utils::findFirst(container, predicate)` in [`src/Utils.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Utils.h).
  - String conversion helper `Utils::toString<T>(val)` in [`src/Utils.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Utils.h).
  - Type-safe extraction `JsonValue::get<T>()` in [`src/Json.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Json.h).
- **STL Usage**:
  - `std::vector` (storing tasks, modes, UI components, action rows)
  - `std::map` (JSON key-value pairs)
  - `std::string` and `std::stringstream`
  - `std::unique_ptr` (modern C++ smart pointers for ownership and RAII)
  - `std::find_if`, `std::transform` algorithms

### 9. Exception Handling
- **Custom Exception Hierarchy**:
  - `JsonParseException` in [`src/Json.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Json.h)
  - `TaskExecutionException` in [`src/TaskRunner.h`](file:///c:/VIT/SEM3/CP/OOPS/src/TaskRunner.h)
  - `ConfigFileException` in [`src/ConfigLoader.h`](file:///c:/VIT/SEM3/CP/OOPS/src/ConfigLoader.h)
- **Robust Error Recovery**:
  - File reading and parsing routines are wrapped in `try { ... } catch (const Exception& e) { ... }`.
  - Failures in single task execution are caught gracefully so one bad path does not crash the entire application.

### 10. File Handling
- Uses `std::ifstream` and `std::ofstream` with stream buffers in [`src/ConfigLoader.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/ConfigLoader.cpp).
- Instant persistence: adding, editing, or deleting a mode in the GUI automatically updates [`config/config.json`](file:///c:/VIT/SEM3/CP/OOPS/config/config.json).
- Checks `file.is_open()`, `file.fail()` and raises `ConfigFileException` if I/O fails.

---

## 🎨 GUI Features
1. **DirectX 9 Native Hardware Accelerated UI**: Smooth 60 FPS, low memory footprint (~25 MB RAM).
2. **Dynamic Greeting**: Time-of-day greeting ("Good Morning ☀️, Vedant.", "Good Afternoon 🌤️", "Good Evening 🌙").
3. **Card Grid**: Custom rounded cards with pastel glowing borders and action tags (`🔗 Link`, `📁 Folder`, `⚡ App`, `📜 Script`).
4. **Interactive Modals**:
   - `⚙ Settings & Modes`: Windows startup registry toggle, desktop shortcut creator, mode list manager.
   - `✏ Edit / + New Mode`: Icon picker, name/description fields, 8 accent color dots, dynamic action row adder/remover.
5. **Floating Toast Notifications**: In-app feedback for launched tasks, saved modes, and updated settings.
