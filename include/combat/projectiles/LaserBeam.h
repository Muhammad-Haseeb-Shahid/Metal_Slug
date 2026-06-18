#pragma once
#include "Projectile.h"

// Instant beam projectile that pierces and expires quickly.
class LaserBeam : public Projectile
{
private:
    float lifetime;
    float max_lifetime;
    
    sf::Texture* start_texture;
    class Animation* start_anim;
    bool is_starting;

public:
    LaserBeam(bool start_anim_enabled = true);
    virtual ~LaserBeam();

    void update(float delta_time) override;
    MyRect get_bounds() const override;
    bool should_pierce() const override { return true; }
};

