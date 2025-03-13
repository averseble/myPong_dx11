#pragma once
#include "Game.h"
#include "GameComponent.h"

class MeshComponent : public GameComponent {
protected:
    ID3D11Buffer* vertexBuffer = nullptr;
    ID3D11Buffer* indexBuffer = nullptr;
    ID3D11VertexShader* vertexShader = nullptr;
    ID3D11PixelShader* pixelShader = nullptr;
    ID3D11InputLayout* layout = nullptr;
    ID3D11RasterizerState* rastState = nullptr;

    UINT indexCount;

public:
    MeshComponent(Game* game);
    virtual ~MeshComponent();

    virtual void InitializeMesh(
        const void* vertexData,
        UINT vertexSize,
        const UINT* indices,
        UINT indexCount
    );

    virtual void InitializeMesh();

    virtual void Draw();
};