// ============================================================================
// FILE: Task.h
// 1. PURPOSE:
//    Declares the polymorphic Task hierarchy (Task base, AppTask, UrlTask,
//    DirectoryTask, VsCodeFolderTask) representing launchable actions in a mode.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Scoped Enumerations (enum class), Classes & Objects, Data Members,
//              Access Specifiers (protected/public), Constructors & Destructors
//    - Unit 2: Abstract Base Class, Pure Virtual Functions (execute, clone),
//              Virtual Destructor, Runtime Polymorphism (Dynamic Binding via vtable)
//    - Unit 3: Prototype Design Pattern (clone), Friend Function (operator<<)
// ============================================================================

#ifndef TASK_H
#define TASK_H

#include <string>
#include <memory>
#include <iostream>
#include "Json.h"

// ============================================================================
// [OOPS CONCEPT: Unit 1 - Scoped Enumeration (enum class)]
// Provides type-safe classification of actions without name pollution.
// ============================================================================
enum class TaskType {
    Link,
    Folder,
    App,
    Script
};

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Abstract Base Class]
// Cannot be instantiated directly. Serves as base for all executable tasks.
// ============================================================================
class Task {
protected:
    // [OOPS CONCEPT: Unit 1 - Access Specifiers: Protected data members]
    std::string name;
    std::string target;
    TaskType type;

public:
    Task(const std::string& name, const std::string& target, TaskType type);
    
    // [OOPS CONCEPT: Unit 2 - Virtual Destructor]
    // Ensures derived class destructors are called when deleted via Task* pointer.
    virtual ~Task() = default;

    // [OOPS CONCEPT: Unit 2 - Pure Virtual Functions (Dynamic Binding via vtable)]
    virtual void execute() const = 0;
    virtual std::string getTypeString() const = 0;
    virtual std::string getArgs() const { return ""; }

    // [OOPS CONCEPT: Unit 2 - Prototype Design Pattern]
    // Virtual copy constructor: deep copies derived objects without object slicing.
    virtual std::unique_ptr<Task> clone() const = 0;

    // [OOPS CONCEPT: Unit 1 - "this" Pointer Usage]
    const std::string& getName() const { return this->name; }
    const std::string& getTarget() const { return this->target; }
    TaskType getType() const { return this->type; }

    // [OOPS CONCEPT: Unit 2 - Virtual Function for Serialization]
    virtual JsonValue toJson() const;

    // [OOPS CONCEPT: Unit 1 - Static Factory Method with Default Arguments]
    static std::unique_ptr<Task> create(const std::string& typeStr, 
                                        const std::string& name, 
                                        const std::string& target,
                                        const std::string& args = "");

    // [OOPS CONCEPT: Unit 1 & Unit 3 - Friend Function: Stream Insertion Operator Overloading]
    friend std::ostream& operator<<(std::ostream& os, const Task& task);
};

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Derived Class: LinkTask (Hierarchical Inheritance)]
// Inherits from Task and overrides execute() to launch web URLs.
// ============================================================================
class LinkTask : public Task {
public:
    LinkTask(const std::string& name, const std::string& target);
    
    // [OOPS CONCEPT: Unit 2 - Function Overriding]
    void execute() const override;
    std::string getTypeString() const override { return "link"; }
    std::unique_ptr<Task> clone() const override {
        return std::make_unique<LinkTask>(this->name, this->target);
    }
};

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Derived Class: FolderTask (Hierarchical Inheritance)]
// Inherits from Task and overrides execute() to launch Windows Explorer.
// ============================================================================
class FolderTask : public Task {
public:
    FolderTask(const std::string& name, const std::string& target);

    // [OOPS CONCEPT: Unit 2 - Function Overriding]
    void execute() const override;
    std::string getTypeString() const override { return "folder"; }
    std::unique_ptr<Task> clone() const override {
        return std::make_unique<FolderTask>(this->name, this->target);
    }
};

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Derived Class: AppTask (Hierarchical Inheritance)]
// Inherits from Task and overrides execute() to launch desktop applications
// with optional working directory arguments (e.g. VS Code with a folder).
// ============================================================================
class AppTask : public Task {
private:
    std::string args; // Encapsulated folder/command-line parameter

public:
    // [OOPS CONCEPT: Unit 1 - Constructor Overloading / Default Parameters]
    AppTask(const std::string& name, const std::string& target, const std::string& args = "");

    // [OOPS CONCEPT: Unit 2 - Function Overriding]
    void execute() const override;
    std::string getTypeString() const override { return "app"; }
    std::string getArgs() const override { return this->args; }
    JsonValue toJson() const override;
    std::unique_ptr<Task> clone() const override {
        return std::make_unique<AppTask>(this->name, this->target, this->args);
    }
};

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Derived Class: ScriptTask (Hierarchical Inheritance)]
// ============================================================================
class ScriptTask : public Task {
public:
    ScriptTask(const std::string& name, const std::string& target);
    void execute() const override;
    std::string getTypeString() const override { return "script"; }
    std::unique_ptr<Task> clone() const override {
        return std::make_unique<ScriptTask>(this->name, this->target);
    }
};

#endif // TASK_H
