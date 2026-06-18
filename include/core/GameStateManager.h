#pragma once

#include "GameState.h"
using namespace sf;

class GameStateManager { // manager class responsible for transitioning between game states
private:
    GameState* current_state; // pointer to the currently active game state object

public:
    GameStateManager(); // constructor initializes manager with default state
    ~GameStateManager(); // destructor cleans up current state memory to prevent leaks

    void change_state(GameState* new_state); // switches to new state and deletes previous one
    void update(float dt); // delegates update call to current active state
    void render(RenderWindow& window); // delegates render call to current active state
};