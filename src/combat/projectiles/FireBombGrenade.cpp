#include "../../../include/combat/projectiles/FireBombGrenade.h"
#include "../../../include/combat/projectiles/FirePool.h"

FireBombGrenade::FireBombGrenade() : Grenade()
{
    fire_pool_spawned = false;
    damage = 5; // same blast damage as the standard hand grenade
}

FireBombGrenade::~FireBombGrenade() {}

void FireBombGrenade::update(float delta_time)
{
    // inherit the full ballistic arc and fuse logic from Grenade
    Grenade::update(delta_time);
}

bool FireBombGrenade::should_spawn_fire_pool() const
{
    // signal once exploded but pool not yet spawned
    return exploded && !fire_pool_spawned;
}

Projectile* FireBombGrenade::pop_sub_projectile()
{
    if (!should_spawn_fire_pool()) return nullptr;

    FirePool* pool = new FirePool();
    pool->set_position(get_explosion_x(), get_explosion_y());
    pool->load_texture("resources/projectile/grenade/fire_pool.png");
    
    mark_pool_spawned();
    return pool;
}
