#ifndef MODE_H
#define MODE_H

#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include "Task.h"
#include "Json.h"

// Forward declaration
class ConfigLoader;

// ============================================================================
// Classes & Objects + OOP Concepts (Static, this pointer, Friend functions)
// ============================================================================
class Mode {
private:
    std::string id;
    std::string name;
    std::string icon;
    std::string description;
    std::string color;
    std::vector<std::unique_ptr<Task>> tasks;

    // Static member variable tracking total Mode instances created
    static int totalModesCount;

public:
    // Constructors & Destructor
    Mode();
    Mode(const std::string& id, const std::string& name, 
         const std::string& icon, const std::string& description, 
         const std::string& color);
    
    // Copy constructor & copy assignment (deep copy of polymorphic tasks)
    Mode(const Mode& other);
    Mode& operator=(const Mode& other);

    // Move constructor & move assignment
    Mode(Mode&& other) noexcept;
    Mode& operator=(Mode&& other) noexcept;

    ~Mode();

    // Static member function
    static int getTotalModesCount();

    // Getters using "this" pointer
    const std::string& getId() const { return this->id; }
    const std::string& getName() const { return this->name; }
    const std::string& getIcon() const { return this->icon; }
    const std::string& getDescription() const { return this->description; }
    const std::string& getColor() const { return this->color; }
    const std::vector<std::unique_ptr<Task>>& getTasks() const { return this->tasks; }

    // Fluent Setters (Method Chaining using "this" pointer)
    Mode& setId(const std::string& id);
    Mode& setName(const std::string& name);
    Mode& setIcon(const std::string& icon);
    Mode& setDescription(const std::string& description);
    Mode& setColor(const std::string& color);

    // ========================================================================
    // Operator Overloading
    // ========================================================================
    // Operator += to add a task to this mode
    Mode& operator+=(std::unique_ptr<Task> task);

    // Operator == to compare two modes by id
    bool operator==(const Mode& other) const;

    // Operator [] to access tasks by index
    const Task& operator[](size_t index) const;

    // Launch all tasks polymorphic execution
    void launch() const;

    // Serialization
    JsonValue toJson() const;
    static Mode fromJson(const JsonValue& j);

    // ========================================================================
    // Friend Function & Friend Class
    // ========================================================================
    friend std::ostream& operator<<(std::ostream& os, const Mode& mode);
    friend class ConfigLoader;
};

#endif // MODE_H
