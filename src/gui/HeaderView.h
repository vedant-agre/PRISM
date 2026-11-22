#ifndef HEADERVIEW_H
#define HEADERVIEW_H

#include "UIComponent.h"
#include "../imgui/imgui.h"
#include "../Utils.h"
#include <string>

// ============================================================================
// Derived Class: HeaderView rendering professional app title and clean greeting
// ============================================================================
class HeaderView : public UIComponent {
private:
    std::string username;
    bool settingsRequested;

public:
    explicit HeaderView(const std::string& username)
        : UIComponent("header_view"), username(username), settingsRequested(false) {}

    void setUsername(const std::string& user) {
        this->username = user;
    }

    bool isSettingsRequested() {
        bool req = this->settingsRequested;
        this->settingsRequested = false;
        return req;
    }

    void render() override {
        ImGui::Spacing();

        float windowWidth = ImGui::GetContentRegionAvail().x;

        // Clean Application Logo / Title
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        ImGui::SetWindowFontScale(1.5f);
        ImGui::Text("PRISM");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleColor();

        // Right-aligned clean Settings Button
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

        // Clean Personal Greeting (e.g. "Good morning.")
        std::string greeting = Utils::getGreeting();
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.92f, 0.94f, 0.97f, 1.0f));
        ImGui::SetWindowFontScale(1.15f);
        ImGui::Text("%s", greeting.c_str());
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleColor();

        // Professional Subtitle
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.52f, 0.56f, 0.64f, 1.0f));
        ImGui::Text("Select a workspace mode to launch.");
        ImGui::PopStyleColor();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
    }
};

#endif // HEADERVIEW_H
