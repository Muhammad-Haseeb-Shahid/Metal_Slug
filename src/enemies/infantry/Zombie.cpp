#include "../../include/enemies/infantry/Zombie.h"
#include "../../include/combat/projectiles/Bullet.h"
#include "../../include/render/Animation.h"
#include "../../include/characters/player/Player.h"

const float Zombie::SHOOT_COOLDOWN = 3.0f; // defines constant cooldown time between zombie attacks

Zombie::Zombie() : UndeadEnemy()
{
    hp = 5; // sets initial health points for zombie
    walk_speed = 0.8f; // sets movement speed for walking state
    shoot_timer = 0.0f; // resets attack cooldown timer

    // fallback to black.png
    load_texture("resources/static_sprites/zombie.png"); // loads static texture as fallback representation
    origin_x = 32.0f;
    origin_y = 64.0f; 
    sprite.setScale(3.0f, 3.0f); // scales sprite for visibility

    // setup fallback animations
    /*
    for (int i = 0; i < 5; i++)
    {
        animations[i] = new Animation();
        animations[i]->setup_single_row(1, 0.1f, 64, 64, 0, 0);
        animations[i]->set_looping(i != STATE_DEATH);
    }
    */ // commented out animation setup for future implementation
}

Zombie::~Zombie() {} // default destructor handles standard cleanup

void Zombie::update(float delta_time) // processes per-frame logic updates
{
    if (!is_alive) return; // skips update if entity is dead

    current_state = STATE_WALK; // forces state to walk continuously
    
    shoot_timer += delta_time; // increments attack cooldown timer
    float dist_to_player = std::abs(pos_x - target_x); // calculates horizontal distance to target player

    if (shoot_timer >= SHOOT_COOLDOWN && dist_to_player < 800.0f) // checks if ready to attack and within range
    {
        shoot_timer = 0.0f; // resets attack timer
        current_state = STATE_ATTACK; // sets state to attack

        Bullet* b = new Bullet(); // allocates new bullet projectile
        int move_dir = (target_x > pos_x) ? 1 : -1; // determines horizontal direction towards target
        b->set_position(pos_x + (move_dir * 40.0f), pos_y - 45.0f); // sets initial bullet position with offset
        b->set_velocity(move_dir * 250.0f, 0.0f); // applies horizontal velocity towards target
        pending_projectile = b; // queues bullet for game logic to process
    }

    UndeadEnemy::update(delta_time); // calls base undead enemy update logic
}


void Zombie::on_player_collision(Player& player) // handles physical intersection with player entity
{
    if (is_alive) // verifies zombie is still active
    {
        player.set_state(1); // state_undead triggers zombification on player
        player.take_damage(1); // inflicts damage to player health
    }
}
