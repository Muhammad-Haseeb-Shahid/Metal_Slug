#pragma once

#include "GameState.h"
#include "../systems/EntityManager.h"
#include "../systems/LevelManager.h"

class Game;

class PlayState : public GameState {
private:
    Game* game_context;
    EntityManager* entity_manager;
    LevelManager* level_manager;

public:
    PlayState(Game* game);
    virtual ~PlayState();

    void update(float dt) override;
    void render(sf::RenderWindow& window) override;
};
