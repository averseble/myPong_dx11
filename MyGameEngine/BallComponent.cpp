#include "BallComponent.h"

//BallComponent::BallComponent(Game* game) : GameObject(game) {
//   // mesh = AddComponent(new RectangleComponent(game, 20.0f, 20.0f, { 1,1,1,1 }));
//   // collider = AddComponent(new ColliderComponent(game, this, 20.0f, 20.0f));
//}
//
//void BallComponent::Update() {
//   /*auto pos = collider->GetPosition();
//
//    if (pos.y > 380 || pos.y < -380) velocity.y *= -1;
//
//    for (auto comp : game->components) {
//        if (auto paddle = dynamic_cast<PaddleComponent*>(comp)) {
//            if (collider->CheckCollision(paddle->GetComponent<ColliderComponent>())) {
//                velocity.x *= -1;
//            }
//        }
//    }
//
//    pos.x += velocity.x;
//    pos.y += velocity.y;
//    collider->SetPosition(pos.x, pos.y);
//    //mesh->SetPosition(pos.x, pos.y);
//
//    if (pos.x > 400 || pos.x < -400) {
//        collider->SetPosition(0, 0);
//      //  mesh->SetPosition(0, 0);
//    }*/ 
//}