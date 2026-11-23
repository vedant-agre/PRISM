// ============================================================================
// FILE: UIViews.h
// 1. PURPOSE:
//    Consolidates the pure C++ desktop UI component framework: defines the abstract
//    UIComponent base class, derived view widgets (HeaderView, ModeCardView,
//    SettingsModalView, EditModeModalView, ToastNotification), and UIManager.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Classes & Objects, Encapsulation, "this" Pointer Method Chaining
//    - Unit 2: Abstract Base Class (UIComponent), Pure Virtual Function (render),
//              Runtime Polymorphism (dynamic dispatch across UI hierarchy),
//              Virtual Destructor, Inheritance Types (Single & Hierarchical)
//    - Unit 3: STL Vector of Polymorphic Pointers (std::vector<std::unique_ptr<UIComponent>>),
//              Operator Overloading (operator<< for component identification)
// ============================================================================

#ifndef UIVIEWS_H
#define UIVIEWS_H

#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include <cstring>
#include <cmath>
#include <windows.h>
#include "../core/Task.h"
#include "../core/Mode.h"
#include "../core/TaskRunner.h"
#include "../core/ConfigLoader.h"
#include "../core/Utils.h"
#include "../imgui/imgui.h"

// Helper to convert hex color strings (#3B82F6) to ImVec4
inline ImVec4 ColorFromHex(const std::string& hex, float alpha = 1.0f) {
    if (hex.empty() || hex[0] != '#' || hex.size() < 7) {
        return ImVec4(0.23f, 0.51f, 0.96f, alpha);
    }
    int r, g, b;
    std::stringstream ss;
    ss << std::hex << hex.substr(1, 2);
    ss >> r;
    ss.clear();
    ss << std::hex << hex.substr(3, 2);
    ss >> g;
    ss.clear();
    ss << std::hex << hex.substr(5, 2);
    ss >> b;
    return ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, alpha);
}

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Abstract Base Class for UI Component Hierarchy]
// Enforces pure virtual render() across all desktop GUI views and widgets.
// ============================================================================
class UIComponent {
protected:
    std::string id;
    bool isVisible;

public:
    explicit UIComponent(const std::string& id) 
        : id(id), isVisible(true) {}
        
    // [OOPS CONCEPT: Unit 2 - Virtual Destructor]
    virtual ~UIComponent() = default;

    // [OOPS CONCEPT: Unit 2 - Pure Virtual Function (Runtime Dynamic Binding)]
    virtual void render() = 0;

    bool getVisible() const { return this->isVisible; }
    void setVisible(bool v) { this->isVisible = v; }
    const std::string& getId() const { return this->id; }

    // [OOPS CONCEPT: Unit 1 & 3 - Friend Function: Stream Insertion Operator Overloading]
    friend std::ostream& operator<<(std::ostream& os, const UIComponent& comp) {
        os << "[UIComponent: " << comp.id << " | Visible: " << (comp.isVisible ? "true" : "false") << "]";
        return os;
    }
};

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Derived Class: HeaderView]
// Renders the top title bar, greeting, and Settings button.
// ============================================================================
class HeaderView : public UIComponent {
private:
    std::string username;
    bool settingsRequested;

public:
    explicit HeaderView(const std::string& username)
        : UIComponent("header_view"), username(username), settingsRequested(false) {}

    void setUsername(const std::string& user) { this->username = user; }
    bool isSettingsRequested() {
        bool req = this->settingsRequested;
        this->settingsRequested = false;
        return req;
    }

    void render() override {
        ImGui::Spacing();
        float windowWidth = ImGui::GetContentRegionAvail().x;

        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        ImGui::SetWindowFontScale(1.5f);
        ImGui::Text("PRISM");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleColor();

        ImGui::SameLine(windowWidth - 95.0f);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.16f, 0.18f, 0.23f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.25f, 0.32f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.28f, 0.32f, 0.40f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(12.0f, 6.0f));

        if (ImGui::Button("Settings")) {
            this->settingsRequested = true;
        }

        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(3);

        ImGui::Spacing();
        std::string greeting = Utils::getGreeting();
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.92f, 0.94f, 0.97f, 1.0f));
        ImGui::SetWindowFontScale(1.15f);
        ImGui::Text("%s", greeting.c_str());
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleColor();

        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.52f, 0.56f, 0.64f, 1.0f));
        ImGui::Text("Select a workspace mode to launch.");
        ImGui::PopStyleColor();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
    }
};

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Derived Class: ModeCardView]
// Renders workspace mode cards with action chips and prominent Launch All button.
// ============================================================================
class ModeCardView : public UIComponent {
private:
    Mode mode;
    bool launchRequested;
    int clickedTaskIndex;

public:
    explicit ModeCardView(const Mode& m)
        : UIComponent("card_" + m.getId()), mode(m), 
          launchRequested(false), clickedTaskIndex(-1) {}

