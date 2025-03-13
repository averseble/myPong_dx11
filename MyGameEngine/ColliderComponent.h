#pragma once
#include "Game.h"
#include "GameComponent.h"
#include <d3d.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <directxmath.h>
#include "GameObject.h"

class GameObject;

class ColliderComponent : public GameComponent {
public:
    ColliderComponent(Game* game, GameObject* parent, float width, float height);
    bool CheckCollision(const ColliderComponent* other) const;
    void SetPosition(float x, float y);
    DirectX::XMFLOAT2 GetPosition() const { return position; }
    DirectX::XMFLOAT2 GetSize() const { return { width, height }; }

private:
    GameObject* parentObject;
    DirectX::XMFLOAT2 position;
    float width, height;
};
