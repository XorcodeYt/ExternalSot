#include <dwmapi.h>
#include <d3d11.h>
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

#include "cheat.h"
#include "menu.h"
#include "features.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dwmapi.lib")

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

void CreateConsole()
{
    AllocConsole();

    FILE* fp;
    freopen_s(&fp, "CONOUT$", "w", stdout);

    freopen_s(&fp, "CONIN$", "r", stdin);

    freopen_s(&fp, "CONOUT$", "w", stderr);

    std::cout.clear();
    std::cerr.clear();
    std::cin.clear();

    std::cout << "[+] Console allocée !" << std::endl;
}

LRESULT CALLBACK window_procedure(HWND window, UINT message, WPARAM w_param, LPARAM l_param) {
    if (ImGui_ImplWin32_WndProcHandler(window, message, w_param, l_param))
        return 0L;

    switch (message) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0L;
    }
    return DefWindowProc(window, message, w_param, l_param);
}

INT WINAPI WinMain(HINSTANCE instance, HINSTANCE, PSTR, int cmd_show) {

    CreateConsole();

    Cheat::InitCheat();

    RECT desktop;
    const HWND hDesktop = GetDesktopWindow();
    GetWindowRect(hDesktop, &desktop);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = window_procedure;
    wc.hInstance = instance;
    wc.lpszClassName = L"External Overlay Class";
    RegisterClassExW(&wc);

    const int screenWidth = desktop.right;
    const int screenHeight = desktop.bottom;

    HWND window = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED,
        wc.lpszClassName,
        L"Overlay",
        WS_POPUP,
        0, 0,
        screenWidth,
        screenHeight,
        nullptr,
        nullptr,
        wc.hInstance,
        nullptr
    );

    SetLayeredWindowAttributes(window, RGB(0, 0, 0), 255, LWA_ALPHA);

    RECT client_area{};
    GetClientRect(window, &client_area);
    RECT window_area{};
    GetWindowRect(window, &window_area);
    POINT diff{};
    ClientToScreen(window, &diff);
    const MARGINS margins{
        window_area.left + (diff.x - window_area.left),
        window_area.top + (diff.y - window_area.top),
        client_area.right,
        client_area.bottom
    };
    DwmExtendFrameIntoClientArea(window, &margins);

    DXGI_SWAP_CHAIN_DESC sd{};
    sd.BufferDesc.RefreshRate.Numerator = 60U;
    sd.BufferDesc.RefreshRate.Denominator = 1U;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.SampleDesc.Count = 1U;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2U;
    sd.OutputWindow = window;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

    constexpr D3D_FEATURE_LEVEL levels[2]{ D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
    ID3D11Device* device{ nullptr };
    ID3D11DeviceContext* device_context{ nullptr };
    IDXGISwapChain* swap_chain{ nullptr };
    ID3D11RenderTargetView* render_target_view{ nullptr };
    D3D_FEATURE_LEVEL level{};

    D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        0U,
        levels,
        2U,
        D3D11_SDK_VERSION,
        &sd,
        &swap_chain,
        &device,
        &level,
        &device_context
    );

    ID3D11Texture2D* back_buffer{ nullptr };
    swap_chain->GetBuffer(0, IID_PPV_ARGS(&back_buffer));
    device->CreateRenderTargetView(back_buffer, nullptr, &render_target_view);
    back_buffer->Release();

    ShowWindow(window, cmd_show);
    UpdateWindow(window);

    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplWin32_Init(window);
    ImGui_ImplDX11_Init(device, device_context);

    bool running = true;

    while (running) {
        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                running = false;
        }

        Cheat::RefreshCheat();

        if (GetAsyncKeyState(VK_INSERT) & 1) {
            Menu::isOpen = !Menu::isOpen;

            LONG ex = GetWindowLong(window, GWL_EXSTYLE);
            if (Menu::isOpen) {
                LONG ex = GetWindowLong(window, GWL_EXSTYLE);
                ex &= ~WS_EX_TRANSPARENT;
                SetWindowLong(window, GWL_EXSTYLE, ex);

                ShowWindow(window, SW_SHOW);
                BringWindowToTop(window);
                SetActiveWindow(window);
                SetForegroundWindow(window);
                SetFocus(window);

                POINT cursorPos;
                cursorPos.x = screenWidth / 2;
                cursorPos.y = screenHeight / 2;
                SetCursorPos(cursorPos.x, cursorPos.y);

                INPUT input[2] = { 0 };

                input[0].type = INPUT_MOUSE;
                input[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;

                input[1].type = INPUT_MOUSE;
                input[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;

                SendInput(2, input, sizeof(INPUT));
            }
            else {
                ex |= WS_EX_TRANSPARENT;
                SetWindowLong(window, GWL_EXSTYLE, ex);

                POINT cursorPos;
                cursorPos.x = screenWidth / 2;
                cursorPos.y = screenHeight / 2;
                SetCursorPos(cursorPos.x, cursorPos.y);

                INPUT input[2] = { 0 };

                input[0].type = INPUT_MOUSE;
                input[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;

                input[1].type = INPUT_MOUSE;
                input[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;

                SendInput(2, input, sizeof(INPUT));
            }
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        if (features::crosshair)
        {
            ImDrawList* draw = ImGui::GetBackgroundDrawList();
            ImVec2 s = ImGui::GetIO().DisplaySize;
            ImVec2 c(s.x / 2, s.y / 2);
            float size = 6.0f;
            float th = 2.0f;
            float outline = 1.5f;

            ImU32 colMain = ImColor(0.0f, 1.0f, 1.0f, 1.0f);
            ImU32 colOut = ImColor(0.0f, 0.0f, 0.0f, 1.0f);

            draw->AddLine({ c.x - size, c.y }, { c.x + size, c.y }, colOut, th + outline);
            draw->AddLine({ c.x, c.y - size }, { c.x, c.y + size }, colOut, th + outline);

            draw->AddLine({ c.x - size, c.y }, { c.x + size, c.y }, colMain, th);
            draw->AddLine({ c.x, c.y - size }, { c.x, c.y + size }, colMain, th);
        }

        Menu::RenderMenu();        

        ImGui::Render();
        const float clearColor[4]{ 0, 0, 0, 0 };
        device_context->OMSetRenderTargets(1, &render_target_view, nullptr);
        device_context->ClearRenderTargetView(render_target_view, clearColor);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        swap_chain->Present(1, 0);
    }

    ImGui_ImplWin32_Shutdown();
    ImGui_ImplDX11_Shutdown();
    ImGui::DestroyContext();
    render_target_view->Release();
    swap_chain->Release();
    device_context->Release();
    device->Release();
    DestroyWindow(window);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return 0;
}