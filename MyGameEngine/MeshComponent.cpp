#include "MeshComponent.h"

void MeshComponent::InitializeMesh(
    const void* vertexData,
    UINT vertexSize,
    const UINT* indices,
    UINT indexCount
) {
    // 1. Вершинный буфер
    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.Usage = D3D11_USAGE_DYNAMIC;
    vbDesc.ByteWidth = vertexSize;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    D3D11_SUBRESOURCE_DATA initData = { vertexData };
    HRESULT hr = game->display->d3dDevice->CreateBuffer(&vbDesc, &initData, &vertexBuffer);
    if (FAILED(hr)) {
        std::cerr << "Failed to create vertex buffer: 0x" << std::hex << hr << std::endl;
        return;
    }

    // 2. Индексный буфер
    D3D11_BUFFER_DESC ibDesc = {};
    ibDesc.Usage = D3D11_USAGE_DEFAULT;
    ibDesc.ByteWidth = sizeof(UINT) * indexCount;
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA ibData = { indices };
    hr = game->display->d3dDevice->CreateBuffer(&ibDesc, &ibData, &indexBuffer);
    if (FAILED(hr)) {
        std::cerr << "Failed to create index buffer: 0x" << std::hex << hr << std::endl;
        return;
    }

    this->indexCount = indexCount; // Сохраняем количество индексов

    ID3DBlob* vsBlob = nullptr;
    D3DCompileFromFile(L"MyVeryFirstShader.hlsl", nullptr, nullptr, "VSMain", "vs_5_0", 0, 0, &vsBlob, nullptr);

    game->display->d3dDevice->CreateVertexShader(
        vsBlob->GetBufferPointer(),
        vsBlob->GetBufferSize(),
        nullptr,
        &vertexShader
    );

    D3D11_INPUT_ELEMENT_DESC inputDesc[] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0 }
    };

    game->display->d3dDevice->CreateInputLayout(
        inputDesc,
        2,
        vsBlob->GetBufferPointer(),
        vsBlob->GetBufferSize(),
        &layout
    );

    vsBlob->Release();

    ID3DBlob* psBlob = nullptr;
    D3DCompileFromFile(L"MyVeryFirstShader.hlsl", nullptr, nullptr, "PSMain", "ps_5_0", 0, 0, &psBlob, nullptr);
    game->display->d3dDevice->CreatePixelShader(
        psBlob->GetBufferPointer(),
        psBlob->GetBufferSize(),
        nullptr,
        &pixelShader
    );
    psBlob->Release();
}

void MeshComponent::Draw() {
    auto context = game->display->d3dContext;

    context->VSSetShader(vertexShader, nullptr, 0);
    context->PSSetShader(pixelShader, nullptr, 0);
    context->IASetInputLayout(layout);
    context->RSSetState(rastState);

    UINT stride = sizeof(DirectX::XMFLOAT4) * 2;
    UINT offset = 0;
    context->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
    context->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    context->DrawIndexed(indexCount, 0, 0);
}

MeshComponent::MeshComponent(Game* game) : GameComponent(game) {
    D3D11_RASTERIZER_DESC rastDesc = {};
    rastDesc.FillMode = D3D11_FILL_SOLID;
    rastDesc.CullMode = D3D11_CULL_NONE;
    rastDesc.FrontCounterClockwise = FALSE;

    HRESULT hr = game->display->d3dDevice->CreateRasterizerState(&rastDesc, &rastState);
    if (FAILED(hr)) {
        std::cerr << "Failed to create rasterizer state: 0x" << std::hex << hr << std::endl;
    }
}

// MeshComponent деструктор
MeshComponent::~MeshComponent() {
    if (vertexBuffer) vertexBuffer->Release();
    if (indexBuffer) indexBuffer->Release();
    if (vertexShader) vertexShader->Release();
    if (pixelShader) pixelShader->Release();
    if (layout) layout->Release();
    if (rastState) rastState->Release();
}

// Реализация InitializeMesh без параметров
void MeshComponent::InitializeMesh() {
    // Пустая реализация или можно бросить исключение, если метод должен быть переопределен
    throw std::runtime_error("InitializeMesh() not implemented");
}