#include "../../../include/combat/projectiles/Rocket.h"
#include <cmath>

Rocket::Rocket() : Projectile(), gravity(2000.0f) // constructor initializes base projectile and sets gravity
{
    damage = 5; // sets base damage dealt by rocket
    // gravity controls steepness of ballistic arc
    current_dir = -1; // initializes current direction to invalid state

    // load base texture for default bounds and draw fallback
    load_texture("resources/projectile/rocket/right.png");

    tex_up.loadFromFile("resources/projectile/rocket/up.png"); // loads upward facing rocket texture
    tex_down.loadFromFile("resources/projectile/rocket/down.png"); // loads downward facing rocket texture
    tex_left.loadFromFile("resources/projectile/rocket/left.png"); // loads leftward facing rocket texture
    tex_right.loadFromFile("resources/projectile/rocket/right.png"); // loads rightward facing rocket texture
}

Rocket::~Rocket() {} // default destructor handles standard cleanup

void Rocket::update(float delta_time) // updates rocket physics and appearance
{
    // apply gravity manually to vel_y for steep arc
    vel_y += gravity * delta_time; // increases vertical velocity based on gravity and time
    Projectile::update(delta_time); // calls base update to apply velocity to position

    // determine direction based on velocity
    int new_dir = current_dir; // stores current direction for comparison
    if (std::abs(vel_x) > std::abs(vel_y)) // checks if horizontal movement dominates
    {
        new_dir = (vel_x > 0) ? 3 : 2; // sets direction to right if moving right else left
    }
    else // vertical movement dominates
    {
        new_dir = (vel_y > 0) ? 1 : 0; // sets direction to down if moving down else up
    }

    if (new_dir != current_dir) // checks if direction has changed
    {
        current_dir = new_dir; // updates current direction state
        if (current_dir == 0) sprite.setTexture(tex_up, true); // applies upward texture
        else if (current_dir == 1) sprite.setTexture(tex_down, true); // applies downward texture
        else if (current_dir == 2) sprite.setTexture(tex_left, true); // applies leftward texture
        else if (current_dir == 3) sprite.setTexture(tex_right, true); // applies rightward texture

        origin_x = sprite.getLocalBounds().width / 2.0f; // calculates horizontal center of new texture
        origin_y = sprite.getLocalBounds().height / 2.0f; // calculates vertical center of new texture
    }

    // apply sprite rotation to match travel direction
    float angle = std::atan2(vel_y, vel_x) * 180.0f / 3.14159265f; // calculates angle in degrees based on velocity vector
    sprite.setRotation(angle); // applies calculated angle to sprite rotation
}
