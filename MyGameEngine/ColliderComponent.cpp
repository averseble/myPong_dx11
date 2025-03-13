#include "ColliderComponent.h"

// ColliderComponent
ColliderComponent::ColliderComponent(Game* game, GameObject* parent, float width, float height)
    : GameComponent(game), parentObject(parent), width(width), height(height), position({ 0,0 }) {
}

bool ColliderComponent::CheckCollision(const ColliderComponent* other) const {
    DirectX::XMFLOAT2 otherPos = other->GetPosition();
    DirectX::XMFLOAT2 otherSize = other->GetSize();

    return (position.x < otherPos.x + otherSize.x &&
        position.x + width > otherPos.x &&
        position.y < otherPos.y + otherSize.y &&
        position.y + height > otherPos.y);
}

void ColliderComponent::SetPosition(float x, float y) {
    position = { x, y };
}
