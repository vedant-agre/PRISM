// ============================================================================
// FILE: Mode.h
// 1. PURPOSE:
//    Declares the Mode class, representing a user workspace mode (e.g. "DSA Mode",
//    "Checking") that groups tasks, theme color, badge metadata, and launch counts.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Classes & Objects, Encapsulation, Constructors (Default, Parameterized,
//              Copy, Move), Destructor, Static Member Variable (totalModesCount),
//              Static Member Function, Friend Class (ConfigLoader)
//    - Unit 2: Deep Copying Polymorphic Pointers via clone()
//    - Unit 3: Operator Overloading (+=, ==, []), Friend Function (operator<<)
// ============================================================================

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
// [OOPS CONCEPT: Unit 1 - Classes & Objects: Mode]
// Encapsulates a workspace mode (e.g. "DSA Practice") containing multiple tasks.
// ============================================================================
class Mode {
private:
    // [OOPS CONCEPT: Unit 1 - Encapsulation / Private Data Members]
    std::string id;
    std::string name;
    std::string icon;
    std::string description;
    std::string color;
    
    // [OOPS CONCEPT: Unit 3 - Standard Template Library (std::vector) + Upcasting]
    std::vector<std::unique_ptr<Task>> tasks;

    // [OOPS CONCEPT: Unit 1 - Static Member Variable]
    // Tracks total live Mode instances in memory across the application.
    static int totalModesCount;

public:
    // [OOPS CONCEPT: Unit 1 - Default Constructor]
    Mode();

    // [OOPS CONCEPT: Unit 1 - Parameterized Constructor]
    Mode(const std::string& id, const std::string& name, 
         const std::string& icon, const std::string& description, 
         const std::string& color);
    
    // [OOPS CONCEPT: Unit 1 & 2 - Copy Constructor (Deep Copy using clone())]
    Mode(const Mode& other);

    // [OOPS CONCEPT: Unit 1 & 3 - Copy Assignment Operator (operator=)]
    Mode& operator=(const Mode& other);

    // [OOPS CONCEPT: Unit 1 - Move Constructor (Move Semantics - noexcept)]
    Mode(Mode&& other) noexcept;

    // [OOPS CONCEPT: Unit 1 - Move Assignment Operator (noexcept)]
    Mode& operator=(Mode&& other) noexcept;

    // [OOPS CONCEPT: Unit 1 - Destructor]
    ~Mode();

    // [OOPS CONCEPT: Unit 1 - Static Member Function]
    // Accessible without creating an instance: Mode::getTotalModesCount()
    static int getTotalModesCount();

    // [OOPS CONCEPT: Unit 1 - Const Member Functions & Accessors using "this"]
    const std::string& getId() const { return this->id; }
    const std::string& getName() const { return this->name; }
    const std::string& getIcon() const { return this->icon; }
    const std::string& getDescription() const { return this->description; }
    const std::string& getColor() const { return this->color; }
    const std::vector<std::unique_ptr<Task>>& getTasks() const { return this->tasks; }

    // [OOPS CONCEPT: Unit 1 - Fluent Setters (Method Chaining via "this" pointer)]
    Mode& setId(const std::string& id);
    Mode& setName(const std::string& name);
    Mode& setIcon(const std::string& icon);
    Mode& setDescription(const std::string& description);
    Mode& setColor(const std::string& color);

    // ========================================================================
    // [OOPS CONCEPT: Unit 3 - Operator Overloading]
    // ========================================================================
    
    // [OOPS CONCEPT: Overloaded operator+= to append tasks to a mode]
    Mode& operator+=(std::unique_ptr<Task> task);

    // [OOPS CONCEPT: Overloaded operator== to compare modes by ID]
    bool operator==(const Mode& other) const;

    // [OOPS CONCEPT: Overloaded operator[] for bounds-checked indexed task access]
    const Task& operator[](size_t index) const;

    // [OOPS CONCEPT: Unit 2 - Dynamic Polymorphic Batch Launch]
    void launch() const;

    // Serialization methods
    JsonValue toJson() const;
    static Mode fromJson(const JsonValue& j);

    // ========================================================================
    // [OOPS CONCEPT: Unit 1 & 3 - Friend Function and Friend Class]
    // ========================================================================
    
    // [OOPS CONCEPT: Friend Function for Stream Insertion (operator<<)]
    friend std::ostream& operator<<(std::ostream& os, const Mode& mode);

    // [OOPS CONCEPT: Friend Class granting direct access to private members]
    friend class ConfigLoader;
};

#endif // MODE_H
