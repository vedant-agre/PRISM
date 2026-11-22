#ifndef TOASTNOTIFICATION_H
#define TOASTNOTIFICATION_H

#include "UIComponent.h"
#include "../imgui/imgui.h"
#include <string>

// ============================================================================
// Derived Class: ToastNotification - Clean, non-intrusive status toast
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

#endif // TOASTNOTIFICATION_H
