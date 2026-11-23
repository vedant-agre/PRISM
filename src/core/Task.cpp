// ============================================================================
// FILE: Task.cpp
// 1. PURPOSE:
//    Implements execution logic for all derived Task types (Windows ShellExecute,
//    CreateProcess for VS Code with targeted folder paths, system browser links).
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Member Initializer Lists, "this" Pointer Usage, Friend Functions
//    - Unit 2: Base-Derived Constructor Chaining, Function Overriding (override),
//              Runtime Polymorphism (execute, clone), Factory Method (createTaskFromJson)
//    - Unit 3: Operator Overloading (operator<< for Task display)
// ============================================================================

#include "Task.h"
#include <windows.h>
#include <shellapi.h>
#include <cstdlib>

// ============================================================================
// [OOPS CONCEPT: Unit 1 & 2 - Base Class Constructor & Member Initialization]
// ============================================================================
Task::Task(const std::string& name, const std::string& target, TaskType type)
    : name(name), target(target), type(type) {}

// [OOPS CONCEPT: Unit 1 - "this" Pointer in Serialization]
JsonValue Task::toJson() const {
    JsonValue j;
    j["type"] = getTypeString();
    j["name"] = this->name;
    j["target"] = this->target;
    return j;
}

// [OOPS CONCEPT: Unit 1 & 3 - Friend Function: Stream Insertion (operator<<)]
std::ostream& operator<<(std::ostream& os, const Task& task) {
    os << "[" << task.getTypeString() << "] " << task.getName() << " -> " << task.getTarget();
    return os;
}

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Base-Derived Constructor Chaining (LinkTask)]
// ============================================================================
LinkTask::LinkTask(const std::string& name, const std::string& target)
    : Task(name, target, TaskType::Link) {}

void LinkTask::execute() const {
    std::string url = this->target;
    if (url.find("://") == std::string::npos) {
        url = "https://" + url;
    }
    std::cout << "[Task] Opening Web URL: " << url << std::endl;
    HINSTANCE res = ShellExecuteA(NULL, "open", url.c_str(), NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)res <= 32) {
        ShellExecuteA(NULL, "open", "cmd.exe", ("/c start \"\" \"" + url + "\"").c_str(), NULL, SW_HIDE);
    }
}

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Base-Derived Constructor Chaining (FolderTask)]
// ============================================================================
FolderTask::FolderTask(const std::string& name, const std::string& target)
    : Task(name, target, TaskType::Folder) {}

void FolderTask::execute() const {
    std::cout << "[Task] Opening Directory: " << this->target << std::endl;
    HINSTANCE res = ShellExecuteA(NULL, "open", "explorer.exe", ("\"" + this->target + "\"").c_str(), NULL, SW_SHOWNORMAL);
    if ((INT_PTR)res <= 32) {
        ShellExecuteA(NULL, "explore", this->target.c_str(), NULL, NULL, SW_SHOWNORMAL);
    }
}

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Base-Derived Constructor Chaining (AppTask)]
// ============================================================================
AppTask::AppTask(const std::string& name, const std::string& target, const std::string& args)
    : Task(name, target, TaskType::App), args(args) {}

JsonValue AppTask::toJson() const {
    JsonValue j = Task::toJson();
    if (!this->args.empty()) {
        j["args"] = this->args;
    }
    return j;
}

