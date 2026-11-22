#include "Task.h"
#include <windows.h>
#include <shellapi.h>
#include <cstdlib>

// Task Base Constructor
Task::Task(const std::string& name, const std::string& target, TaskType type)
    : name(name), target(target), type(type) {}

JsonValue Task::toJson() const {
    JsonValue j;
    j["type"] = getTypeString();
    j["name"] = this->name;       // Usage of "this" pointer
    j["target"] = this->target;
    return j;
}

// Friend Function implementation for Task stream output
std::ostream& operator<<(std::ostream& os, const Task& task) {
    os << "[" << task.getTypeString() << "] " << task.getName() << " -> " << task.getTarget();
    return os;
}

// LinkTask Implementation
LinkTask::LinkTask(const std::string& name, const std::string& target)
    : Task(name, target, TaskType::Link) {}

void LinkTask::execute() const {
    std::string url = this->target;
    // Auto-normalize URL if missing protocol
    if (url.find("://") == std::string::npos) {
        url = "https://" + url;
    }
    std::cout << "[Task Executing] Opening Link: " << url << std::endl;
    HINSTANCE res = ShellExecuteA(NULL, "open", url.c_str(), NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)res <= 32) {
        // Fallback using cmd start
        ShellExecuteA(NULL, "open", "cmd.exe", ("/c start \"\" \"" + url + "\"").c_str(), NULL, SW_HIDE);
    }
}

// FolderTask Implementation
FolderTask::FolderTask(const std::string& name, const std::string& target)
    : Task(name, target, TaskType::Folder) {}

void FolderTask::execute() const {
    std::cout << "[Task Executing] Opening Folder: " << this->target << std::endl;
    // Direct invocation via explorer.exe ensures Windows Explorer opens the folder reliably
    HINSTANCE res = ShellExecuteA(NULL, "open", "explorer.exe", ("\"" + this->target + "\"").c_str(), NULL, SW_SHOWNORMAL);
    if ((INT_PTR)res <= 32) {
        ShellExecuteA(NULL, "explore", this->target.c_str(), NULL, NULL, SW_SHOWNORMAL);
    }
}

// AppTask Implementation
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
    std::cout << "[Task Executing] Launching Application: " << this->target;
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

    // If args is empty, check if target contains embedded arguments (e.g. "code C:\DSA")
    if (param.empty() && exe.find(' ') != std::string::npos) {
        DWORD attr = GetFileAttributesA(exe.c_str());
        if (attr == INVALID_FILE_ATTRIBUTES) {
            // Target is not a literal existing file path with spaces; split into executable and args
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

    // Check if param is a valid directory to set as working directory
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

    // Format parameters: quote if contains spaces and not already quoted
    std::string formattedParam = param;
    if (!formattedParam.empty() && formattedParam.front() != '"' && formattedParam.find(' ') != std::string::npos) {
        formattedParam = "\"" + formattedParam + "\"";
    }

    const char* lpDir = workingDir.empty() ? NULL : workingDir.c_str();
    const char* lpParam = formattedParam.empty() ? NULL : formattedParam.c_str();

    // 1. Try direct Win32 ShellExecute
    HINSTANCE res = ShellExecuteA(NULL, "open", exe.c_str(), lpParam, lpDir, SW_SHOWNORMAL);

    // 2. If direct launch failed (e.g. 'code' is a .cmd script shim on PATH), execute via cmd.exe
    if ((INT_PTR)res <= 32) {
        std::string cmd = "/c " + exe;
        if (!formattedParam.empty()) {
            cmd += " " + formattedParam;
        }
        ShellExecuteA(NULL, "open", "cmd.exe", cmd.c_str(), lpDir, SW_HIDE);
    }
}

// ScriptTask Implementation
ScriptTask::ScriptTask(const std::string& name, const std::string& target)
    : Task(name, target, TaskType::Script) {}

void ScriptTask::execute() const {
    std::cout << "[Task Executing] Running Script: " << this->target << std::endl;
    ShellExecuteA(NULL, "open", "cmd.exe", ("/c " + this->target).c_str(), NULL, SW_SHOWNORMAL);
}

// Factory Method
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
