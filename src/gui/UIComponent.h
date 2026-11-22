#ifndef UICOMPONENT_H
#define UICOMPONENT_H

#include <string>
#include <iostream>

// ============================================================================
// Inheritance & Polymorphism: Abstract Base Class for all GUI Views/Widgets
// ============================================================================
class UIComponent {
protected:
    std::string id;
    bool isVisible;

public:
    explicit UIComponent(const std::string& id) 
        : id(id), isVisible(true) {}
        
    virtual ~UIComponent() = default; // Virtual Destructor

    // Pure Virtual Function: dynamic dispatch at runtime
    virtual void render() = 0;

    // Const getters using "this" pointer
    bool getVisible() const { return this->isVisible; }
    void setVisible(bool v) { this->isVisible = v; }
    const std::string& getId() const { return this->id; }

    // Friend function: Stream insertion operator for UI components
    friend std::ostream& operator<<(std::ostream& os, const UIComponent& comp) {
        os << "[UIComponent: " << comp.id << " | Visible: " << (comp.isVisible ? "true" : "false") << "]";
        return os;
    }
};

// ============================================================================
// Templates: Generic type checker for polymorphic UI components
// ============================================================================
template<typename TargetType>
bool isComponentType(const UIComponent* comp) {
    return dynamic_cast<const TargetType*>(comp) != nullptr;
}

#endif // UICOMPONENT_H
