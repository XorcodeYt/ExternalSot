#include "menu.h"
#include "features.h"

#include <dwmapi.h>
#include <d3d11.h>
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

namespace Menu {

    void RenderMenu()
    {
        if (!isOpen) return;

        ImGui::SetNextWindowSizeConstraints(ImVec2(700, 410), ImVec2(FLT_MAX, FLT_MAX));
        ImGui::Begin("Invento SoT", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

        if (ImGui::BeginTable("MainTable", 2, ImGuiTableFlags_BordersInnerV)) {
            ImGui::SliderFloat("FOV Value", &features::fov_value, 60.0f, 160.0f, "%.1f");
            ImGui::EndTable();
        }

        ImGui::End();
    }

    void RenderCrosshair()
    {}

    void RenderHUD()
    {}
}