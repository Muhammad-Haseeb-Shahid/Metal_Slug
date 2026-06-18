#pragma once
#include "Projectile.h"
#include "../../render/Animation.h"

class Grenade : public Projectile
{
protected:
    float timer;
    float max_lifetime;
    float gravity;

    bool  exploded;
    float explosion_x;
    float explosion_y;
    float explosion_radius; // 3-block radius (192 pixels at 64px/block)
    
    Animation* explosion_anim;
    sf::Texture* explosion_texture;
public:
    Grenade();
    virtual ~Grenade();
    void update(float delta_time) override;
    bool is_explosive() const override { return true; }

    // trigger detonation at current position
    void trigger_explosion() override;
    virtual void deactivate() override;

    bool  has_exploded() const override { return exploded; }
    bool  is_detonated() const override { return exploded; }
    float get_explosion_x() const { return explosion_x; }
    float get_explosion_y() const { return explosion_y; }
    float get_explosion_radius() const { return explosion_radius; }
};
