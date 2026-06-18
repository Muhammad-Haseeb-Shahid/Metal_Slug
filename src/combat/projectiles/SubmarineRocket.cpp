#include <cmath>
#include "../../../include/combat/projectiles/SubmarineRocket.h"

SubmarineRocket::SubmarineRocket() : Projectile()
{
    damage = 2;
    if (texture.loadFromFile("resources/animation/enemy/submarine/rocket.png"))
    {
        // ROCKET Precise pixel 
        anim.setup_frames(11, 0.08f, 60, 46);
        anim.set_frame_position(0, 23, 21);
        anim.set_frame_position(1, 104, 21);
        anim.set_frame_position(2, 187, 21);
        anim.set_frame_position(3, 270, 21);
        anim.set_frame_position(4, 353, 21);
        anim.set_frame_position(5, 435, 21);
        anim.set_frame_position(6, 517, 21);
        anim.set_frame_position(7, 599, 21);
        anim.set_frame_position(8, 683, 21);
        anim.set_frame_position(9, 769, 21);
        anim.set_frame_position(10, 852, 21);

        anim.set_looping(true); // enable animation looping
        anim.play(); // start animation
        sprite.setTexture(texture); // assign texture to sprite
        origin_x = 30.0f; // set horizontal origin to center of width
        origin_y = 23.0f; // Half of 60x46 // set vertical origin to center of height
    }
}

SubmarineRocket::~SubmarineRocket() {}

void SubmarineRocket::update(float delta_time) // updates rocket position and animation
{
    if (!is_active) return; // skip if inactive

    // Apply velocity
    pos_x += vel_x * delta_time; // update horizontal position
    pos_y += vel_y * delta_time; // update vertical position

    // Rotate towards velocity
    float angle = std::atan2(vel_y, vel_x) * 180.0f / 3.14159f; // calculate angle from velocity vector
    sprite.setRotation(angle); // apply rotation to sprite

    anim.update(delta_time); // step through animation frames
    anim.apply_to_sprite(sprite); // update sprite texture rect

    // Sync base class position
    float __sx = sprite.getScale().x; // cache horizontal scale
    float __sy = sprite.getScale().y; // cache vertical scale
    float __angle = sprite.getRotation() * 3.14159265f / 180.0f; // convert rotation to radians
    float __cos_a = cos(__angle); // calculate cosine
    float __sin_a = sin(__angle); // calculate sine
    float __dx = origin_x * __sx * __cos_a - origin_y * __sy * __sin_a; // compute offset x
    float __dy = origin_x * __sx * __sin_a + origin_y * __sy * __cos_a; // compute offset y
    sprite.setPosition(pos_x - __dx, pos_y - __dy); // apply position with offset
}