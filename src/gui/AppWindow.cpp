// ============================================================================
// FILE: AppWindow.cpp
// 1. PURPOSE:
//    Implements Win32 window registration, DirectX 9 device creation with boot-time
//    retry loops, 60 FPS vertical sync rendering, and custom slate/dark theming.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Classes & Objects, Constructor Initializer List, Destructor,
//              RAII Resource Management, Static Member Function (WndProc)
// ============================================================================

#include "AppWindow.h"
#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_win32.h"
#include "../imgui/imgui_impl_dx9.h"
#include <tchar.h>
#include <iostream>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Static pointer for WndProc routing if needed
static AppWindow* g_pCurrentWindow = nullptr;

LRESULT WINAPI AppWindow::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg) {
        case WM_SIZE:
            if (g_pCurrentWindow && g_pCurrentWindow->pd3dDevice != nullptr && wParam != SIZE_MINIMIZED) {
                UINT newW = LOWORD(lParam);
                UINT newH = HIWORD(lParam);
                if (newW > 0 && newH > 0) {
                    g_pCurrentWindow->d3dpp.BackBufferWidth = newW;
                    g_pCurrentWindow->d3dpp.BackBufferHeight = newH;
                    g_pCurrentWindow->resetDevice();
                }
            }
            return 0;
        case WM_SYSCOMMAND:
            if ((wParam & 0xfff0) == SC_KEYMENU) // Disable ALT application menu
                return 0;
            break;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

AppWindow::AppWindow(int width, int height, const std::string& title, UIManager& manager)
    : hwnd(nullptr), pD3D(nullptr), pd3dDevice(nullptr), uiManager(manager), running(false), isInitialized(false) {
    g_pCurrentWindow = this;
    ZeroMemory(&d3dpp, sizeof(d3dpp));

    // Register Win32 Window Class
    WNDCLASSEX wc = {
        sizeof(WNDCLASSEX), CS_CLASSDC, AppWindow::WndProc, 0L, 0L,
        GetModuleHandle(NULL), NULL, NULL, NULL, NULL,
        _T("PRISM_WindowClass"), NULL
    };
    RegisterClassEx(&wc);

    // Center window on screen
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int posX = (screenW - width) / 2;
    int posY = (screenH - height) / 2;

    this->hwnd = CreateWindow(
        wc.lpszClassName, title.c_str(),
        WS_OVERLAPPEDWINDOW, posX, posY, width, height,
        NULL, NULL, wc.hInstance, NULL
    );

    if (!initDirectX()) {
        cleanupDirectX();
        UnregisterClass(wc.lpszClassName, wc.hInstance);
        return;
    }

    ShowWindow(this->hwnd, SW_SHOWNORMAL);
    UpdateWindow(this->hwnd);
    SetForegroundWindow(this->hwnd);

    // Setup ImGui Context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    setupCustomTheme();

    // Initialize Backends
    ImGui_ImplWin32_Init(this->hwnd);
    ImGui_ImplDX9_Init(this->pd3dDevice);
    this->isInitialized = true;
}

AppWindow::~AppWindow() {
    close();
}

void AppWindow::close() {
    if (this->running) {
        this->running = false;
    }
    ImGui_ImplDX9_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    cleanupDirectX();
    if (this->hwnd) {
        DestroyWindow(this->hwnd);
        UnregisterClass(_T("PRISM_WindowClass"), GetModuleHandle(NULL));
        this->hwnd = nullptr;
    }
}

bool AppWindow::initDirectX() {
    // Retry loop (up to 15 attempts, 200ms apart) to handle boot-time display driver initialization
    for (int attempt = 0; attempt < 15; ++attempt) {
        if (!this->pD3D) {
            this->pD3D = Direct3DCreate9(D3D_SDK_VERSION);
        }
        if (this->pD3D) {
            ZeroMemory(&this->d3dpp, sizeof(this->d3dpp));
            this->d3dpp.Windowed = TRUE;
            this->d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
            this->d3dpp.BackBufferFormat = D3DFMT_UNKNOWN;
            this->d3dpp.EnableAutoDepthStencil = TRUE;
            this->d3dpp.AutoDepthStencilFormat = D3DFMT_D16;
            this->d3dpp.PresentationInterval = D3DPRESENT_INTERVAL_ONE; // V-Sync enabled

            // Attempt hardware acceleration
            if (this->pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, this->hwnd,
                D3DCREATE_HARDWARE_VERTEXPROCESSING, &this->d3dpp, &this->pd3dDevice) >= 0) {
                return true;
            }
            // Fallback to software vertex processing
            if (this->pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, this->hwnd,
                D3DCREATE_SOFTWARE_VERTEXPROCESSING, &this->d3dpp, &this->pd3dDevice) >= 0) {
                return true;
            }
        }
        Sleep(200);
    }
    return false;
}

void AppWindow::cleanupDirectX() {
    if (this->pd3dDevice) {
        this->pd3dDevice->Release();
        this->pd3dDevice = nullptr;
    }
    if (this->pD3D) {
        this->pD3D->Release();
        this->pD3D = nullptr;
    }
}

