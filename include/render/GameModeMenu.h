#pragma once
#include <SFML/Graphics.hpp>

class GameModeMenu
{
private:
    sf::Texture textures[3];
    sf::Sprite sprite;
    int current_index;
    bool is_selected;

    // input flags to prevent rapid cycling
    bool left_was_pressed;
    bool right_was_pressed;
    bool enter_was_pressed;

public:
    GameModeMenu();
    ~GameModeMenu();

    bool load();
    void update();
    void draw(sf::RenderWindow& window);

    int get_selection() const { return current_index; }
    bool selected() const { return is_selected; }
    void reset();
};