    const Mode& getMode() const { return this->mode; }

    bool isLaunchRequested() {
        bool req = this->launchRequested;
        this->launchRequested = false;
        return req;
    }

    int getAndClearClickedTaskIndex() {
        int idx = this->clickedTaskIndex;
        this->clickedTaskIndex = -1;
        return idx;
    }

    void render() override {
        ImVec4 accentColor = ColorFromHex(this->mode.getColor(), 0.90f);

        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.10f, 0.11f, 0.14f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.20f, 0.22f, 0.28f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(16.0f, 16.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(6.0f, 6.0f));

        std::string childId = "##card_" + this->mode.getId();
        float cardWidth = 340.0f;
        float cardHeight = 265.0f;

        if (ImGui::BeginChild(childId.c_str(), ImVec2(cardWidth, cardHeight), true, ImGuiWindowFlags_NoScrollbar)) {
            // Mode Name
            ImGui::SetWindowFontScale(1.18f);
            ImGui::TextColored(ImVec4(0.96f, 0.97f, 1.0f, 1.0f), "%s", this->mode.getName().c_str());
            ImGui::SetWindowFontScale(1.0f);

            // Mode Description
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.58f, 0.66f, 1.0f));
            if (!this->mode.getDescription().empty()) {
                ImGui::TextWrapped("%s", this->mode.getDescription().c_str());
            } else {
                ImGui::TextDisabled("No description");
            }
            ImGui::PopStyleColor();

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            // Action tags container
            ImGui::BeginChild(("##chips_" + this->mode.getId()).c_str(), ImVec2(0, 85.0f), false, ImGuiWindowFlags_NoScrollbar);
            const auto& tasks = this->mode.getTasks();
            for (size_t i = 0; i < tasks.size(); ++i) {
                if (!tasks[i]) continue;
                std::string typeStr = tasks[i]->getTypeString();
                std::string prefix = "[URL]";
                if (typeStr == "folder") prefix = "[DIR]";
                else if (typeStr == "app") prefix = "[APP]";

                std::string badgeText = prefix + " " + tasks[i]->getName();
                
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.15f, 0.16f, 0.22f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.25f, 0.35f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.18f, 0.20f, 0.28f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.85f, 0.88f, 0.95f, 1.0f));
                ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8.0f, 4.0f));

                std::string btnId = badgeText + "##" + std::to_string(i);
                if (ImGui::Button(btnId.c_str())) {
                    this->clickedTaskIndex = static_cast<int>(i);
                }
                if (ImGui::IsItemHovered()) {
                    std::string tip = tasks[i]->getTarget();
                    std::string a = tasks[i]->getArgs();
                    if (!a.empty()) {
                        tip += " [" + a + "]";
                    }
                    ImGui::SetTooltip("%s", tip.c_str());
                }

                ImGui::PopStyleVar(2);
                ImGui::PopStyleColor(4);

                if (i + 1 < tasks.size()) {
                    if (ImGui::GetContentRegionAvail().x > 140.0f) {
                        ImGui::SameLine();
                    }
                }
            }
            ImGui::EndChild();

            // Bottom Launch All Button - Anchored at bottom of card
            float btnHeight = 36.0f;
            ImGui::SetCursorPos(ImVec2(16.0f, cardHeight - 16.0f - btnHeight));

            ImGui::PushStyleColor(ImGuiCol_Button, accentColor);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(accentColor.x * 1.15f, accentColor.y * 1.15f, accentColor.z * 1.15f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(accentColor.x * 0.90f, accentColor.y * 0.90f, accentColor.z * 0.90f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);

            size_t taskCount = tasks.size();
            std::string launchBtnText = (taskCount == 1)
                ? "Launch (1 Task)"
                : "Launch All (" + std::to_string(taskCount) + " Tasks)";

            if (ImGui::Button(launchBtnText.c_str(), ImVec2(cardWidth - 32.0f, btnHeight))) {
                this->launchRequested = true;
            }

            ImGui::PopStyleVar();
            ImGui::PopStyleColor(4);
        }
        ImGui::EndChild();

        ImGui::PopStyleVar(4);
        ImGui::PopStyleColor(2);
    }
};

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Derived Class: ToastNotification]
// Renders animated floating status notifications.
// ============================================================================
class ToastNotification : public UIComponent {
private:
    std::string message;
    float remainingTime;
    bool active;

public:
    ToastNotification() 
        : UIComponent("toast_notification"), message(""), remainingTime(0.0f), active(false) {}

