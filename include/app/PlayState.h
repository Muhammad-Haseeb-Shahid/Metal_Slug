#pragma once

#include "../systems/EntityManager.h"
#include "../systems/LevelManager.h"
#include "../core/GameState.h"
using namespace sf;

class Game; // forward declaration of Game class to break dependency with PlayState

class PlayState : public GameState {
private:
    Game* game_context; // to access global resources like window and audio
    EntityManager* entity_manager; // to update and render all active entities
    LevelManager* level_manager; // to handle procedural terrain and collision data

public:
    PlayState(Game* game); // constructor takes game pointer to initialize context and managers
    virtual ~PlayState(); // virtual destructor to ensure proper cleanup of derived state resources

    void update(float dt) override; // override update method to process game logic physics and input each frame
    void render(RenderWindow& window) override; // override render method to draw all game elements to the window

};