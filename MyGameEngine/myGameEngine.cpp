#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H
#include <d3d11.h>
#include <vector>
#include <string>
#include <d3dcompiler.h>
#include <dxgi.h>
#include <directxmath.h>
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "d3d11.lib")
#include <windows.h>
#include <iostream>
#include "Game.h"

int main() {

    std::cout << "Rabotaem Rabotaem\n";
    Game game;
    game.Run();
    return 0;
}

#endif // GAME_ENGINE_H