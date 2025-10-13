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

        ImGui::Begin("Invento SoT", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

        ImGui::Text("Invento SoT");
        ImGui::Separator();

        ImGui::Checkbox("Crosshair", &features::crosshair);
        ImGui::Separator();
        ImGui::Checkbox("QS", &features::QS);
        ImGui::Checkbox("fastReload", &features::fastReload);
        ImGui::Checkbox("fastShoot", &features::fastShoot);
        ImGui::Checkbox("fastScope", &features::fastScope);
        ImGui::Checkbox("fastZoom", &features::fastZoom);
        ImGui::Separator();
        ImGui::Checkbox("FOV", &features::FOV);
        ImGui::SliderFloat("FOV value", &features::fov_value, 60.0f, 160.0f);
        ImGui::Checkbox("noSprint", &features::noSprint);
        ImGui::Checkbox("noZoom", &features::noZoom);

        ImGui::End();
    }
}