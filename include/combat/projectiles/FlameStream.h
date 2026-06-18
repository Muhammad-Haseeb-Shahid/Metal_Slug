#pragma once
#include "Projectile.h"
#include "../../render/Animation.h"

// Short-lived stream in front of player. Deals 2 hp/sec as 1 dmg per 0.5 sec tick.
class FlameStream : public Projectile
{
private:
    float lifetime;
    float max_lifetime;
    float tick_timer;
    float tick_interval;
    bool  damage_ready;

    Animation* anim;
    Texture* texture_ptr;

public:
    FlameStream();
    virtual ~FlameStream();

    void update(float delta_time) override;
    void load_texture(const char* filepath) override;
    MyRect get_bounds() const override;
    bool should_pierce() const override { return true; }

    bool is_fire_type() const override { return true; }
    bool is_ready_to_damage() const override { return damage_ready; }

    bool is_damage_ready() const { return damage_ready; }
    void consume_damage_tick() override { damage_ready = false; }
};

