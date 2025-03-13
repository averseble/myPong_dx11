#pragma once
//#include "PaddleComponent.h"
//#include "BallComponent.h"
#include "TriangleComponent.h"
#include "GameComponent.h"
#include "DisplayWin32.h"
#include "InputDevice.h"
#include <iostream>
#include <vector>
#include <wrl.h>
#include <d3d.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <directxmath.h>
#include <chrono>


class Game {
public:
    Game();
    ~Game();
    void Run();
    void Initialize();
    void Update();
    void Draw();
    void Exit();

public:
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT umessage, WPARAM wparam, LPARAM lparam);
    DisplayWin32* display;
    InputDevice* inputDevice;
    std::vector<GameComponent*> components;
private:
    float totalTime;
};