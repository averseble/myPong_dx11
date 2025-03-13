#pragma once
#include "Game.h"
#include "GameComponent.h"
#include <vector>

class GameObject : public GameComponent {
public:
    GameObject(Game* game);
    virtual ~GameObject();

    template<typename T>
    T* AddComponent(T* component) {
        components.push_back(component);
        return component;
    }

    template<typename T>
    T* GetComponent() {
        for (auto comp : components) {
            T* result = dynamic_cast<T*>(comp);
            if (result) return result;
        }
        return nullptr;
    }

    void Initialize() override;
    void Update() override;
    void Draw() override;

protected:
    std::vector<GameComponent*> components;
};
