#pragma once
#include "Projectile.h"

// Stationary burning pool spawned by FireBombGrenade on detonation.
// Covers a 3-block (192 px) radius, persists 10 s, deals 2 dmg/sec (1 dmg per 0.5 s tick).
class FirePool : public Projectile
{
private:
    float lifetime_timer;
    float damage_tick_timer;
    bool damage_ready;

    static const float MAX_LIFETIME;    // 10.0f seconds
    static const float DAMAGE_INTERVAL; // 0.5f seconds (2 dmg/sec)

public:
    FirePool();
    virtual ~FirePool();

    void update(float delta_time) override;
    MyRect get_bounds() const override;

    bool is_fire_type() const override { return true; }
    bool is_ready_to_damage() const override { return damage_ready; }

    // returns true each time a damage tick fires
    bool is_damage_ready() const  { return damage_ready; }
    // call after applying the tick so it resets
    void consume_damage_tick() override { damage_ready = false; }
};
