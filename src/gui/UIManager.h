#ifndef UIMANAGER_H
#define UIMANAGER_H

#include "UIComponent.h"
#include "HeaderView.h"
#include "ModeCardView.h"
#include "Modals.h"
#include "ToastNotification.h"
#include "../ConfigLoader.h"
#include <vector>
#include <memory>
#include <string>

// ============================================================================
// Classes & Objects + OOP Architecture: UIManager coordinating all UI components
// ============================================================================
class UIManager {
private:
    ConfigLoader& configLoader;
    HeaderView headerView;
    std::vector<std::unique_ptr<ModeCardView>> cardViews;
    SettingsModalView settingsModal;
    EditModeModalView editModal;
    ToastNotification toast;
    std::vector<std::unique_ptr<UIComponent>> auxiliaryComponents;

public:
    explicit UIManager(ConfigLoader& loader);

    void refreshModes();
    void renderAll();

    // ========================================================================
    // Operator Overloading: += to attach dynamic UI components
    // ========================================================================
    UIManager& operator+=(std::unique_ptr<UIComponent> component);

    // Fluent setter using "this" pointer
    UIManager& showNotification(const std::string& message);

    HeaderView& getHeader() { return this->headerView; }
    SettingsModalView& getSettingsModal() { return this->settingsModal; }
    EditModeModalView& getEditModal() { return this->editModal; }
    ToastNotification& getToast() { return this->toast; }
};

#endif // UIMANAGER_H
