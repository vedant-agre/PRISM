# PRISM — Quick Task Opener & Workspace Launcher (C++ Edition)

PRISM is a modern, customizable workspace and task launcher built in C++ featuring a high-performance HTTP server backend with a web GUI styled with dark glassmorphism. It allows users to define and launch customizable workspace modes (such as DSA Practice, Video Editing, Python Programming) that open folders, applications, browser links, and scripts in one click.

---

## 🚀 Quick Start

### 1. Requirements
- **OS**: Windows 10 / 11
- **Compiler**: `g++` (MinGW / GCC) with C++14 support

### 2. Compilation
Simply double-click or execute `compile.bat`:
```cmd
compile.bat
```
Or run the manual compilation command:
```cmd
g++ -std=c++14 -Wall -Wextra src/main.cpp src/Json.cpp src/Task.cpp src/Mode.cpp src/TaskRunner.cpp src/ConfigLoader.cpp src/HttpServer.cpp -lws2_32 -o PRISM.exe
```

### 3. Running PRISM as a Standalone Desktop App
Run `PRISM.exe`:
```cmd
PRISM.exe
```
This automatically launches the C++ backend and opens PRISM in a **dedicated standalone Desktop Application window** (no browser address bar, no tabs, no browser navigation buttons). When you close the app window with `✕`, the backend gracefully shuts down.

---

## 🏬 Packaging for the Microsoft Store (MSIX)

PRISM is designed to be fully packaging-ready and scalable for the **Microsoft Store**:

### How It Works Under the Hood:
Many popular Microsoft Store and Windows desktop apps (e.g. VS Code, Slack, Discord, Microsoft Teams, Postman) use a web-based frontend with a native backend. PRISM uses a C++ native backend with an isolated Chromium/Edge container.

