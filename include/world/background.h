#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;

class Background
{
private:
    Texture* bg_texture_ptr;
    Sprite bg_sprite;
    float scroll_speed;
    float scroll_offset;
    int screen_width;
    int screen_height;

public:
    Background(int w, int h);
    ~Background();

    void load_texture(const char* file_path);
    void set_scroll_speed(float speed);
    void update(float delta_time);
    void draw(RenderWindow& window, View& camera_view);
};