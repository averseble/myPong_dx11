#include "Game.h"
#include "GameComponent.h"

GameComponent::GameComponent(Game* game) : game(game) {}
GameComponent::~GameComponent() {}
void GameComponent::Initialize() {}
void GameComponent::Update() {}
void GameComponent::Draw() {}
void GameComponent::DestroyResources() {}