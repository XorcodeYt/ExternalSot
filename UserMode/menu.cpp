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
            ImGui::TableSetupColumn("Left", ImGuiTableColumnFlags_WidthFixed, 375.0f);
            ImGui::TableSetupColumn("Right", ImGuiTableColumnFlags_WidthFixed, 350.0f);

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);

            ImGui::Checkbox("Enable", &features::crosshair::enable);

            const char* shapeItems[] = { "Dot", "Cross", "Crosshair" };
            int currentShape = static_cast<int>(features::crosshair::shape);
            if (ImGui::Combo("Shape", &currentShape, shapeItems, IM_ARRAYSIZE(shapeItems)))
                features::crosshair::shape = static_cast<features::crosshair::Shape>(currentShape);

            ImGui::SliderFloat("Size", &features::crosshair::size, 1.0f, 50.0f, "%.1f");
            ImGui::SliderFloat("Gap", &features::crosshair::gap, 0.0f, 50.0f, "%.1f");
            ImGui::SliderFloat("Thickness", &features::crosshair::thickness, 0.5f, 10.0f, "%.1f");
            ImGui::SliderFloat("Outline Thickness", &features::crosshair::outlineThickness, 0.0f, 10.0f, "%.1f");
            ImGui::SliderFloat("Dot Size", &features::crosshair::dotSize, 0.5f, 20.0f, "%.1f");

            ImGui::ColorEdit4("Crosshair Color", (float*)&features::crosshair::color, ImGuiColorEditFlags_NoInputs);
            ImGui::ColorEdit4("Outline Color", (float*)&features::crosshair::outlineColor, ImGuiColorEditFlags_NoInputs);

            ImGui::Checkbox("Draw Outline", &features::crosshair::drawOutline);
            ImGui::Checkbox("Center Dot", &features::crosshair::centerDot);

            ImGui::Separator();
            ImGui::Checkbox("QS", &features::QS);
            ImGui::Checkbox("fastReload", &features::fastReload);
            ImGui::Checkbox("fastShoot", &features::fastShoot);
            ImGui::Checkbox("fastScope", &features::fastScope);
            ImGui::Checkbox("fastZoom", &features::fastZoom);

            ImGui::TableSetColumnIndex(1);

            ImGui::Checkbox("FOV", &features::FOV);
            ImGui::Checkbox("noSprint", &features::noSprint);
            ImGui::Checkbox("noZoom", &features::noZoom);
            ImGui::SliderFloat("FOV Value", &features::fov_value, 60.0f, 160.0f, "%.1f");
            ImGui::SliderFloat("Cannon FOV", &features::cannon_fov, 60.0f, 160.0f, "%.1f");
            ImGui::SliderFloat("Capstan FOV", &features::capstan_fov, 60.0f, 160.0f, "%.1f");
            ImGui::SliderFloat("Ladder FOV", &features::ladder_fov, 60.0f, 160.0f, "%.1f");
            ImGui::SliderFloat("Wheel FOV", &features::wheel_fov, 60.0f, 160.0f, "%.1f");
            ImGui::SliderFloat("Map FOV", &features::map_fov, 60.0f, 160.0f, "%.1f");
            ImGui::SliderFloat("Rowboat FOV", &features::roboat_fov, 60.0f, 160.0f, "%.1f");
            ImGui::SliderFloat("Sails FOV", &features::sails_fov, 60.0f, 160.0f, "%.1f");
            ImGui::SliderFloat("TaleBook FOV", &features::talebook_fov, 60.0f, 160.0f, "%.1f");
            ImGui::SliderFloat("Barrel FOV", &features::bareel_fov, 60.0f, 160.0f, "%.1f");

            ImGui::Separator();

            ImGui::Checkbox("FastBlackscreen", &features::fastBlackscreen);
            ImGui::Checkbox("FastThroables", &features::fastThroables);
            ImGui::Checkbox("ESP", &features::ESP);

            ImGui::EndTable();
        }

        ImGui::End();
    }

    void RenderCrosshair()
    {
        if (!features::crosshair::enable)
            return;

        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        ImVec2 s = ImGui::GetIO().DisplaySize;
        ImVec2 c(s.x / 2, s.y / 2);

        float size = features::crosshair::size;
        float th = features::crosshair::thickness;
        float gap = features::crosshair::gap;
        float outline = features::crosshair::outlineThickness;

        ImU32 colMain = features::crosshair::color;
        ImU32 colOut = features::crosshair::outlineColor;

        auto DrawLine = [&](ImVec2 p1, ImVec2 p2)
            {
                if (features::crosshair::drawOutline)
                    draw->AddLine(p1, p2, colOut, th + outline);
                draw->AddLine(p1, p2, colMain, th);
            };

        switch (features::crosshair::shape)
        {
        case features::crosshair::Shape::Dot:
            if (features::crosshair::drawOutline)
                draw->AddCircleFilled(c, features::crosshair::dotSize + outline, colOut);
            draw->AddCircleFilled(c, features::crosshair::dotSize, colMain);
            break;

        case features::crosshair::Shape::Cross:
            DrawLine({ c.x - size, c.y }, { c.x + size, c.y });
            DrawLine({ c.x, c.y - size }, { c.x, c.y + size });
            break;

        case features::crosshair::Shape::Crosshair:

            DrawLine({ c.x - (gap + size), c.y }, { c.x - gap, c.y });
            DrawLine({ c.x + gap, c.y }, { c.x + gap + size, c.y });

            DrawLine({ c.x, c.y - (gap + size) }, { c.x, c.y - gap });
            DrawLine({ c.x, c.y + gap }, { c.x, c.y + gap + size });
            break;
        }

        if (features::crosshair::centerDot && features::crosshair::shape != features::crosshair::Shape::Dot)
        {
            if (features::crosshair::drawOutline)
                draw->AddCircleFilled(c, features::crosshair::dotSize + outline, colOut);
            draw->AddCircleFilled(c, features::crosshair::dotSize, colMain);
        }
    }

    void RenderHUD()
    {}
}