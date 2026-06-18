#include "../../include/enemies/base/Enemy.h"
#include <cmath>

Enemy::Enemy() : Character()
{
    //  default health for basic enemies
    hp = 2;

    //  start in passive state until player is detected
    is_aggressive = false;

    //  start with no projectile pending to be spawned
    pending_projectile = nullptr;

    //  mark as alive so it renders and updates immediately
    is_alive = true;
}

Enemy::~Enemy()
{
    if (ai_state) delete ai_state;
}

void Enemy::take_damage(int amount, bool is_explosive)
{
    //  subtract damage from current health pool
    hp -= amount;

    //  if health reaches zero mark as dead to stop updates and drawing
    if (hp <= 0)
    {
        hp = 0;
        is_active = false;
    }
}


bool Enemy::is_player_in_range(float player_x, float player_y, float range)
{
    //  calculate horizontal and vertical distance
    float dx = pos_x - player_x;
    float dy = pos_y - player_y;

    //  calculate true distance using pythagorean theorem
    float distance = std::sqrt((dx * dx) + (dy * dy));

    //  return true if within the specified detection range
    return distance <= range;
}

void Enemy::set_target(float x, float y)
{
    //  update the internal knowledge of the player's position
    target_x = x;
    target_y = y;
}

Projectile* Enemy::pop_new_projectile()
{
    //  take the pending projectile
    Projectile* temp = pending_projectile;
    
    //  clear the pending slot so we don't spawn it twice
    pending_projectile = nullptr;
    
    //  return it to the caller (game loop)
    return temp;
}
