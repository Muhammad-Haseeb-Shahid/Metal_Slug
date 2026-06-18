#pragma once
#include <SFML/Graphics/RenderWindow.hpp>
using namespace sf;


class GameState { // abstract base class for all game states like menu
public:
    virtual ~GameState() {} // virtual destructor ensures proper cleanup when switching states
    virtual void update(float dt) = 0; // pure virtual function for state-specific logic updates
    virtual void render(RenderWindow& window) = 0; // pure virtual function for state-specific rendering
};


//  for game states
const int STATE_INTRO = -1;
const int STATE_MENU = 0;
const int STATE_PLAYING = 1;
const int STATE_PAUSED = 2;
const int STATE_GAME_OVER = 3;
const int STATE_GAMEMODE = 4;
