#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;

class Camera
{
private:
    View view;
    float view_width;
    float view_height;
    float level_width_px;
    float level_height_px;

public:
    Camera(float w, float h, float lvl_w, float lvl_h);
    void follow(float target_x, float target_y);
    void update_bounds(float lvl_w, float lvl_h);
    View& get_view();
    float getX();
    float getY();
};