#include "GameObject.h"

GameObject::GameObject(Game* game) : GameComponent(game) {}
GameObject::~GameObject() {
    for (auto comp : components) delete comp;
}
void GameObject::Initialize() {
    GameComponent::Initialize();
    for (auto comp : components) comp->Initialize();
}
void GameObject::Update() {
    for (auto comp : components) comp->Update();
}
void GameObject::Draw() {
    for (auto comp : components) comp->Draw();
}