    void show(const std::string& msg, float duration = 2.5f) {
        this->message = msg;
        this->remainingTime = duration;
        this->active = true;
    }

    void render() override {
        if (!this->active || this->remainingTime <= 0.0f) {
            this->active = false;
            return;
        }

        ImGuiIO& io = ImGui::GetIO();
        this->remainingTime -= io.DeltaTime;

        ImVec2 viewportSize = io.DisplaySize;
        float windowWidth = 300.0f;
        float windowHeight = 44.0f;
        ImVec2 toastPos(viewportSize.x - windowWidth - 20.0f, viewportSize.y - windowHeight - 20.0f);

        ImGui::SetNextWindowPos(toastPos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(windowWidth, windowHeight), ImGuiCond_Always);

        ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | 
                                 ImGuiWindowFlags_AlwaysAutoResize | 
                                 ImGuiWindowFlags_NoSavedSettings | 
                                 ImGuiWindowFlags_NoFocusOnAppearing | 
                                 ImGuiWindowFlags_NoNav | 
                                 ImGuiWindowFlags_NoMove;

        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.12f, 0.13f, 0.17f, 0.96f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.24f, 0.28f, 0.38f, 0.90f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 6.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);

        if (ImGui::Begin("##Toast", nullptr, flags)) {
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 2.0f);
            ImGui::TextColored(ImVec4(0.92f, 0.94f, 0.97f, 1.0f), "%s", this->message.c_str());
        }
        ImGui::End();

        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(2);
    }
};

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Derived Class: SettingsModalView]
// Manages startup registry options, desktop shortcut creation, and mode editing.
// ============================================================================
class SettingsModalView : public UIComponent {
private:
    ConfigLoader& configLoader;
    bool open;
    bool requestAddMode;
    std::string editModeId;
    std::string messageToast;

public:
    explicit SettingsModalView(ConfigLoader& loader)
        : UIComponent("settings_modal"), configLoader(loader), 
          open(false), requestAddMode(false), editModeId(""), messageToast("") {}

    void openModal() { this->open = true; }
    void closeModal() { this->open = false; }
    bool isOpen() const { return this->open; }

    bool hasRequestedAddMode() {
        bool req = this->requestAddMode;
        this->requestAddMode = false;
        return req;
    }

    std::string getRequestedEditModeId() {
        std::string id = this->editModeId;
        this->editModeId = "";
        return id;
    }

    std::string getAndClearToast() {
        std::string t = this->messageToast;
        this->messageToast = "";
        return t;
    }

