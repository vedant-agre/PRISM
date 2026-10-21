#ifndef TASK_H
#define TASK_H

#include <string>
#include <memory>
#include <iostream>
#include "Json.h"

// ============================================================================
// Fundamentals: Enum class for task classification
// ============================================================================
enum class TaskType {
    Link,
    Folder,
    App,
    Script
};

// ============================================================================
// Inheritance & Polymorphism: Abstract Base Class Task
// ============================================================================
class Task {
protected:
    std::string name;
    std::string target;
    TaskType type;

public:
    Task(const std::string& name, const std::string& target, TaskType type);
    virtual ~Task() = default;

    // Pure virtual function enforcing polymorphic behavior in derived classes
    virtual void execute() const = 0;
    virtual std::string getTypeString() const = 0;

    // Const member functions utilizing the "this" pointer
    const std::string& getName() const { return this->name; }
    const std::string& getTarget() const { return this->target; }
    TaskType getType() const { return this->type; }

    // Serialization to JsonValue
    virtual JsonValue toJson() const;

    // Static Factory Method for polymorphic object instantiation
    static std::unique_ptr<Task> create(const std::string& typeStr, 
                                        const std::string& name, 
                                        const std::string& target);

    // Friend Function: Stream insertion operator for polymorphic output
    friend std::ostream& operator<<(std::ostream& os, const Task& task);
};

// ============================================================================
// Derived Class: LinkTask (Opens Web URLs in default browser)
// ============================================================================
class LinkTask : public Task {
public:
    LinkTask(const std::string& name, const std::string& target);
    void execute() const override;
    std::string getTypeString() const override { return "link"; }
};

// ============================================================================
// Derived Class: FolderTask (Opens Windows Explorer folder)
// ============================================================================
class FolderTask : public Task {
public:
    FolderTask(const std::string& name, const std::string& target);
    void execute() const override;
    std::string getTypeString() const override { return "folder"; }
};

// ============================================================================
// Derived Class: AppTask (Launches Windows applications)
// ============================================================================
class AppTask : public Task {
public:
    AppTask(const std::string& name, const std::string& target);
    void execute() const override;
    std::string getTypeString() const override { return "app"; }
};

// ============================================================================
// Derived Class: ScriptTask (Executes batch files or system commands)
// ============================================================================
class ScriptTask : public Task {
public:
    ScriptTask(const std::string& name, const std::string& target);
    void execute() const override;
    std::string getTypeString() const override { return "script"; }
};

#endif // TASK_H
