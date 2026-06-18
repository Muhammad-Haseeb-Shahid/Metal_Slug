#include "../../include/render/StartMenu.h"
#include "../../include/core/Config.h"

StartMenu::StartMenu()
{
    current_index = 0;
    is_selected = false;
    up_was_pressed = false;
    down_was_pressed = false;
    enter_was_pressed = false;
}

StartMenu::~StartMenu()
{
}

bool StartMenu::load() // loads menu assets and textures
{
    const char* paths[] = { "resources/ui/Start_Menu/START.png", "resources/ui/Start_Menu/OPTIONS.png", "resources/ui/Start_Menu/CREDITS.png", "resources/ui/Start_Menu/EXIT.png" }; // define texture paths for four options

    for (int i = 0; i < 4; ++i) // loop through all four menu options
    {
        if (!textures[i].loadFromFile(paths[i])) // attempt to load each texture from file
        {
            return false; // return false if any load fails
        }
        textures[i].setSmooth(true); // enable smooth scaling for images
    }

    sprite.setTexture(textures[0]); // set initial sprite to START option

    // Scale to fit screen
    float scale_x = (float)SCREEN_X / (float)textures[0].getSize().x; // calculate horizontal scale ratio
    float scale_y = (float)SCREEN_Y / (float)textures[0].getSize().y; // calculate vertical scale ratio
    sprite.setScale(scale_x, scale_y); // apply scaling to sprite
    sprite.setPosition(0.0f, 0.0f); // position at top left corner

    return true; // return true on success
}

void StartMenu::update() // processes input and updates selection
{
    bool up = sf::Keyboard::isKeyPressed(sf::Keyboard::Up); // read up key state
    bool down = sf::Keyboard::isKeyPressed(sf::Keyboard::Down); // read down key state
    bool enter = sf::Keyboard::isKeyPressed(sf::Keyboard::Enter); // read enter key state

    if (up && !up_was_pressed) // detect up key press edge
    {
        current_index--; // move to previous option
        if (current_index < 0) current_index = 3; // wrap around to last option
        sprite.setTexture(textures[current_index]); // update sprite image
    }

    if (down && !down_was_pressed) // detect down key press edge
    {
        current_index++; // move to next option
        if (current_index > 3) current_index = 0; // wrap around to first option
        sprite.setTexture(textures[current_index]); // update sprite image
    }

    if (enter && !enter_was_pressed) // detect enter key press edge
    {
        is_selected = true; // confirm selection
    }

    up_was_pressed = up; // update flag for next frame
    down_was_pressed = down; // update flag for next frame
    enter_was_pressed = enter; // update flag for next frame
}

void StartMenu::draw(sf::RenderWindow& window) // renders menu to window
{
    window.draw(sprite); // draw current selection image
}

void StartMenu::reset() // resets menu state for reuse
{
    is_selected = false; // clear selection flag
    // synchronize flags with current keyboard state to prevent rapid press
    up_was_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Up); // sync up flag
    down_was_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Down); // sync down flag
    enter_was_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Enter); // sync enter flag
}