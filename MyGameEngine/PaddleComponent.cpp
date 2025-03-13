#include "PaddleComponent.h"
#include "ColliderComponent.h"


//PaddleComponent::PaddleComponent(Game* game, bool isLeft) : GameObject(game) {
//   // mesh = AddComponent(new TriangleComponent(game, 20.0f, 100.0f, { 1,1,1,1 }));
//    collider = AddComponent(new ColliderComponent(game, this, 20.0f, 100.0f));
//
//    float startX = isLeft ? -350.0f : 350.0f;
//    collider->SetPosition(startX, 0);
//    //mesh->SetPosition(startX, 0);
//}
//void PaddleComponent::Update() {
//    float speed = 0.5f;
//    float newY = collider->GetPosition().y;
//
//    if (isLeftPaddle) {
//        //if (game->inputDevice->IsKeyDown('W')) newY += speed;
//        //if (game->inputDevice->IsKeyDown('S')) newY -= speed;
//    }
//    else {
//        //if (game->inputDevice->IsKeyDown(VK_UP)) newY += speed;
//        //if (game->inputDevice->IsKeyDown(VK_DOWN)) newY -= speed;
//    }
//
//    if (newY > 300) newY = 300;
//    if (newY < -300) newY = -300;
//
//    collider->SetPosition(collider->GetPosition().x, newY);
//    //mesh->SetPosition(collider->GetPosition().x, newY);
//}