    void render() override {
        if (!this->open) return;

        ImGui::OpenPopup("Settings & Modes##Modal");

        ImVec2 center = ImGui::GetMainViewport()->GetCenter();
        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(520, 500), ImGuiCond_Appearing);

        ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.09f, 0.10f, 0.13f, 0.98f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.20f, 0.22f, 0.28f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24, 20));

        if (ImGui::BeginPopupModal("Settings & Modes##Modal", &this->open, ImGuiWindowFlags_NoResize)) {
            JsonValue settings = this->configLoader.getSettings();
            bool startup = settings["startup"].asBool(false);
            bool minimize = settings["minimize_on_launch"].asBool(false);

            // Startup Toggle
            if (ImGui::Checkbox("Launch at Windows startup", &startup)) {
                settings["startup"] = startup;
                this->configLoader.updateSettings(settings);
                char exePath[MAX_PATH];
                GetModuleFileNameA(NULL, exePath, MAX_PATH);
                Utils::setStartupRegistry(startup, exePath);
                this->messageToast = startup ? "Enabled startup on boot." : "Disabled startup on boot.";
            }

            // Real-time Windows Registry status and verification button
            bool isReg = Utils::isStartupRegistryEnabled();
            ImGui::SameLine();
            if (isReg) {
                ImGui::TextColored(ImVec4(0.25f, 0.85f, 0.45f, 1.0f), "[Registered in Windows]");
                ImGui::SameLine();
                if (ImGui::SmallButton("Test Launch")) {
                    if (Utils::testStartupLaunch()) {
                        this->messageToast = "Startup registry test: Launch succeeded!";
                    } else {
                        this->messageToast = "Startup test failed: check registry entry.";
                    }
                }
            } else {
                ImGui::TextColored(ImVec4(0.50f, 0.52f, 0.60f, 1.0f), "[Not registered]");
            }

            ImGui::Spacing();

            // Minimize Toggle
            if (ImGui::Checkbox("Minimize after launching a mode", &minimize)) {
                settings["minimize_on_launch"] = minimize;
                this->configLoader.updateSettings(settings);
                this->messageToast = "Settings updated.";
            }

            ImGui::Spacing();

            // Create Desktop Shortcut Button
            if (ImGui::Button("Create Desktop Shortcut", ImVec2(200, 30))) {
                char exePath[MAX_PATH];
                GetModuleFileNameA(NULL, exePath, MAX_PATH);
                if (Utils::createDesktopShortcut(exePath, "PRISM")) {
                    this->messageToast = "Shortcut created on Desktop.";
                } else {
                    this->messageToast = "Failed to create shortcut.";
                }
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            // Modes Management Section Header
            ImGui::TextColored(ImVec4(0.95f, 0.96f, 0.98f, 1.0f), "Configured Modes");
            ImGui::SameLine(ImGui::GetWindowWidth() - 120);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.23f, 0.51f, 0.96f, 0.9f));
            if (ImGui::Button("+ Add Mode", ImVec2(96, 26))) {
                this->requestAddMode = true;
                this->open = false;
            }
            ImGui::PopStyleColor();

            ImGui::Spacing();

            // Modes List Container
            ImGui::BeginChild("##ModesListChild", ImVec2(0, 190), true);
            std::vector<Mode> modes = this->configLoader.getModes();
            for (size_t i = 0; i < modes.size(); ++i) {
                const auto& m = modes[i];
                ImGui::PushID(static_cast<int>(i));

                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4.0f);
                ImGui::Text("%s", m.getName().c_str());

                ImGui::SameLine(ImGui::GetWindowWidth() - 150);
                if (ImGui::Button("Edit", ImVec2(55, 24))) {
                    this->editModeId = m.getId();
                    this->open = false;
                }

                ImGui::SameLine();
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.45f, 0.15f, 0.15f, 0.8f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.65f, 0.20f, 0.20f, 1.0f));
                if (ImGui::Button("Delete", ImVec2(55, 24))) {
                    this->configLoader.deleteMode(m.getId());
                    this->messageToast = "Deleted: " + m.getName();
                }
                ImGui::PopStyleColor(2);

                ImGui::PopID();
                if (i + 1 < modes.size()) ImGui::Separator();
            }
            ImGui::EndChild();

            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::Button("Close", ImVec2(-1, 32))) {
                this->open = false;
            }

            ImGui::EndPopup();
        }

        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(2);
    }
};

// ============================================================================
// [OOPS CONCEPT: Unit 2 - Derived Class: EditModeModalView]
// Mode creation/editor modal supporting application dropdowns and directory parameters.
// ============================================================================
class EditModeModalView : public UIComponent {
private:
    ConfigLoader& configLoader;
    bool open;
    bool isNewMode;
    std::string modeId;
    char nameBuf[128];
    char descBuf[256];
    std::string selectedColor;

    struct ActionRow {
        int typeIndex; // 0=Link, 1=Folder, 2=App
        char name[128];
        char target[512];
        char args[512];
        int appComboIndex;
    };
    std::vector<ActionRow> actions;
    std::vector<Utils::AppInfo> cachedApps;
    std::string messageToast;

public:
    explicit EditModeModalView(ConfigLoader& loader)
        : UIComponent("edit_mode_modal"), configLoader(loader), 
          open(false), isNewMode(true), modeId(""), selectedColor("#3B82F6") {
        std::memset(nameBuf, 0, sizeof(nameBuf));
        std::memset(descBuf, 0, sizeof(descBuf));
        this->cachedApps = Utils::getInstalledApps();
    }

    void openForNew() {
        this->isNewMode = true;
        this->modeId = "";
        std::memset(nameBuf, 0, sizeof(nameBuf));
        std::memset(descBuf, 0, sizeof(descBuf));
        this->selectedColor = "#3B82F6";
        this->actions.clear();

        ActionRow row;
        row.typeIndex = 0;
        std::strcpy(row.name, "");
        std::strcpy(row.target, "");
        std::strcpy(row.args, "");
        row.appComboIndex = 0;
        this->actions.push_back(row);

        this->open = true;
    }

