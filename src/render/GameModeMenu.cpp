#include "../../include/render/GameModeMenu.h"
#include "../../include/core/Config.h"

GameModeMenu::GameModeMenu()
{
    current_index = 0;
    is_selected = false;
    left_was_pressed = false;
    right_was_pressed = false;
    enter_was_pressed = false;
}

GameModeMenu::~GameModeMenu()
{
}

bool GameModeMenu::load() // loads menu assets and textures
{
    const char* paths[] = { "resources/ui/Game_Mode/TheGauntlet.png", "resources/ui/Game_Mode/InfiniteWorld.png", "resources/ui/Game_Mode/SelfPlay.png" }; // define texture paths

    for (int i = 0; i < 3; ++i) // loop through all three options
    {
        if (!textures[i].loadFromFile(paths[i])) // attempt to load each texture
        {
            return false; // return false if any load fails
        }
        textures[i].setSmooth(true); // enable smooth scaling for images
    }

    sprite.setTexture(textures[0]); // set initial sprite to first option

    // Scale to fit screen
    float scale_x = (float)SCREEN_X / (float)textures[0].getSize().x; // calculate horizontal scale ratio
    float scale_y = (float)SCREEN_Y / (float)textures[0].getSize().y; // calculate vertical scale ratio
    sprite.setScale(scale_x, scale_y); // apply scaling to sprite
    sprite.setPosition(0.0f, 0.0f); // position at top left corner

    return true; // return true on success
}

void GameModeMenu::update() // processes input and updates selection
{
    bool left = sf::Keyboard::isKeyPressed(sf::Keyboard::Left); // read left key state
    bool right = sf::Keyboard::isKeyPressed(sf::Keyboard::Right); // read right key state
    bool enter = sf::Keyboard::isKeyPressed(sf::Keyboard::Enter); // read enter key state

    if (left && !left_was_pressed) // detect left key press edge
    {
        current_index--; // move to previous option
        if (current_index < 0) current_index = 2; // wrap around to last option
        sprite.setTexture(textures[current_index]); // update sprite image
    }

    if (right && !right_was_pressed) // detect right key press edge
    {
        current_index++; // move to next option
        if (current_index > 2) current_index = 0; // wrap around to first option
        sprite.setTexture(textures[current_index]); // update sprite image
    }

    if (enter && !enter_was_pressed) // detect enter key press edge
    {
        is_selected = true; 
    }

    left_was_pressed = left; // update flag for next frame
    right_was_pressed = right; // update flag for next frame
    enter_was_pressed = enter; // update flag for next frame
}

void GameModeMenu::draw(sf::RenderWindow& window) // renders menu to window
{
    window.draw(sprite); // draw current selection image
}

void GameModeMenu::reset() // resets menu state for reuse
{
    is_selected = false; // clear selection flag
    // Synchronize flags with current keyboard state to prevent  rapidfire
    left_was_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Left); // sync left flag
    right_was_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Right); // sync right flag
    enter_was_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Enter); // sync enter flag
}