### Step-by-Step Store Submission:
1. **Using Microsoft's Official MSIX Packaging Tool**:
   - Install the free **MSIX Packaging Tool** from the Microsoft Store.
   - Select your project folder (`PRISM.exe`, `web/`, `config/`).
   - The tool generates a signed `.msix` package containing an `AppxManifest.xml`.
   - Submit the `.msix` bundle to the [Microsoft Partner Center](https://partner.microsoft.com/dashboard).

2. **Using PWABuilder (Microsoft's Store Generator)**:
   - PRISM already includes [`web/manifest.json`](file:///C:/VIT/SEM3/CP/OOPS/web/manifest.json) configured in `"standalone"` display mode.
   - You can use [PWABuilder.com](https://www.pwabuilder.com) to generate a ready-to-publish Windows Store Package.

3. **Standalone Single-File Installer (Alternative)**:
   - Use **Inno Setup** or **NSIS** to package `PRISM.exe` + `web/` + `config/` into a single `PRISM_Setup.exe` that adds Desktop and Start Menu shortcuts.

---

## 📂 Project Directory Structure

```
PRISM_CPP/
│
├── web/                           # Frontend Web GUI (HTML / CSS / JS)
│   ├── index.html                 # Modern glassmorphism UI markup & modals
│   ├── style.css                  # Futuristic dark theme & responsive styles
│   └── app.js                     # REST API client interacting with C++ backend
│
├── src/                           # C++ Backend Architecture
│   ├── main.cpp                   # Application entry point, console banner, server init
│   ├── Json.h / Json.cpp          # Full JSON parser/serializer (OOP & Operator Overloading)
│   ├── Task.h / Task.cpp          # Polymorphic Task hierarchy (Link, Folder, App, Script)
│   ├── Mode.h / Mode.cpp          # Mode class with static tracking, this pointer & operators
│   ├── TaskRunner.h / .cpp        # Exception-safe task execution coordinator
│   ├── ConfigLoader.h / .cpp      # File handling (ifstream / ofstream) for config.json
│   ├── HttpServer.h / .cpp        # Multi-route Winsock2 HTTP server
│   └── Utils.h                    # Template helpers, string utils, Windows integration
│
├── config/
│   └── config.json                # User settings, persistent modes, and tasks
│
├── compile.bat                    # One-click Windows build script
└── README.md                      # Documentation & OOPS Concept Mapping
```

---

## 🎓 C++ OOPS Syllabus Concept Mapping

This project was built from scratch to demonstrate **all 10 core Object-Oriented Programming (OOPS) concepts**:

### 1. Fundamentals of C++
- **Variables, Data Types & Constants**: Enums such as `enum class TaskType { Link, Folder, App, Script };` in [`src/Task.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Task.h).
- **Console I/O & Character Encodings**: `SetConsoleOutputCP(CP_UTF8)` and formatted terminal logging in [`src/main.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/main.cpp).

### 2. Decision Making and Loops
- **Conditionals**: Nested routing conditions matching HTTP methods and paths in [`src/HttpServer.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/HttpServer.cpp).
- **Loops**: `while (this->running)` event loop in HTTP server, `for` loops iterating over modes and task arrays in [`src/TaskRunner.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/TaskRunner.cpp).

### 3. Functions and Modular Programming
- Modular decomposition with header (`.h`) and source (`.cpp`) files separation.
- Free functions: `Utils::urlDecode()`, `Utils::getGreeting()`, `Utils::createDesktopShortcut()` in [`src/Utils.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Utils.h).
- Pass-by-reference and `const` correctness used throughout all interfaces.

### 4. Classes and Objects
- Encapsulation: `Task`, `Mode`, `JsonValue`, `ConfigLoader`, `TaskRunner`, `HttpServer`.
- Data hiding with `private` and `protected` attributes, accessible only via public getters and fluent setters.
- Resource Acquisition Is Initialization (RAII): Sockets and file handles are safely managed by class constructors and destructors.

### 5. OOP Concepts (Static members, `this` pointer, Friend functions)
- **Static Member & Static Function**:
  - `Mode::totalModesCount` and `Mode::getTotalModesCount()` in [`src/Mode.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Mode.h#L32) and [`src/Mode.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/Mode.cpp#L4).
  - `TaskRunner::totalLaunchedTasks` and `TaskRunner::getTotalLaunchedTasks()` in [`src/TaskRunner.h`](file:///c:/VIT/SEM3/CP/OOPS/src/TaskRunner.h#L21).
- **`this` Pointer**:
  - Fluent method chaining in `Mode`:
    ```cpp
    Mode& Mode::setName(const std::string& name) {
        this->name = name;
        return *this;
    }
    ```
  - Self-assignment checks (`if (this != &other)`) in copy and move assignment operators in [`src/Mode.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/Mode.cpp#L38).
- **Friend Functions & Classes**:
  - `friend std::ostream& operator<<(std::ostream& os, const Task& task);` in [`src/Task.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Task.h#L44).
  - `friend std::ostream& operator<<(std::ostream& os, const Mode& mode);` in [`src/Mode.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Mode.h#L81).
  - `friend class ConfigLoader;` in [`src/Mode.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Mode.h#L82).

### 6. Operator Overloading
- **Binary Operator `+=`**: Appends a polymorphic task to a mode (`Mode& operator+=(std::unique_ptr<Task> task)`).
- **Equality Operator `==`**: Compares modes by identifier (`bool operator==(const Mode& other) const`).
- **Subscript Operator `[]`**:
  - `JsonValue::operator[](const std::string& key)` for key-value dictionary lookup.
  - `JsonValue::operator[](size_t index)` for array element access.
  - `Mode::operator[](size_t index)` for indexed task retrieval.
- **Stream Insertion `<<`**:
  - `operator<<(std::ostream&, const JsonValue&)`
  - `operator<<(std::ostream&, const Task&)`
  - `operator<<(std::ostream&, const Mode&)`

### 7. Inheritance and Polymorphism
- **Abstract Base Class**: `class Task` with pure virtual function `virtual void execute() const = 0;` and virtual destructor in [`src/Task.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Task.h#L24).
- **Derived Classes**:
  - `LinkTask` (opens URLs in default browser via `ShellExecuteA`)
  - `FolderTask` (opens folders in Windows Explorer)
  - `AppTask` (launches executables or command-line apps)
  - `ScriptTask` (executes batch files and shell scripts)
- **Runtime Polymorphism (Dynamic Binding)**:
  - Modes store `std::vector<std::unique_ptr<Task>>`.
  - When a mode is launched, `this->tasks[i]->execute();` dispatches dynamically to the derived class implementation at runtime.

### 8. Templates and STL
- **Templates**:
  - Template generic search function `Utils::findFirst(container, predicate)` in [`src/Utils.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Utils.h#L29).
  - Generic string conversion `Utils::toString<T>(val)` in [`src/Utils.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Utils.h#L23).
  - Type-safe conversion getter `JsonValue::get<T>()` in [`src/Json.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Json.h#L83).
- **STL Usage**:
  - `std::vector` (storing tasks, modes, dynamic lists)
  - `std::map` (JSON key-value pairs)
  - `std::string` and `std::stringstream`
  - `std::unique_ptr` (smart pointers for memory management and RAII)
  - `std::find_if`, `std::transform` algorithms

### 9. Exception Handling
- **Custom Exception Hierarchy**:
  - `JsonParseException` in [`src/Json.h`](file:///c:/VIT/SEM3/CP/OOPS/src/Json.h#L13)
  - `TaskExecutionException` in [`src/TaskRunner.h`](file:///c:/VIT/SEM3/CP/OOPS/src/TaskRunner.h#L12)
  - `ConfigFileException` in [`src/ConfigLoader.h`](file:///c:/VIT/SEM3/CP/OOPS/src/ConfigLoader.h#L13)
  - `ServerException` in [`src/HttpServer.h`](file:///c:/VIT/SEM3/CP/OOPS/src/HttpServer.h#L11)
- **Robust Exception Handling**:
  - All file I/O and JSON parsing routines wrap risky operations in `try { ... } catch (const Exception& e) { ... }`.
  - Failures in individual task execution are caught gracefully by `TaskRunner` so one failed command does not crash other tasks or the server.

### 10. File Handling
- Uses `std::ifstream` and `std::ofstream` with stream buffers in [`src/ConfigLoader.cpp`](file:///c:/VIT/SEM3/CP/OOPS/src/ConfigLoader.cpp#L10).
- Automatic persistence: any additions, updates, or deletions of modes in the GUI are immediately formatted and written to [`config/config.json`](file:///c:/VIT/SEM3/CP/OOPS/config/config.json).
- Checks `file.is_open()`, `file.fail()` and raises `ConfigFileException` if I/O fails.

---

## 🎨 Features in the GUI
1. **Dynamic Greeting**: Automatically greets based on current local time ("Good Morning ☀️, Vedant.", "Good Afternoon 🌤️", "Good Evening 🌙").
2. **Mode Cards**: Displays custom emoji icons, descriptions, colored top borders, and task chips (URL 🔗, Folder 📁, App ⚡, Script 📜).
3. **One-Click Launch**: Launches all apps, links, and folders in sequence.
4. **Customizable Modes**:
   - `+ New Mode` creates a brand-new mode with custom color swatch and icon.
   - `✏️ Edit Mode` modifies an existing mode and its actions.
   - `🗑️ Delete Mode` removes a mode with instant sync to disk.
5. **Action Manager**: Add, edit, or delete actions inside each mode.
6. **Windows Settings**:
   - Desktop shortcut creation (`📇 Create`)
   - Windows startup registry toggle
   - Window minimize option on launch
