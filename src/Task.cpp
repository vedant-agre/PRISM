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
    std::cout << "[Task Executing] Opening Link: " << this->target << std::endl;
    HINSTANCE res = ShellExecuteA(NULL, "open", this->target.c_str(), NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)res <= 32) {
        // Fallback to cmd start
        std::string cmd = "start \"\" \"" + this->target + "\"";
        system(cmd.c_str());
    }
}

// FolderTask Implementation
FolderTask::FolderTask(const std::string& name, const std::string& target)
    : Task(name, target, TaskType::Folder) {}

void FolderTask::execute() const {
    std::cout << "[Task Executing] Opening Folder: " << this->target << std::endl;
    HINSTANCE res = ShellExecuteA(NULL, "open", this->target.c_str(), NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)res <= 32) {
        std::string cmd = "explorer.exe \"" + this->target + "\"";
        system(cmd.c_str());
    }
}

// AppTask Implementation
AppTask::AppTask(const std::string& name, const std::string& target)
    : Task(name, target, TaskType::App) {}

void AppTask::execute() const {
    std::cout << "[Task Executing] Launching Application: " << this->target << std::endl;
    // Try ShellExecuteA first
    HINSTANCE res = ShellExecuteA(NULL, "open", this->target.c_str(), NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)res <= 32) {
        // If it's a command like "code" or "code path", invoke through cmd start
        std::string cmd = "start \"\" " + this->target;
        system(cmd.c_str());
    }
}

// ScriptTask Implementation
ScriptTask::ScriptTask(const std::string& name, const std::string& target)
    : Task(name, target, TaskType::Script) {}

void ScriptTask::execute() const {
    std::cout << "[Task Executing] Running Script: " << this->target << std::endl;
    system(this->target.c_str());
}

// Factory Method
std::unique_ptr<Task> Task::create(const std::string& typeStr, 
                                   const std::string& name, 
                                   const std::string& target) {
    if (typeStr == "link" || typeStr == "url") {
        return std::make_unique<LinkTask>(name, target);
    } else if (typeStr == "folder") {
        return std::make_unique<FolderTask>(name, target);
    } else if (typeStr == "app") {
        return std::make_unique<AppTask>(name, target);
    } else if (typeStr == "script") {
        return std::make_unique<ScriptTask>(name, target);
    }
    // Default fallback to link
    return std::make_unique<LinkTask>(name, target);
}
