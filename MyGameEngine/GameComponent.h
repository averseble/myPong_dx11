#pragma once

class Game;

class GameComponent {
public:
    GameComponent(Game* game);
    virtual ~GameComponent();
    virtual void Initialize();
    virtual void Update();
    virtual void Draw();
    virtual void DestroyResources();

protected:
    Game* game;
};