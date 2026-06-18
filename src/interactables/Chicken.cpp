#include "../../include/interactables/Chicken.h"

Chicken::Chicken() : Enemy()
{
    hp = 1;
    is_alive = true;
    state_timer = 2.0f;
    is_walking = true;

    // Load textures for Chicken
    load_idle_texture("resources/animation/NPC/chicken_idle.png");
    load_walk_texture("resources/animation/NPC/chicken_walk.png");

    // Setup animations (64x64 pixels)
    // Chicken idle: 11 frames
    idle_anim = new Animation();
    idle_anim->setup_single_row(11, 0.15f, 64, 64, 0, 0);
    idle_anim->set_looping(true);

    // Chicken walk: 13 frames (29x26 per frame)
    walk_anim = new Animation();
    walk_anim->setup_single_row(13, 0.1f, 29, 26, 0, 0);
    walk_anim->set_looping(true);

    // Start with walking animation
    current_anim = walk_anim;
    current_anim->play();
    if (walk_texture_ptr != nullptr) sprite.setTexture(*walk_texture_ptr);

    // Origin at feet level (y=26 for walk frame)
    origin_x = 14.5f;
    origin_y = 26.0f;
    sprite.setScale(2.0f, 2.0f);
    velocity_y = 0.0f;
    gravity = 0.8f;
}

Chicken::~Chicken() {}

void Chicken::update(float delta_time)
{
    if (!is_alive) return;

    // Simple AI to alternate between walking and idling
    state_timer -= delta_time;
    if (state_timer <= 0.0f)
    {
        is_walking = !is_walking;
        state_timer = is_walking ? 3.0f : 2.0f; // Walk for 3s, idle for 2s

        if (is_walking)
        {
            if (current_anim != walk_anim)
            {
                current_anim = walk_anim;
                current_anim->reset();
                current_anim->play();
                if (walk_texture_ptr != nullptr) sprite.setTexture(*walk_texture_ptr);
                // Adjust origin for 29x26 walk sprite (feet at y=26)
                origin_x = 14.5f;
    origin_y = 26.0f;
            }
        }
        else
        {
            if (current_anim != idle_anim)
            {
                current_anim = idle_anim;
                current_anim->reset();
                current_anim->play();
                if (idle_texture_ptr != nullptr) sprite.setTexture(*idle_texture_ptr);
                // Adjust origin for 64x64 idle sprite (feet at y=44)
                origin_x = 32.0f;
    origin_y = 44.0f;
            }
        }
    }

    if (is_walking)
    {
        pos_x -= 30.0f * delta_time; // Chicken pecks/walks to the left
    }

    // Apply gravity
    if (!is_on_ground)
    {
        velocity_y += gravity;
    }
    else
    {
        velocity_y = 0.0f;
    }
    pos_y += velocity_y;

    // Advance animation
    update_animations(delta_time);

    // Apply physics
    Character::update(delta_time);
}