    void openForEdit(const Mode& m) {
        this->isNewMode = false;
        this->modeId = m.getId();
        std::strncpy(nameBuf, m.getName().c_str(), sizeof(nameBuf) - 1);
        nameBuf[sizeof(nameBuf) - 1] = '\0';
        std::strncpy(descBuf, m.getDescription().c_str(), sizeof(descBuf) - 1);
        descBuf[sizeof(descBuf) - 1] = '\0';
        this->selectedColor = m.getColor();
        this->actions.clear();

        const auto& tasks = m.getTasks();
        for (const auto& t : tasks) {
            if (!t) continue;
            ActionRow row;
            std::string typeStr = t->getTypeString();
            if (typeStr == "folder") row.typeIndex = 1;
            else if (typeStr == "app") row.typeIndex = 2;
            else row.typeIndex = 0;

            std::strncpy(row.name, t->getName().c_str(), sizeof(row.name) - 1);
            row.name[sizeof(row.name) - 1] = '\0';
            std::strncpy(row.target, t->getTarget().c_str(), sizeof(row.target) - 1);
            row.target[sizeof(row.target) - 1] = '\0';
            std::strncpy(row.args, t->getArgs().c_str(), sizeof(row.args) - 1);
            row.args[sizeof(row.args) - 1] = '\0';
            row.appComboIndex = 0;

            if (row.typeIndex == 2) {
                std::string tTarget = t->getTarget();
                std::string tName = t->getName();
                bool matched = false;
                for (size_t a = 0; a < this->cachedApps.size(); ++a) {
                    if (this->cachedApps[a].target == tTarget || 
                        this->cachedApps[a].displayName == tName) {
                        row.appComboIndex = static_cast<int>(a);
                        matched = true;
                        break;
                    }
                }
                if (!matched) {
                    std::string tLow = tTarget;
                    for (char& c : tLow) c = std::tolower(c);
                    for (size_t a = 0; a < this->cachedApps.size(); ++a) {
                        std::string aLow = this->cachedApps[a].target;
                        for (char& c : aLow) c = std::tolower(c);
                        if (tLow.find(aLow) != std::string::npos || aLow.find(tLow) != std::string::npos) {
                            row.appComboIndex = static_cast<int>(a);
                            matched = true;
                            break;
                        }
                    }
                }
                if (!matched) {
                    row.appComboIndex = static_cast<int>(this->cachedApps.size());
                }
            }

            this->actions.push_back(row);
        }
        if (this->actions.empty()) {
            ActionRow row;
            row.typeIndex = 0;
            std::strcpy(row.name, "");
            std::strcpy(row.target, "");
            std::strcpy(row.args, "");
            row.appComboIndex = 0;
            this->actions.push_back(row);
        }

        this->open = true;
    }

    std::string getAndClearToast() {
        std::string t = this->messageToast;
        this->messageToast = "";
        return t;
    }

