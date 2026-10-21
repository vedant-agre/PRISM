#include "Mode.h"
#include <stdexcept>

// Static member initialization
int Mode::totalModesCount = 0;

int Mode::getTotalModesCount() {
    return totalModesCount;
}

// Default Constructor
Mode::Mode() 
    : id(""), name(""), icon("📌"), description(""), color("#7B61FF") {
    totalModesCount++;
}

// Parameterized Constructor
Mode::Mode(const std::string& id, const std::string& name, 
           const std::string& icon, const std::string& description, 
           const std::string& color)
    : id(id), name(name), icon(icon), description(description), color(color) {
    totalModesCount++;
}

// Copy Constructor (Deep copy of tasks)
Mode::Mode(const Mode& other)
    : id(other.id), name(other.name), icon(other.icon), 
      description(other.description), color(other.color) {
    totalModesCount++;
    for (const auto& t : other.tasks) {
        if (t) {
            this->tasks.push_back(Task::create(t->getTypeString(), t->getName(), t->getTarget()));
        }
    }
}

// Copy Assignment Operator
Mode& Mode::operator=(const Mode& other) {
    if (this != &other) { // Use of "this" pointer
        this->id = other.id;
        this->name = other.name;
        this->icon = other.icon;
        this->description = other.description;
        this->color = other.color;
        this->tasks.clear();
        for (const auto& t : other.tasks) {
            if (t) {
                this->tasks.push_back(Task::create(t->getTypeString(), t->getName(), t->getTarget()));
            }
        }
    }
    return *this;
}

// Move Constructor
Mode::Mode(Mode&& other) noexcept
    : id(std::move(other.id)), name(std::move(other.name)), 
      icon(std::move(other.icon)), description(std::move(other.description)), 
      color(std::move(other.color)), tasks(std::move(other.tasks)) {
    totalModesCount++;
}

// Move Assignment Operator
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

// Destructor
Mode::~Mode() {
    totalModesCount--;
}

// Fluent Setters utilizing "this" pointer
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

// Operator Overloading: += for adding tasks
Mode& Mode::operator+=(std::unique_ptr<Task> task) {
    if (task) {
        this->tasks.push_back(std::move(task));
    }
    return *this;
}

// Operator Overloading: == for comparing modes by id
bool Mode::operator==(const Mode& other) const {
    return this->id == other.id;
}

// Operator Overloading: [] for accessing tasks
const Task& Mode::operator[](size_t index) const {
    if (index >= this->tasks.size()) {
        throw std::out_of_range("Task index out of range in Mode::operator[]");
    }
    return *(this->tasks[index]);
}

// Launch all tasks polymorphically
void Mode::launch() const {
    std::cout << "\n========================================\n";
    std::cout << "Launching Mode: " << this->name << " (" << this->id << ")\n";
    std::cout << "========================================\n";
    for (size_t i = 0; i < this->tasks.size(); ++i) {
        if (this->tasks[i]) {
            std::cout << "[" << (i + 1) << "/" << this->tasks.size() << "] ";
            // Dynamic dispatch / Polymorphic call:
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
    mode.setIcon(j["icon"].asString("📌"));
    mode.setDescription(j["description"].asString());
    mode.setColor(j["color"].asString("#7B61FF"));

    if (j.hasKey("tasks") && j["tasks"].isArray()) {
        const auto& arr = j["tasks"].asArray();
        for (const auto& taskJson : arr) {
            std::string type = taskJson["type"].asString("link");
            std::string name = taskJson["name"].asString();
            std::string target = taskJson["target"].asString();
            mode += Task::create(type, name, target);
        }
    }
    return mode;
}

// Friend Function: Stream insertion operator
std::ostream& operator<<(std::ostream& os, const Mode& mode) {
    os << "Mode: " << mode.name << " [" << mode.id << "] " 
       << "(Icon: " << mode.icon << ", Tasks: " << mode.tasks.size() << ")";
    return os;
}
