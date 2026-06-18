#include <cmath>
#include "../../../include/combat/projectiles/FlameStream.h"

FlameStream::FlameStream() : Projectile() // constructor initializes base projectile properties
{
    lifetime = 0.0f; // resets lifetime tracking counter
    max_lifetime = 0.40f; // increased lifetime to see the animation
    tick_timer = 0.0f; // resets tick timer for damage intervals
    tick_interval = 0.5f; // sets interval between damage ticks
    damage_ready = true; // damage immediately upon spawn

    // 1 damage per tick, two ticks per second = 2 hp/sec
    damage = 1; // sets base damage per tick
    vel_x = 0.0f; // initializes horizontal velocity
    vel_y = 0.0f; // initializes vertical velocity

    anim = nullptr; // initializes animation pointer to null
    texture_ptr = nullptr; // initializes texture pointer to null
}

FlameStream::~FlameStream() // destructor cleans up allocated memory
{
    if (anim) delete anim; // deletes animation object if it exists
    if (texture_ptr) delete texture_ptr; // deletes texture object if it exists
}

void FlameStream::load_texture(const char* filepath) // loads texture from file and configures animation
{
    // cleanup previous if any
    if (anim) delete anim; // deletes existing animation
    if (texture_ptr) delete texture_ptr; // deletes existing texture

    texture_ptr = new Texture(); // allocates new texture
    if (texture_ptr->loadFromFile(filepath)) // loads texture data from disk
    {
        anim = new Animation(); // allocates new animation object
        
        // 1 row 19 frames, each frame 64x35.
        int frame_count = 19; // sets total number of frames in sprite sheet
        int frame_w = 64; // sets width of individual frame
        int frame_h = 35; // sets height of individual frame

        anim->setup_single_row(frame_count, 0.02f, frame_w, frame_h, 0, 0); // configures animation row parameters
        anim->play(); // starts playing the animation
        sprite.setTexture(*texture_ptr); // applies texture to sprite
        sprite.setScale(2.5f, 2.5f); // scales sprite for visibility

        // adjust origin to left center for the flame stream base
        origin_x = 0.0f; // sets horizontal origin to left edge
        origin_y = ((float)frame_h / 2.0f) + 96.0f; // sets vertical origin to center with offset
    }
}

void FlameStream::update(float delta_time) // updates flame stream logic and animation state
{
    if (!is_active) return; // skips update if projectile is inactive

    lifetime += delta_time; // increments lifetime by elapsed time
    tick_timer += delta_time; // increments damage tick timer

    if (tick_timer >= tick_interval) // checks if enough time passed for another damage tick
    {
        tick_timer = 0.0f; // resets tick timer
        damage_ready = true; // readies next instance of damage
    }

    if (lifetime >= max_lifetime) // checks if maximum lifetime has been reached
    {
        is_active = false; // deactivates projectile after duration
    }

    // update animation frame
    if (anim != nullptr) // checks if animation object exists
    {
        anim->update(delta_time); // updates animation progress
        anim->apply_to_sprite(sprite); // applies current frame rect to sprite
    }
}

MyRect FlameStream::get_bounds() const // calculates collision bounding box
{
    // 5 block stream range (5 * 64 = 320 px)
    float w = 320.0f; // sets fixed width for flame bounding box
    float left = pos_x; // defaults left bound to current position
    if (sprite.getScale().x < 0.0f) left = pos_x - w; // adjusts left bound if facing left

    return MyRect(left, pos_y - 24.0f, w, 48.0f); // returns calculated bounding box rectangle
}