void AppWindow::resetDevice() {
    if (!this->pd3dDevice) return;
    ImGui_ImplDX9_InvalidateDeviceObjects();
    HRESULT hr = this->pd3dDevice->Reset(&this->d3dpp);
    if (SUCCEEDED(hr)) {
        ImGui_ImplDX9_CreateDeviceObjects();
    }
}

void AppWindow::setupCustomTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    // Window & Surfaces (Clean slate/charcoal tones)
    colors[ImGuiCol_WindowBg]             = ImVec4(0.067f, 0.071f, 0.086f, 1.0f); // #111216
    colors[ImGuiCol_ChildBg]              = ImVec4(0.094f, 0.102f, 0.125f, 1.0f); // #181a20
    colors[ImGuiCol_PopupBg]              = ImVec4(0.080f, 0.086f, 0.106f, 0.98f);
    colors[ImGuiCol_Border]               = ImVec4(0.165f, 0.176f, 0.224f, 1.0f); // #2a2d39
    colors[ImGuiCol_BorderShadow]         = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);

    // Headers & Text
    colors[ImGuiCol_Text]                 = ImVec4(0.92f, 0.94f, 0.97f, 1.0f);
    colors[ImGuiCol_TextDisabled]         = ImVec4(0.48f, 0.51f, 0.58f, 1.0f);

    // Controls & Inputs
    colors[ImGuiCol_FrameBg]              = ImVec4(0.125f, 0.133f, 0.165f, 1.0f); // #20222a
    colors[ImGuiCol_FrameBgHovered]       = ImVec4(0.165f, 0.176f, 0.224f, 1.0f);
    colors[ImGuiCol_FrameBgActive]        = ImVec4(0.200f, 0.220f, 0.280f, 1.0f);

    // Buttons
    colors[ImGuiCol_Button]               = ImVec4(0.23f, 0.51f, 0.96f, 0.90f); // #3b82f6
    colors[ImGuiCol_ButtonHovered]        = ImVec4(0.30f, 0.58f, 1.00f, 1.00f);
    colors[ImGuiCol_ButtonActive]         = ImVec4(0.18f, 0.44f, 0.88f, 1.00f);

    // Scrollbars
    colors[ImGuiCol_ScrollbarBg]          = ImVec4(0.07f, 0.07f, 0.09f, 0.60f);
    colors[ImGuiCol_ScrollbarGrab]        = ImVec4(0.20f, 0.22f, 0.28f, 0.80f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.26f, 0.28f, 0.36f, 1.0f);
    colors[ImGuiCol_ScrollbarGrabActive]  = ImVec4(0.32f, 0.36f, 0.46f, 1.0f);

    // Separators & Checkmarks
    colors[ImGuiCol_Separator]            = ImVec4(0.165f, 0.176f, 0.224f, 0.80f);
    colors[ImGuiCol_CheckMark]            = ImVec4(0.23f, 0.51f, 0.96f, 1.0f);

    // Rounding & Sizing (Crisp, modern, professional)
    style.WindowRounding    = 8.0f;
    style.ChildRounding     = 8.0f;
    style.FrameRounding     = 5.0f;
    style.PopupRounding     = 8.0f;
    style.ScrollbarRounding = 6.0f;
    style.GrabRounding      = 4.0f;
    style.WindowPadding     = ImVec2(24.0f, 20.0f);
    style.FramePadding      = ImVec2(10.0f, 6.0f);
    style.ItemSpacing       = ImVec2(12.0f, 10.0f);
    style.WindowBorderSize  = 0.0f;
    style.FrameBorderSize   = 1.0f;
}

void AppWindow::run() {
    if (!this->isInitialized || !this->pd3dDevice) return;
    this->running = true;
    MSG msg;
    ZeroMemory(&msg, sizeof(msg));

    while (msg.message != WM_QUIT && this->running) {
        if (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            continue;
        }

        // Start the ImGui frame
        ImGui_ImplDX9_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // Fullscreen main container view
        ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGuiWindowFlags hostFlags = ImGuiWindowFlags_NoDecoration | 
                                     ImGuiWindowFlags_NoMove | 
                                     ImGuiWindowFlags_NoSavedSettings | 
                                     ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        if (ImGui::Begin("PRISM_MainHost", nullptr, hostFlags)) {
            // Render all UI components through UIManager
            this->uiManager.renderAll();
        }
        ImGui::End();
        ImGui::PopStyleVar();

        // Rendering DirectX Frame
        ImGui::EndFrame();
        this->pd3dDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
        this->pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        this->pd3dDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);

        D3DCOLOR clearColor = D3DCOLOR_RGBA(11, 12, 16, 255); // #0b0c10
        this->pd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, clearColor, 1.0f, 0);

        if (this->pd3dDevice->BeginScene() >= 0) {
            ImGui::Render();
            ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
            this->pd3dDevice->EndScene();
        }

        HRESULT result = this->pd3dDevice->Present(NULL, NULL, NULL, NULL);
        if (result == D3DERR_DEVICELOST) {
            HRESULT coop = this->pd3dDevice->TestCooperativeLevel();
            if (coop == D3DERR_DEVICENOTRESET) {
                resetDevice();
            } else {
                Sleep(20);
            }
        }
    }
}
