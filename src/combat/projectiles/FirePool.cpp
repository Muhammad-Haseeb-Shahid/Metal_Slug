#include "../../../include/combat/projectiles/FirePool.h"

const float FirePool::MAX_LIFETIME    = 10.0f;
const float FirePool::DAMAGE_INTERVAL = 0.5f;  // 1 dmg per 0.5 s = 2 dmg/sec

FirePool::FirePool() : Projectile()
{
    damage   = 1;    // 1 dmg per tick (2 ticks/sec = 2 dmg/sec)
    lifetime_timer = 0.0f;
    damage_tick_timer = 0.0f;
    damage_ready  = false;
    vel_x = 0.0f;
    vel_y = 0.0f;
}

FirePool::~FirePool() {}

void FirePool::update(float delta_time)
{
    if (!is_active) return;

    lifetime_timer += delta_time;
    damage_tick_timer += delta_time;

    if (damage_tick_timer >= DAMAGE_INTERVAL)
    {
        damage_tick_timer = 0.0f;
        damage_ready = true;
    }

    if (lifetime_timer >= MAX_LIFETIME)
    {
        is_active = false;
    }

    // pool is stationary  just keep sprite pinned
    sprite.setPosition(pos_x, pos_y);
}

MyRect FirePool::get_bounds() const
{
    // 3 block radius centred on spawn point (192 px each side, 32 px tall)
    return MyRect(pos_x - 192.0f, pos_y - 16.0f, 384.0f, 48.0f);
}
