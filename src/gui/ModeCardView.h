#ifndef MODECARDVIEW_H
#define MODECARDVIEW_H

#include "UIComponent.h"
#include "../imgui/imgui.h"
#include "../Mode.h"
#include "../TaskRunner.h"
#include <string>
#include <sstream>

// ============================================================================
// Derived Class: ModeCardView - Clean, professional desktop workspace card
// ============================================================================
class ModeCardView : public UIComponent {
private:
    Mode mode;
    bool launchRequested;
    int clickedTaskIndex;

    static ImVec4 hexToVec4(const std::string& hex, float alpha = 1.0f) {
        if (hex.empty() || hex[0] != '#' || hex.size() < 7) {
            return ImVec4(0.23f, 0.51f, 0.96f, alpha); // Default clean blue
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

    bool operator==(const ModeCardView& other) const {
        return this->mode == other.mode;
    }

    void render() override {
        ImVec4 accentColor = hexToVec4(this->mode.getColor(), 0.90f);

        // Clean slate card styling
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
            // Mode Name (Pure text, no icon)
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

            // Action tags container (Fixed height 85px)
            ImGui::BeginChild(("##chips_" + this->mode.getId()).c_str(), ImVec2(0, 85.0f), false, ImGuiWindowFlags_NoScrollbar);
            const auto& tasks = this->mode.getTasks();
            for (size_t i = 0; i < tasks.size(); ++i) {
                if (!tasks[i]) continue;
                std::string typeStr = tasks[i]->getTypeString();
                std::string prefix = "[URL]";
                if (typeStr == "folder") prefix = "[DIR]";
                else if (typeStr == "app") prefix = "[APP]";

                std::string badgeText = prefix + " " + tasks[i]->getName();
                
                // Muted professional tag styling
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.15f, 0.16f, 0.22f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.25f, 0.35f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.18f, 0.20f, 0.28f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.85f, 0.88f, 0.95f, 1.0f));
                ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8.0f, 4.0f));

                std::string btnId = badgeText + "##" + std::to_string(i);
                // Clicking an individual chip opens that task directly!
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

#endif // MODECARDVIEW_H