    void render() override {
        if (!this->open) return;

        std::string popupTitle = (this->isNewMode ? "New Mode" : "Edit Mode - " + std::string(nameBuf)) + "##Modal";
        ImGui::OpenPopup(popupTitle.c_str());

        ImVec2 center = ImGui::GetMainViewport()->GetCenter();
        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(660, 560), ImGuiCond_Appearing);

        ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.09f, 0.10f, 0.13f, 0.98f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.24f, 0.27f, 0.35f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24, 20));

        if (ImGui::BeginPopupModal(popupTitle.c_str(), &this->open, ImGuiWindowFlags_NoResize)) {
            ImGui::Text("Mode Name");
            ImGui::InputText("##ModeName", this->nameBuf, sizeof(this->nameBuf));

            ImGui::Spacing();
            ImGui::Text("Description");
            ImGui::InputText("##ModeDesc", this->descBuf, sizeof(this->descBuf));

            ImGui::Spacing();
            ImGui::Text("Accent Color");
            const char* colors[] = { "#3B82F6", "#10B981", "#EF4444", "#F59E0B", "#8B5CF6", "#06B6D4", "#6B7280", "#6366F1" };
            for (int i = 0; i < 8; ++i) {
                ImVec4 c = ColorFromHex(colors[i]);
                ImGui::PushStyleColor(ImGuiCol_Button, c);
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(c.x * 1.15f, c.y * 1.15f, c.z * 1.15f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, c);
                ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);

                std::string btnLabel = (this->selectedColor == colors[i]) ? "X##" : "##";
                btnLabel += std::to_string(i);

                if (ImGui::Button(btnLabel.c_str(), ImVec2(24, 24))) {
                    this->selectedColor = colors[i];
                }
                ImGui::PopStyleVar();
                ImGui::PopStyleColor(3);

                if (i + 1 < 8) ImGui::SameLine();
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Actions");
            ImGui::SameLine(ImGui::GetWindowWidth() - 130);
            if (ImGui::Button("+ Add Action", ImVec2(105, 24))) {
                ActionRow newRow;
                newRow.typeIndex = 0;
                std::strcpy(newRow.name, "");
                std::strcpy(newRow.target, "");
                std::strcpy(newRow.args, "");
                newRow.appComboIndex = 0;
                this->actions.push_back(newRow);
            }

            ImGui::BeginChild("##ActionsList", ImVec2(0, 200), true);
            const char* typeNames[] = { "Link / URL", "Folder", "Application" };
            int rowToDelete = -1;

            for (size_t i = 0; i < this->actions.size(); ++i) {
                ImGui::PushID(static_cast<int>(i));

                ImGui::SetNextItemWidth(115.0f);
                int oldType = this->actions[i].typeIndex;
                if (ImGui::Combo("##type", &this->actions[i].typeIndex, typeNames, 3)) {
                    if (this->actions[i].typeIndex == 2 && oldType != 2) {
                        if (this->actions[i].appComboIndex >= 0 && this->actions[i].appComboIndex < (int)this->cachedApps.size()) {
                            std::strncpy(this->actions[i].name, this->cachedApps[this->actions[i].appComboIndex].displayName.c_str(), sizeof(this->actions[i].name) - 1);
                            this->actions[i].name[sizeof(this->actions[i].name) - 1] = '\0';
                            std::strncpy(this->actions[i].target, this->cachedApps[this->actions[i].appComboIndex].target.c_str(), sizeof(this->actions[i].target) - 1);
                            this->actions[i].target[sizeof(this->actions[i].target) - 1] = '\0';
                        }
                    }
                }

                ImGui::SameLine();

                if (this->actions[i].typeIndex == 2) {
                    float availWidth = ImGui::GetContentRegionAvail().x - 65.0f;
                    ImGui::SetNextItemWidth(availWidth);

                    std::string previewName = "Select Application...";
                    if (this->actions[i].appComboIndex >= 0 && this->actions[i].appComboIndex < (int)this->cachedApps.size()) {
                        previewName = this->cachedApps[this->actions[i].appComboIndex].displayName;
                    } else if (this->actions[i].appComboIndex == (int)this->cachedApps.size()) {
                        previewName = "Custom Executable...";
                    }

                    if (ImGui::BeginCombo("##appSelect", previewName.c_str())) {
                        for (size_t a = 0; a < this->cachedApps.size(); ++a) {
                            bool isSel = (this->actions[i].appComboIndex == (int)a);
                            if (ImGui::Selectable(this->cachedApps[a].displayName.c_str(), isSel)) {
                                this->actions[i].appComboIndex = (int)a;
                                std::strncpy(this->actions[i].name, this->cachedApps[a].displayName.c_str(), sizeof(this->actions[i].name) - 1);
                                this->actions[i].name[sizeof(this->actions[i].name) - 1] = '\0';
                                std::strncpy(this->actions[i].target, this->cachedApps[a].target.c_str(), sizeof(this->actions[i].target) - 1);
                                this->actions[i].target[sizeof(this->actions[i].target) - 1] = '\0';
                            }
                            if (isSel) ImGui::SetItemDefaultFocus();
                        }

                        bool isCustom = (this->actions[i].appComboIndex == (int)this->cachedApps.size());
                        if (ImGui::Selectable("Custom Executable...", isCustom)) {
                            this->actions[i].appComboIndex = (int)this->cachedApps.size();
                        }
                        if (isCustom) ImGui::SetItemDefaultFocus();

                        ImGui::EndCombo();
                    }

                    ImGui::SameLine();
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.40f, 0.12f, 0.12f, 0.8f));
                    if (ImGui::Button("Remove", ImVec2(55, 24))) {
                        rowToDelete = static_cast<int>(i);
                    }
                    ImGui::PopStyleColor();

                    // Application Sub-row: Name + Folder / Arguments
                    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 15.0f);
                    ImGui::SetNextItemWidth(140.0f);
                    ImGui::InputTextWithHint("##actName", "Display Name", this->actions[i].name, sizeof(this->actions[i].name));

                    ImGui::SameLine();
                    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
                    ImGui::InputTextWithHint("##actArgs", "Open in Folder (e.g. C:\\VIT\\SEM3\\DSA)", 
                                             this->actions[i].args, sizeof(this->actions[i].args));

                    if (this->actions[i].appComboIndex == (int)this->cachedApps.size()) {
                        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 15.0f);
                        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
                        ImGui::InputTextWithHint("##custTarget", "Executable Path (e.g. app.exe or C:\\Path\\app.exe)", 
                                                 this->actions[i].target, sizeof(this->actions[i].target));
                    }
                } else {
                    ImGui::SetNextItemWidth(120.0f);
                    const char* nameHint = (this->actions[i].typeIndex == 0 ? "Name (e.g. YouTube)" : "Name (e.g. Folder)");
                    ImGui::InputTextWithHint("##actName", nameHint, this->actions[i].name, sizeof(this->actions[i].name));

                    ImGui::SameLine();
                    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 65.0f);
                    const char* targetHint = (this->actions[i].typeIndex == 0 ? "https://youtube.com" : "C:\\Folder\\Path");
                    ImGui::InputTextWithHint("##actTarget", targetHint, this->actions[i].target, sizeof(this->actions[i].target));

                    ImGui::SameLine();
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.40f, 0.12f, 0.12f, 0.8f));
                    if (ImGui::Button("Remove", ImVec2(55, 24))) {
                        rowToDelete = static_cast<int>(i);
                    }
                    ImGui::PopStyleColor();
                }

                ImGui::PopID();
                if (i + 1 < this->actions.size()) {
                    ImGui::Spacing();
                }
            }

            if (rowToDelete >= 0 && rowToDelete < static_cast<int>(this->actions.size())) {
                this->actions.erase(this->actions.begin() + rowToDelete);
            }

            ImGui::EndChild();

            ImGui::Spacing();
            ImGui::Spacing();

            // Save Mode Button
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.23f, 0.51f, 0.96f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.30f, 0.58f, 1.0f, 1.0f));
            if (ImGui::Button("Save Mode", ImVec2(-1, 36))) {
                std::string finalName = Utils::trim(this->nameBuf);
                if (!finalName.empty()) {
                    std::string id = this->modeId;
                    if (this->isNewMode || id.empty()) {
                        id = finalName;
                        for (char& c : id) {
                            if (!std::isalnum(c)) c = '_';
                            else c = std::tolower(c);
                        }
                    }

                    Mode modeToSave(id, finalName, "", 
                                   Utils::trim(this->descBuf), this->selectedColor);

                    const char* typeCodes[] = { "link", "folder", "app" };
                    for (const auto& row : this->actions) {
                        std::string aName = Utils::trim(row.name);
                        std::string aTarget = Utils::trim(row.target);
                        std::string aArgs = Utils::trim(row.args);
                        if (!aName.empty() && !aTarget.empty() && row.typeIndex >= 0 && row.typeIndex < 3) {
                            modeToSave += Task::create(typeCodes[row.typeIndex], aName, aTarget, aArgs);
                        }
                    }

                    this->configLoader.addOrUpdateMode(modeToSave);
                    this->messageToast = this->isNewMode ? "Created mode: " + finalName : "Updated mode: " + finalName;
                    this->open = false;
                }
            }
            ImGui::PopStyleColor(2);

            ImGui::EndPopup();
        }

        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(2);
    }
};

