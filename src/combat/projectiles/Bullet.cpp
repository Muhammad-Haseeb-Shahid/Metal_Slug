#include "../../../include/combat/projectiles/Bullet.h"

Bullet::Bullet() : Projectile() {
    damage = 1;
    current_dir = -1;

    // Load base texture for default bounds and draw() fallback
    load_texture("resources/projectile/bullet/right.png"); // load default right-facing texture

    tex_up.loadFromFile("resources/projectile/bullet/up.png"); // load upward facing texture
    tex_down.loadFromFile("resources/projectile/bullet/down.png"); // load downward facing texture
    tex_left.loadFromFile("resources/projectile/bullet/left.png"); // load leftward facing texture
    tex_right.loadFromFile("resources/projectile/bullet/right.png"); // load rightward facing texture
}

Bullet::~Bullet() {} // empty destructor as textures are stack allocated

void Bullet::update(float delta_time) // updates bullet position and orientation
{
    Projectile::update(delta_time); // call base update for movement logic

    // Determine direction based on velocity
    int new_dir = current_dir; // cache current direction
    if (std::abs(vel_x) > std::abs(vel_y)) // check if horizontal velocity dominates
    {
        new_dir = (vel_x > 0) ? 3 : 2; // right : left
    }
    else // vertical velocity dominates
    {
        new_dir = (vel_y > 0) ? 1 : 0; // down : up
    }

    if (new_dir != current_dir) // check if direction changed
    {
        current_dir = new_dir; // update stored direction
        if (current_dir == 0) sprite.setTexture(tex_up, true); // switch to up texture
        else if (current_dir == 1) sprite.setTexture(tex_down, true); // switch to down texture
        else if (current_dir == 2) sprite.setTexture(tex_left, true); // switch to left texture
        else if (current_dir == 3) sprite.setTexture(tex_right, true); // switch to right texture

        origin_x = sprite.getLocalBounds().width / 2.0f; // recalculate horizontal origin
        origin_y = sprite.getLocalBounds().height / 2.0f; // recalculate vertical origin
    }
}