#ifndef MODALS_H
#define MODALS_H

#include "UIComponent.h"
#include "../imgui/imgui.h"
#include "../ConfigLoader.h"
#include "../Mode.h"
#include "../Utils.h"
#include <string>
#include <vector>
#include <cstring>
#include <sstream>

// Helper to convert hex string to ImVec4
inline ImVec4 ColorFromHex(const std::string& hex) {
    if (hex.empty() || hex[0] != '#' || hex.size() < 7) {
        return ImVec4(0.23f, 0.51f, 0.96f, 1.0f);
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
    return ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
}

// ============================================================================
// Derived Class: SettingsModalView - Clean, professional settings dialog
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

                // Edit Button
                ImGui::SameLine(ImGui::GetWindowWidth() - 150);
                if (ImGui::Button("Edit", ImVec2(55, 24))) {
                    this->editModeId = m.getId();
                    this->open = false;
                }

                // Delete Button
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
// Derived Class: EditModeModalView - Clean, professional mode configuration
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
        char args[512]; // Folder path or command arguments for applications
        int appComboIndex; // Index in cachedApps, or cachedApps.size() for Custom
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

        // Default empty action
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
            else row.typeIndex = 0; // link (and any script becomes link)

            std::strncpy(row.name, t->getName().c_str(), sizeof(row.name) - 1);
            row.name[sizeof(row.name) - 1] = '\0';
            std::strncpy(row.target, t->getTarget().c_str(), sizeof(row.target) - 1);
            row.target[sizeof(row.target) - 1] = '\0';
            std::strncpy(row.args, t->getArgs().c_str(), sizeof(row.args) - 1);
            row.args[sizeof(row.args) - 1] = '\0';
            row.appComboIndex = 0;

            if (row.typeIndex == 2) {
                // Match with cachedApps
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
            // Mode Name
            ImGui::Text("Mode Name");
            ImGui::InputText("##ModeName", this->nameBuf, sizeof(this->nameBuf));

            ImGui::Spacing();

            // Description
            ImGui::Text("Description");
            ImGui::InputText("##ModeDesc", this->descBuf, sizeof(this->descBuf));

            ImGui::Spacing();

            // Accent Color Palette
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

            // Actions Header + Add Action Button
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

            // Actions Scrollable List
            ImGui::BeginChild("##ActionsList", ImVec2(0, 200), true);
            const char* typeNames[] = { "Link / URL", "Folder", "Application" };
            int rowToDelete = -1;

            for (size_t i = 0; i < this->actions.size(); ++i) {
                ImGui::PushID(static_cast<int>(i));

                // 1. Type combo
                ImGui::SetNextItemWidth(115.0f);
                int oldType = this->actions[i].typeIndex;
                if (ImGui::Combo("##type", &this->actions[i].typeIndex, typeNames, 3)) {
                    if (this->actions[i].typeIndex == 2 && oldType != 2) {
                        // Switched to Application: auto-populate first app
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
                    // Application: App Dropdown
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

                        // Custom Executable option
                        bool isCustom = (this->actions[i].appComboIndex == (int)this->cachedApps.size());
                        if (ImGui::Selectable("Custom Executable...", isCustom)) {
                            this->actions[i].appComboIndex = (int)this->cachedApps.size();
                        }
                        if (isCustom) ImGui::SetItemDefaultFocus();

                        ImGui::EndCombo();
                    }

                    ImGui::SameLine();
                    // Remove button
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

                    // If custom executable is chosen, render executable path input
                    if (this->actions[i].appComboIndex == (int)this->cachedApps.size()) {
                        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 15.0f);
                        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
                        ImGui::InputTextWithHint("##custTarget", "Executable Path (e.g. app.exe or C:\\Path\\app.exe)", 
                                                 this->actions[i].target, sizeof(this->actions[i].target));
                    }
                } else {
                    // Link or Folder
                    ImGui::SetNextItemWidth(120.0f);
                    const char* nameHint = (this->actions[i].typeIndex == 0 ? "Name (e.g. YouTube)" : "Name (e.g. Folder)");
                    ImGui::InputTextWithHint("##actName", nameHint, this->actions[i].name, sizeof(this->actions[i].name));

                    ImGui::SameLine();
                    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 65.0f);
                    const char* targetHint = (this->actions[i].typeIndex == 0 ? "https://youtube.com" : "C:\\Folder\\Path");
                    ImGui::InputTextWithHint("##actTarget", targetHint, this->actions[i].target, sizeof(this->actions[i].target));

                    ImGui::SameLine();
                    // Remove button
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

#endif // MODALS_H