// ============================================================================
// [OOPS CONCEPT: Unit 1 & 2 - Classes & Objects: UIManager]
// Central coordinator managing polymorphic UI components and layout rendering.
// ============================================================================
class UIManager {
private:
    ConfigLoader& configLoader;
    HeaderView headerView;
    std::vector<std::unique_ptr<ModeCardView>> cardViews;
    SettingsModalView settingsModal;
    EditModeModalView editModal;
    ToastNotification toast;
    
    // [OOPS CONCEPT: Unit 2 - Heterogeneous Container of Polymorphic UI Components]
    std::vector<std::unique_ptr<UIComponent>> auxiliaryComponents;

public:
    explicit UIManager(ConfigLoader& loader)
        : configLoader(loader),
          headerView("Vedant"),
          settingsModal(loader),
          editModal(loader),
          toast() {
        JsonValue settings = this->configLoader.getSettings();
        std::string user = settings["username"].asString("Vedant");
        this->headerView.setUsername(user);
        refreshModes();
    }

    void refreshModes() {
        this->cardViews.clear();
        std::vector<Mode> modes = this->configLoader.getModes();
        for (const auto& m : modes) {
            this->cardViews.push_back(std::make_unique<ModeCardView>(m));
        }
    }

    // ========================================================================
    // [OOPS CONCEPT: Unit 3 - Operator Overloading (operator+=)]
    // Attaches dynamic UI components fluently.
    // ========================================================================
    UIManager& operator+=(std::unique_ptr<UIComponent> component) {
        if (component) {
            this->auxiliaryComponents.push_back(std::move(component));
        }
        return *this; // [OOPS CONCEPT: Unit 1 - Returning *this for method chaining]
    }

