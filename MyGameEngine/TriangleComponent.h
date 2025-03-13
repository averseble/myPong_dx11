#pragma once
#include "Game.h"
#include "GameComponent.h"
#include <vector>
#include <d3d.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <directxmath.h>

class TriangleComponent : public GameComponent {
public:
    TriangleComponent(Game* game);
    ~TriangleComponent();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void DestroyResources() override;
private:
    ID3D11Buffer* vertexBuffer;
    ID3D11Buffer* indexBuffer;
    void* vertexShader;
    void* pixelShader;
    ID3D11InputLayout* layout;
    void* rastState;
    std::vector<float> vertices;
};
