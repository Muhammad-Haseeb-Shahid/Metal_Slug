#include "../../../include/enemies/infantry/GrenadeSoldier.h"
#include "../../../include/combat/projectiles/Grenade.h"
#include "../../../include/render/Animation.h"
#include <cmath>

GrenadeSoldier::GrenadeSoldier() : InfantryEnemy()
{
    hp = 2; 
    patrol_range = 120.0f; // defines maximum distance for horizontal patrolling

    // load walk animation sheet
    walk_texture = new sf::Texture(); // allocates new texture for walk animation
    if (walk_texture->loadFromFile("resources/animation/infantry_walk.png")) // loads texture data from disk
    {
        sprite.setTexture(*walk_texture); // applies texture to sprite
        
        animations[STATE_WALK] = new Animation(); // allocates new animation object for walking state
        animations[STATE_WALK]->setup_single_row(11, 0.1f, 64, 64, 0, 0); // configures animation row parameters
        animations[STATE_WALK]->set_looping(true); // sets walk animation to loop continuously
        
        animations[STATE_IDLE] = new Animation(); // allocates new animation object for idle state
        animations[STATE_IDLE]->setup_single_row(1, 0.1f, 64, 64, 0, 0); // configures idle frame
        
        animations[STATE_ATTACK] = new Animation(); // allocates new animation object for attacking state
        animations[STATE_ATTACK]->setup_single_row(1, 1.0f, 64, 64, 0, 0); // configures attack frame duration
        animations[STATE_ATTACK]->set_looping(false); // sets attack animation to play once
        
        animations[STATE_HURT] = new Animation(); // allocates new animation object for hurt state
        animations[STATE_HURT]->setup_single_row(1, 0.1f, 64, 64, 0, 0); // configures hurt frame
        
        animations[STATE_DEATH] = new Animation(); // allocates new animation object for death state
        animations[STATE_DEATH]->setup_single_row(1, 0.1f, 64, 64, 0, 0); // configures death frame
        animations[STATE_DEATH]->set_looping(false); // sets death animation to play once
    }
    
    // set origin and scale
    origin_x = 32.0f; // sets horizontal origin point
    origin_y = 64.0f; // sets vertical origin point
    sprite.setScale(3.0f, 3.0f); // applies scale to sprite for visibility
}

GrenadeSoldier::~GrenadeSoldier() // destructor cleans up allocated memory
{
    if (walk_texture) delete walk_texture; // deletes texture if it was allocated
}

void GrenadeSoldier::update(float delta_time) // processes per-frame logic updates
{
    // try to enter attack state if timer is up and we aren't already attacking/dying
    if (attack_timer <= 0.0f && current_state != STATE_DEATH && current_state != STATE_HURT && current_state != STATE_ATTACK) // checks if ready to attack and in valid state
    {
        // face player when attacking
        if (target_x > pos_x) move_direction = 1; // faces right if target is to the right
        else move_direction = -1; // faces left if target is to the left

        current_state = STATE_ATTACK; // transitions to attack state
        attack_timer = 5.0f; // sets total cooldown between attacks
        
        Grenade* g = new Grenade(); // allocates new grenade projectile
        float start_x = pos_x + (move_direction * 30.0f); // calculates horizontal spawn position
        float start_y = pos_y - 50.0f; // calculates vertical spawn position
        g->set_position(start_x, start_y); // applies calculated spawn position to grenade
        
        // calculate projectile initial velocity so grenade follows an arc towards the player
        float dx = target_x - start_x; // calculates desired horizontal displacement
        float dy = target_y - start_y; // calculates desired vertical displacement 

        // use the same gravity as grenade 
        const float gravity = 1500.0f; // defines constant gravity for trajectory calculation

        // heuristic time of flight based on horizontal distance, clamped to reasonable range
        float horizontal_dist = std::abs(dx); // retrieves absolute horizontal distance
        float t = 0.5f; // sets default time of flight
        if (horizontal_dist > 0.0f) // validates distance is non-zero
        {
            t = horizontal_dist / 400.0f; // calculates flight time based on 400 px/s horizontal baseline
        }
        if (t < 0.35f) t = 0.35f; // clamps minimum flight time
        if (t > 1.25f) t = 1.25f; // clamps maximum flight time

        // compute required initial velocities to reach (dx, dy) in time t
        float vx = dx / t; // calculates required horizontal velocity
        float vy = (dy - 0.5f * gravity * t * t) / t; // calculates required initial vertical velocity factoring gravity

        // clamp horizontal velocity to avoid absurd speeds
        const float max_horiz = 900.0f; // defines maximum allowed horizontal speed
        if (vx > max_horiz) vx = max_horiz; // clamps positive horizontal velocity
        if (vx < -max_horiz) vx = -max_horiz; // clamps negative horizontal velocity

        g->set_velocity(vx, vy); // applies calculated trajectory velocity to grenade
        pending_projectile = g; // queues grenade for game logic to process
    }

    InfantryEnemy::update(delta_time); // calls base infantry update logic
}