void AppTask::execute() const {
    std::cout << "[Task] Launching Application: " << this->target;
    if (!this->args.empty()) {
        std::cout << " (Directory/Args: " << this->args << ")";
    }
    std::cout << std::endl;

    std::string exe = this->target;
    while (!exe.empty() && (exe.front() == ' ' || exe.front() == '\t')) exe.erase(exe.begin());
    while (!exe.empty() && (exe.back() == ' ' || exe.back() == '\t')) exe.pop_back();

    std::string param = this->args;
    while (!param.empty() && (param.front() == ' ' || param.front() == '\t')) param.erase(param.begin());
    while (!param.empty() && (param.back() == ' ' || param.back() == '\t')) param.pop_back();

    // Parse embedded arguments if args field was empty (e.g. 'code C:\DSA')
    if (param.empty() && exe.find(' ') != std::string::npos) {
        DWORD attr = GetFileAttributesA(exe.c_str());
        if (attr == INVALID_FILE_ATTRIBUTES) {
            if (exe.front() == '"') {
                size_t closing = exe.find('"', 1);
                if (closing != std::string::npos) {
                    param = exe.substr(closing + 1);
                    exe = exe.substr(1, closing - 1);
                }
            } else {
                size_t firstSpace = exe.find(' ');
                param = exe.substr(firstSpace + 1);
                exe = exe.substr(0, firstSpace);
            }
            while (!param.empty() && (param.front() == ' ' || param.front() == '\t')) param.erase(param.begin());
            while (!param.empty() && (param.back() == ' ' || param.back() == '\t')) param.pop_back();
        }
    }

    // Determine working directory if parameter is a valid folder
    std::string workingDir = "";
    if (!param.empty()) {
        std::string cleanParam = param;
        if (cleanParam.front() == '"' && cleanParam.back() == '"' && cleanParam.size() >= 2) {
            cleanParam = cleanParam.substr(1, cleanParam.size() - 2);
        }
        DWORD dirAttr = GetFileAttributesA(cleanParam.c_str());
        if (dirAttr != INVALID_FILE_ATTRIBUTES && (dirAttr & FILE_ATTRIBUTE_DIRECTORY)) {
            workingDir = cleanParam;
        }
    }

    std::string formattedParam = param;
    if (!formattedParam.empty() && formattedParam.front() != '"' && formattedParam.find(' ') != std::string::npos) {
        formattedParam = "\"" + formattedParam + "\"";
    }

    const char* lpDir = workingDir.empty() ? NULL : workingDir.c_str();
    const char* lpParam = formattedParam.empty() ? NULL : formattedParam.c_str();

    // 1. Direct Win32 launch
    HINSTANCE res = ShellExecuteA(NULL, "open", exe.c_str(), lpParam, lpDir, SW_SHOWNORMAL);

    // 2. Subprocess fallback (crucial for .cmd script shims like VS Code 'code.cmd')
    if ((INT_PTR)res <= 32) {
        std::string cmd = "/c " + exe;
        if (!formattedParam.empty()) {
            cmd += " " + formattedParam;
        }
        ShellExecuteA(NULL, "open", "cmd.exe", cmd.c_str(), lpDir, SW_HIDE);
    }
}

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Base-Derived Constructor Chaining (ScriptTask)]
// ============================================================================
ScriptTask::ScriptTask(const std::string& name, const std::string& target)
    : Task(name, target, TaskType::Script) {}

void ScriptTask::execute() const {
    std::cout << "[Task] Running Command: " << this->target << std::endl;
    ShellExecuteA(NULL, "open", "cmd.exe", ("/c " + this->target).c_str(), NULL, SW_SHOWNORMAL);
}

// ============================================================================
// [OOPS CONCEPT: Unit 1 & 2 - Factory Method (Polymorphic Object Instantiation)]
// Upcasting: Returns derived instances as std::unique_ptr<Task> base pointers.
// ============================================================================
std::unique_ptr<Task> Task::create(const std::string& typeStr, 
                                   const std::string& name, 
                                   const std::string& target,
                                   const std::string& args) {
    if (typeStr == "link" || typeStr == "url") {
        return std::make_unique<LinkTask>(name, target);
    } else if (typeStr == "folder") {
        return std::make_unique<FolderTask>(name, target);
    } else if (typeStr == "app") {
        return std::make_unique<AppTask>(name, target, args);
    } else if (typeStr == "script") {
        return std::make_unique<ScriptTask>(name, target);
    }
    return std::make_unique<LinkTask>(name, target);
}