    UIManager& showNotification(const std::string& message) {
        this->toast.show(message);
        return *this;
    }

    void renderAll() {
        // 1. Render Header
        this->headerView.render();
        if (this->headerView.isSettingsRequested()) {
            this->settingsModal.openModal();
        }

        // 2. Render Cards Grid
        float availWidth = ImGui::GetContentRegionAvail().x;
        float cardWidth = 340.0f;
        float cardSpacing = 24.0f;
        int columns = static_cast<int>((availWidth + cardSpacing) / (cardWidth + cardSpacing));
        if (columns < 1) columns = 1;

        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(cardSpacing, cardSpacing));

        bool needRefresh = false;
        for (size_t i = 0; i < this->cardViews.size(); ++i) {
            if (i > 0 && (i % columns) != 0) {
                ImGui::SameLine();
            }

            // [OOPS CONCEPT: Unit 2 - Dynamic Binding / Polymorphic render() call]
            this->cardViews[i]->render();

            int singleIdx = this->cardViews[i]->getAndClearClickedTaskIndex();
            if (singleIdx >= 0) {
                const auto& tasks = this->cardViews[i]->getMode().getTasks();
                if (singleIdx < static_cast<int>(tasks.size()) && tasks[singleIdx]) {
                    this->toast.show("Opened: " + tasks[singleIdx]->getName());
                    tasks[singleIdx]->execute();
                }
            }

            if (this->cardViews[i]->isLaunchRequested()) {
                const Mode& m = this->cardViews[i]->getMode();
                this->toast.show("Launched: " + m.getName());
                TaskRunner::runMode(m);

                JsonValue settings = this->configLoader.getSettings();
                if (settings["minimize_on_launch"].asBool(false)) {
                    HWND activeWnd = GetActiveWindow();
                    if (activeWnd) ShowWindow(activeWnd, SW_MINIMIZE);
                }
            }
        }
        ImGui::PopStyleVar();

        ImGui::Spacing();
        ImGui::Spacing();

        // 3. Bottom Centered "+ Add Mode" Button
        float btnWidth = 140.0f;
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - btnWidth) * 0.5f);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.16f, 0.18f, 0.23f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.25f, 0.32f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.24f, 0.27f, 0.35f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);

        if (ImGui::Button("+ Add Mode", ImVec2(btnWidth, 34.0f))) {
            this->editModal.openForNew();
        }

        ImGui::PopStyleColor(3);
        ImGui::PopStyleVar(2);

        // 4. Render auxiliary polymorphic components
        for (auto& comp : this->auxiliaryComponents) {
            if (comp && comp->getVisible()) {
                comp->render(); // Polymorphic dispatch
            }
        }

        // 5. Handle modal transitions
        if (this->settingsModal.hasRequestedAddMode()) {
            this->editModal.openForNew();
        }

        std::string editId = this->settingsModal.getRequestedEditModeId();
        if (!editId.empty()) {
            std::vector<Mode> modes = this->configLoader.getModes();
            for (const auto& m : modes) {
                if (m.getId() == editId) {
                    this->editModal.openForEdit(m);
                    break;
                }
            }
        }

        std::string tMsg = this->settingsModal.getAndClearToast();
        if (!tMsg.empty()) {
            this->toast.show(tMsg);
            needRefresh = true;
        }

        tMsg = this->editModal.getAndClearToast();
        if (!tMsg.empty()) {
            this->toast.show(tMsg);
            needRefresh = true;
        }

        // 6. Render Modals & Toasts
        this->settingsModal.render();
        this->editModal.render();
        this->toast.render();

        if (needRefresh) {
            refreshModes();
        }
    }
};

#endif // UIVIEWS_H
