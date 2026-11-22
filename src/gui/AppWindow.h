#ifndef APPWINDOW_H
#define APPWINDOW_H

#include <windows.h>
#include <d3d9.h>
#include <string>
#include "UIManager.h"

// ============================================================================
// Classes & Objects: AppWindow managing native Win32 window & DirectX 9 device
// ============================================================================
class AppWindow {
private:
    HWND hwnd;
    LPDIRECT3D9 pD3D;
    LPDIRECT3DDEVICE9 pd3dDevice;
    D3DPRESENT_PARAMETERS d3dpp;
    UIManager& uiManager;
    bool running;

    bool initDirectX();
    void cleanupDirectX();
    void resetDevice();
    void setupCustomTheme();

public:
    AppWindow(int width, int height, const std::string& title, UIManager& manager);
    ~AppWindow();

    void run();
    void close();

    HWND getHwnd() const { return this->hwnd; }
    LPDIRECT3DDEVICE9 getDevice() const { return this->pd3dDevice; }

    static LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
};

#endif // APPWINDOW_H
