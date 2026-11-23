// ============================================================================
// FILE: Mode.cpp
// 1. PURPOSE:
//    Implements constructors, destructors, copy/move semantics, operator overloads,
//    and task management methods for Mode instances.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Static Member Variable & Function, Default/Parameterized Constructors,
//              Copy Constructor, Move Constructor (noexcept), Destructor,
//              "this" Pointer (disambiguation and fluent method chaining)
//    - Unit 2: Deep-copy polymorphism via clone() in copy constructor & assignment
//    - Unit 3: Operator Overloading (+= for task addition, == for identity equality,
//              [] for indexed task lookup, << for stream insertion)
// ============================================================================

#include "Mode.h"
#include <stdexcept>

// ============================================================================
// [OOPS CONCEPT: Unit 1 - Static Member Variable Initialization]
// Must be defined in file scope outside class declaration.
// ============================================================================
int Mode::totalModesCount = 0;

// [OOPS CONCEPT: Unit 1 - Static Member Function Definition]
int Mode::getTotalModesCount() {
    return totalModesCount;
}

// [OOPS CONCEPT: Unit 1 - Default Constructor]
Mode::Mode() 
    : id(""), name(""), icon(""), description(""), color("#7B61FF") {
    totalModesCount++;
}

// [OOPS CONCEPT: Unit 1 - Parameterized Constructor]
Mode::Mode(const std::string& id, const std::string& name, 
           const std::string& icon, const std::string& description, 
           const std::string& color)
    : id(id), name(name), icon(icon), description(description), color(color) {
    totalModesCount++;
}

// ============================================================================
// [OOPS CONCEPT: Unit 1 & 2 - Deep Copying Copy Constructor]
// Utilizes virtual clone() (Prototype Pattern) to avoid C++ Object Slicing!
// ============================================================================
Mode::Mode(const Mode& other)
    : id(other.id), name(other.name), icon(other.icon), 
      description(other.description), color(other.color) {
    totalModesCount++;
    for (const auto& t : other.tasks) {
        if (t) {
            this->tasks.push_back(t->clone()); // Deep copy via clone()
        }
    }
}

// ============================================================================
// [OOPS CONCEPT: Unit 1 & 3 - Copy Assignment Operator (operator=)]
// Checks for self-assignment (this != &other) and deep-copies tasks.
// ============================================================================
Mode& Mode::operator=(const Mode& other) {
    if (this != &other) { // Guard against self-assignment using "this"
        this->id = other.id;
        this->name = other.name;
        this->icon = other.icon;
        this->description = other.description;
        this->color = other.color;
        this->tasks.clear();
        for (const auto& t : other.tasks) {
            if (t) {
                this->tasks.push_back(t->clone());
            }
        }
    }
    return *this;
}

// ============================================================================
// [OOPS CONCEPT: Unit 1 - Move Constructor (Modern C++ Move Semantics)]
// ============================================================================
Mode::Mode(Mode&& other) noexcept
    : id(std::move(other.id)), name(std::move(other.name)), 
      icon(std::move(other.icon)), description(std::move(other.description)), 
      color(std::move(other.color)), tasks(std::move(other.tasks)) {
    totalModesCount++;
}

// [OOPS CONCEPT: Unit 1 - Move Assignment Operator]
Mode& Mode::operator=(Mode&& other) noexcept {
    if (this != &other) {
        this->id = std::move(other.id);
        this->name = std::move(other.name);
        this->icon = std::move(other.icon);
        this->description = std::move(other.description);
        this->color = std::move(other.color);
        this->tasks = std::move(other.tasks);
    }
    return *this;
}

// [OOPS CONCEPT: Unit 1 - Destructor]
Mode::~Mode() {
    totalModesCount--;
}

// ============================================================================
// [OOPS CONCEPT: Unit 1 - "this" Pointer Fluent Method Chaining]
// Returning *this by reference allows: mode.setName("DSA").setColor("#3B82F6");
// ============================================================================
Mode& Mode::setId(const std::string& id) {
    this->id = id;
    return *this;
}

Mode& Mode::setName(const std::string& name) {
    this->name = name;
    return *this;
}

Mode& Mode::setIcon(const std::string& icon) {
    this->icon = icon;
    return *this;
}

Mode& Mode::setDescription(const std::string& description) {
    this->description = description;
    return *this;
}

Mode& Mode::setColor(const std::string& color) {
    this->color = color;
    return *this;
}

// ============================================================================
// [OOPS CONCEPT: Unit 3 - Operator Overloading]
// ============================================================================

// [Overloading operator+= to append tasks to a mode]
Mode& Mode::operator+=(std::unique_ptr<Task> task) {
    if (task) {
        this->tasks.push_back(std::move(task));
    }
    return *this;
}

// [Overloading operator== to compare modes by unique ID]
bool Mode::operator==(const Mode& other) const {
    return this->id == other.id;
}

// [Overloading operator[] for bounds-checked indexed task access]
const Task& Mode::operator[](size_t index) const {
    if (index >= this->tasks.size()) {
        throw std::out_of_range("Task index out of range in Mode::operator[]");
    }
    return *(this->tasks[index]);
}

// [OOPS CONCEPT: Unit 2 - Dynamic Polymorphism via vtable dynamic dispatch]
void Mode::launch() const {
    std::cout << "\n========================================\n";
    std::cout << "Launching Mode: " << this->name << " (" << this->id << ")\n";
    std::cout << "========================================\n";
    for (size_t i = 0; i < this->tasks.size(); ++i) {
        if (this->tasks[i]) {
            std::cout << "[" << (i + 1) << "/" << this->tasks.size() << "] ";
            // Dynamic Binding: calls LinkTask, FolderTask, or AppTask execute()
            this->tasks[i]->execute();
        }
    }
}

// Serialize to JsonValue
JsonValue Mode::toJson() const {
    JsonValue j;
    j["id"] = this->id;
    j["name"] = this->name;
    j["icon"] = this->icon;
    j["description"] = this->description;
    j["color"] = this->color;

    JsonValue tasksArray(std::vector<JsonValue>{});
    for (const auto& t : this->tasks) {
        if (t) {
            tasksArray.push_back(t->toJson());
        }
    }
    j["tasks"] = tasksArray;
    return j;
}

// Deserialize from JsonValue
Mode Mode::fromJson(const JsonValue& j) {
    Mode mode;
    mode.setId(j["id"].asString());
    mode.setName(j["name"].asString());
    mode.setIcon(j["icon"].asString(""));
    mode.setDescription(j["description"].asString());
    mode.setColor(j["color"].asString("#7B61FF"));

    if (j.hasKey("tasks") && j["tasks"].isArray()) {
        const auto& arr = j["tasks"].asArray();
        for (const auto& taskJson : arr) {
            std::string type = taskJson["type"].asString("link");
            std::string name = taskJson["name"].asString();
            std::string target = taskJson["target"].asString();
            std::string args = taskJson["args"].asString("");
            mode += Task::create(type, name, target, args);
        }
    }
    return mode;
}

// [OOPS CONCEPT: Unit 1 & 3 - Friend Function: Stream Insertion (operator<<)]
std::ostream& operator<<(std::ostream& os, const Mode& mode) {
    os << "Mode: " << mode.name << " [" << mode.id << "] " 
       << "(Tasks: " << mode.tasks.size() << ", Color: " << mode.color << ")";
    return os;
}
