#include "../../include/characters/POW.h"

POW::POW() : Enemy()
{
    is_rescued = false;
    // Using black.png but tinted yellow for the POW fallback
    load_texture("resources/enemy/black.png");
    origin_x = 32.0f;
    origin_y = 64.0f;
    sprite.setScale(2.0f, 3.0f);
    sprite.setColor(sf::Color::Yellow); 
    is_alive = true;
}

POW::~POW() = default;

void POW::update(float delta_time)
{
    if (is_rescued)
    {
        pos_y -= 3.0f; // POW "leaves" the screen when rescued
        if (pos_y < -100.0f) is_alive = false;
    }
    Character::update(delta_time);
}

void POW::rescue()
{
    is_rescued = true;
}
