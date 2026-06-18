#include "../../include/enemies/base/UndeadEnemy.h"
#include "../../include/render/Animation.h"

UndeadEnemy::UndeadEnemy() : Enemy()
{
    walk_speed = 1.0f;
    current_state = STATE_IDLE;
    previous_state = -1;
    state_timer = 0.0f;
    
    for (int i = 0; i < 5; i++) animations[i] = nullptr;
}

UndeadEnemy::~UndeadEnemy()
{
    for (int i = 0; i < 5; i++) if (animations[i]) delete animations[i];
}

void UndeadEnemy::update(float delta_time)
{
    if (!is_alive && current_state != STATE_DEATH) return;

    // Base undead logic: move toward player slowly
    if (current_state == STATE_WALK)
    {
        if (target_x > pos_x)
        {
            pos_x += walk_speed;
            set_scale(std::abs(sprite.getScale().x), sprite.getScale().y);
        }
        else
        {
            pos_x -= walk_speed;
            set_scale(-std::abs(sprite.getScale().x), sprite.getScale().y);
        }
    }

    // Basic physics / gravity
    if (!get_is_on_ground())
    {
        velocity_y += 0.8f;
    }
    else
    {
        velocity_y = 0.0f;
    }
    pos_y += velocity_y;

    // Sync animation
    if (animations[current_state])
    {
        animations[current_state]->update(delta_time);
        animations[current_state]->apply_to_sprite(sprite);
    }
    
    Character::update(delta_time);
}
