#pragma once
#include <windows.h>
#include <WinUser.h>
#include <wrl.h>
#include <d3d.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <directxmath.h>
#include <chrono>

class DisplayWin32 {
public:
    DisplayWin32();
    ~DisplayWin32();
    void CreateGameWindow();
    int GetWidth() const;
    int GetHeight() const;

public:
    int clientWidth;
    int clientHeight;
    HINSTANCE hInstance;
    HWND hWnd;

    ID3D11Device* d3dDevice = nullptr;
    ID3D11DeviceContext* d3dContext = nullptr;
    IDXGISwapChain* swapChain = nullptr;
    ID3D11RenderTargetView* renderTargetView = nullptr;
};