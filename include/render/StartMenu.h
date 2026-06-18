#pragma once
#include <SFML/Graphics.hpp>

class StartMenu
{
private:
    sf::Texture textures[4];
    sf::Sprite sprite;
    int current_index;
    bool is_selected;
    
    // input flags to prevent rapid cycling
    bool up_was_pressed;
    bool down_was_pressed;
    bool enter_was_pressed;

public:
    StartMenu();
    ~StartMenu();

    bool load();
    void update();
    void draw(sf::RenderWindow& window);

    int get_selection() const { return current_index; }
    bool selected() const { return is_selected; }
    void reset();
};
