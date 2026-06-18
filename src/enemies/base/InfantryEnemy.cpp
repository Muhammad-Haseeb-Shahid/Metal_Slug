#include "../../include/enemies/base/InfantryEnemy.h"
#include "../../include/render/Animation.h"

InfantryEnemy::InfantryEnemy() : Enemy()
{
    patrol_range = 100.0f;
    distance_moved = 0.0f;
    move_direction = 1;

    current_state = STATE_IDLE;
    previous_state = -1;
    
    //  initialize attack timer to zero so first shot can happen soon
    attack_timer = 0.0f;
    velocity_y = 0.0f;
    hurt_timer = 0.0f;
    is_death_finished = false;

    // Initialize animation array
    for (int i = 0; i < 5; i++)
    {
        animations[i] = nullptr;
    }
}

InfantryEnemy::~InfantryEnemy()
{
    for (int i = 0; i < 5; i++)
    {
        if (animations[i]) delete animations[i];
    }
}

void InfantryEnemy::update(float delta_time)
{
    // If death animation is complete, we stop processing entirely
    if (is_death_finished) return;

    if (attack_timer > 0.0f) attack_timer -= delta_time;

    //STATE DETERMINATION
    int target_state = STATE_IDLE;

    if (hp <= 0)
    {
        target_state = STATE_DEATH;
    }
    // Death state locking: Once death starts, it cannot be interrupted
    if (current_state == STATE_DEATH)
    {
        target_state = STATE_DEATH;
    }
    else
    {
        if (hurt_timer > 0.0f)
        {
            target_state = STATE_HURT;
            hurt_timer -= delta_time;
        }
        else if (current_state == STATE_ATTACK)
        {
            // Stay in attack state until animation finishes
            if (animations[STATE_ATTACK] && !animations[STATE_ATTACK]->is_finished())
            {
                target_state = STATE_ATTACK;
            }
        }
        else if (abs(move_direction) > 0 && is_on_ground)
        {
            target_state = STATE_WALK;
        }
    }

    //  STATE TRANSITION SYSTEM
    if (target_state != current_state)
    {
        previous_state = current_state;
        current_state = target_state;

        if (animations[current_state])
        {
            animations[current_state]->reset();
            animations[current_state]->play();
        }
    }

    // LOGIC BASED ON STATE
    if (current_state == STATE_DEATH)
    {
        if (animations[STATE_DEATH] && animations[STATE_DEATH]->is_finished())
        {
            is_death_finished = true;
            is_alive = false;
        }
        return; // Stop processing other logic while dying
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

    // Movement/Behavior logic
    if (current_state == STATE_WALK)
    {
        float speed = 1.5f;
        float move_step = speed * (float)move_direction;
        pos_x += move_step;
        distance_moved += abs(move_step);

        if (distance_moved >= patrol_range)
        {
            move_direction *= -1;
            distance_moved = 0.0f;
        }
        
        // Facing direction (Flipped because original sprites face left)
        if (move_direction > 0)
            set_scale(-std::abs(sprite.getScale().x), sprite.getScale().y);
        else
            set_scale(std::abs(sprite.getScale().x), sprite.getScale().y);
    }

    //ANIMATION UPDATE
    if (animations[current_state])
    {
        animations[current_state]->update(delta_time);
        animations[current_state]->apply_to_sprite(sprite);
    }

    // Sync sprite position
    Character::update(delta_time);
}