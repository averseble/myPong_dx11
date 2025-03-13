#include "Game.h"
#include "TriangleComponent.h"

TriangleComponent::TriangleComponent(Game* game)
    : GameComponent(game), vertexShader(nullptr), pixelShader(nullptr), layout(nullptr), rastState(nullptr), indexBuffer(nullptr) {
}

TriangleComponent::~TriangleComponent() {
    DestroyResources();
}

void TriangleComponent::Initialize() {
    // Определение вершин
    DirectX::XMFLOAT4 points[8] = {
        // X   Y     Z    W        R    G    B    A
        { 0.5f, 0.5f, 0.5f, 1.0f }, { 1.0f, 0.0f, 0.0f, 1.0f },   // 0: правый-верхний (красный)
        {-0.5f,-0.5f, 0.5f, 1.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },   // 1: левый-нижний (синий)
        { 0.5f,-0.5f, 0.5f, 1.0f }, { 0.0f, 1.0f, 0.0f, 1.0f },   // 2: правый-нижний (зеленый)
        {-0.5f, 0.5f, 0.5f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }    // 3: левый-верхний (белый)
    };

    int indices[] = { 0,1,2, 0,3,1 };

    D3D11_BUFFER_DESC indexBufferDesc = {};
    indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufferDesc.ByteWidth = sizeof(indices); // Используем размер массива
    indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA indexData = {};
    indexData.pSysMem = indices; // Указатель на исправленный массив индексов

    HRESULT hr = game->display->d3dDevice->CreateBuffer(&indexBufferDesc, &indexData, &indexBuffer);
    if (FAILED(hr)) {
        std::cerr << "Ошибка создания индексного буфера!" << std::endl;
        return;
    }

    D3D11_BUFFER_DESC bufferDesc = {};
    bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    bufferDesc.ByteWidth = sizeof(points); // Размер всего массива вершин
    bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = points;

    // === 1. Компиляция шейдеров ===
    ID3DBlob* vsBlob = nullptr;
    ID3DBlob* psBlob = nullptr;
    ID3DBlob* errorBlob = nullptr;

    hr = D3DCompileFromFile(L"MyVeryFirstShader.hlsl", nullptr, nullptr, "VSMain", "vs_5_0", 0, 0, &vsBlob, &errorBlob);
    if (FAILED(hr)) {
        if (errorBlob) {
            MessageBoxA(nullptr, (char*)errorBlob->GetBufferPointer(), "Vertex Shader Error", MB_OK);
            errorBlob->Release();
        }
        return;
    }

    hr = D3DCompileFromFile(L"MyVeryFirstShader.hlsl", nullptr, nullptr, "PSMain", "ps_5_0", 0, 0, &psBlob, &errorBlob);
    if (FAILED(hr)) {
        if (errorBlob) {
            MessageBoxA(nullptr, (char*)errorBlob->GetBufferPointer(), "Pixel Shader Error", MB_OK);
            errorBlob->Release();
        }
        return;
    }

    // Создание шейдеров
    hr = game->display->d3dDevice->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, (ID3D11VertexShader**)&vertexShader);
    if (FAILED(hr)) return;

    hr = game->display->d3dDevice->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, (ID3D11PixelShader**)&pixelShader);
    if (FAILED(hr)) return;

    // === 2. Создание макета входных данных (Input Layout) ===
    D3D11_INPUT_ELEMENT_DESC inputDesc[] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0 }
    };
    hr = game->display->d3dDevice->CreateInputLayout(
        inputDesc, 2, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &layout);

    vsBlob->Release();
    psBlob->Release();
    if (FAILED(hr)) return;

    hr = game->display->d3dDevice->CreateBuffer(&bufferDesc, &initData, &vertexBuffer);
    if (FAILED(hr)) {
        std::cerr << "Ошибка создания вершинного буфера: " << std::hex << hr << std::endl;
        return;
    }
    D3D11_RASTERIZER_DESC rastDesc = {};
    rastDesc.FillMode = D3D11_FILL_SOLID;
    rastDesc.CullMode = D3D11_CULL_NONE; // Отключаем отсечение граней
    rastDesc.FrontCounterClockwise = FALSE;

    hr = game->display->d3dDevice->CreateRasterizerState(&rastDesc, (ID3D11RasterizerState**)&rastState);
    if (FAILED(hr)) return;
}

void TriangleComponent::Update() {
    DirectX::XMFLOAT4 points[8] = {
       { 0.5f, 0.5f, 0.5f, 1.0f }, { 1.0f, 0.0f, 0.0f, 1.0f },  // 0
       { -0.5f, -0.5f, 0.5f, 1.0f }, { 0.0f, 0.0f, 1.0f, 1.0f }, // 1
       { 0.5f, -0.5f, 0.5f, 1.0f }, { 0.0f, 1.0f, 0.0f, 1.0f },  // 2
       { -0.5f, 0.5f, 0.5f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }   // 3
    };

    D3D11_MAPPED_SUBRESOURCE mappedResource;
    if (SUCCEEDED(game->display->d3dContext->Map(vertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource))) {
        memcpy(mappedResource.pData, points, sizeof(points)); // Копируем весь массив
        game->display->d3dContext->Unmap(vertexBuffer, 0);
    }
}

void TriangleComponent::Draw() {
    auto context = game->display->d3dContext;

    context->OMSetRenderTargets(1, &game->display->renderTargetView, nullptr);
    float clearColor[] = { 0.2f, 0.4f, 0.8f, 1.0f };
    context->ClearRenderTargetView(game->display->renderTargetView, clearColor);

    UINT stride = sizeof(float) * 8;
    UINT offset = 0;
    context->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
    context->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0); // Добавлено!
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->IASetInputLayout(layout);
    context->RSSetState((ID3D11RasterizerState*)rastState);

    context->VSSetShader((ID3D11VertexShader*)vertexShader, nullptr, 0);
    context->PSSetShader((ID3D11PixelShader*)pixelShader, nullptr, 0);

    context->DrawIndexed(6, 0, 0); // 6 индексов
    game->display->swapChain->Present(1, 0);
}

void TriangleComponent::DestroyResources() {
    if (vertexShader) ((ID3D11VertexShader*)vertexShader)->Release();
    if (pixelShader) ((ID3D11PixelShader*)pixelShader)->Release();
    if (layout) ((ID3D11InputLayout*)layout)->Release();
    if (rastState) ((ID3D11RasterizerState*)rastState)->Release();
    if (vertexBuffer) {
        vertexBuffer->Release();
        vertexBuffer = nullptr;
    }if (indexBuffer) {
        indexBuffer->Release();
        indexBuffer = nullptr;
    }
    vertexShader = nullptr;
    pixelShader = nullptr;
    layout = nullptr;
    rastState = nullptr;
}