#pragma once
#include "Grenade.h"

// Eri's default grenade: identical ballistic arc as the hand grenade,
// plus spawns a 3 block fire pool on detonation (10 s / 2 dmg per sec).
class FireBombGrenade : public Grenade
{
private:
    bool fire_pool_spawned;

public:
    FireBombGrenade();
    virtual ~FireBombGrenade();

    void update(float delta_time) override;

    bool is_fire_type() const override { return true; }
    // hook for Game loop to know if we should spawn the fire pool
    bool should_trigger_sub_event() const { return should_spawn_fire_pool(); }

    // returns true once, immediately after explosion, before pool is created
    bool should_spawn_fire_pool() const;
    void mark_pool_spawned() { fire_pool_spawned = true; }

    Projectile* pop_sub_projectile() override;
};
