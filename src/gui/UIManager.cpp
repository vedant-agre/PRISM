#include "UIManager.h"
#include "../TaskRunner.h"
#include <cmath>
#include <objbase.h>

UIManager::UIManager(ConfigLoader& loader)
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

void UIManager::refreshModes() {
    this->cardViews.clear();
    std::vector<Mode> modes = this->configLoader.getModes();
    for (const auto& m : modes) {
        this->cardViews.push_back(std::make_unique<ModeCardView>(m));
    }
}

UIManager& UIManager::operator+=(std::unique_ptr<UIComponent> component) {
    if (component) {
        this->auxiliaryComponents.push_back(std::move(component));
    }
    return *this; // Fluent return of "this" pointer
}

UIManager& UIManager::showNotification(const std::string& message) {
    this->toast.show(message);
    return *this;
}

void UIManager::renderAll() {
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

        // Polymorphic render invocation
        this->cardViews[i]->render();

        // Check if an individual task tag was clicked
        int singleIdx = this->cardViews[i]->getAndClearClickedTaskIndex();
        if (singleIdx >= 0) {
            const auto& tasks = this->cardViews[i]->getMode().getTasks();
            if (singleIdx < static_cast<int>(tasks.size()) && tasks[singleIdx]) {
                this->toast.show("Opened: " + tasks[singleIdx]->getName());
                tasks[singleIdx]->execute();
            }
        }

        // Check if full mode launch was requested
        if (this->cardViews[i]->isLaunchRequested()) {
            const Mode& m = this->cardViews[i]->getMode();
            this->toast.show("Launched: " + m.getName());
            TaskRunner::runMode(m);

            // Check if minimize setting is enabled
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

    // 4. Render any dynamic auxiliary UI components
    for (auto& comp : this->auxiliaryComponents) {
        if (comp && comp->getVisible()) {
            comp->render(); // Polymorphic dispatch
        }
    }

    // 5. Check and handle modal transitions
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

    // Handle toast messages from modals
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
