#pragma once
#include "Projectile.h"
using namespace sf;

class TaraBomb : public Projectile
{
private:
    float gravity; // constant downward force applied each frame to simulate ballistic arc
    bool exploded; // flag tracking if bomb has detonated to prevent double damage
    class Animation* explosion_anim; // pointer to animation object for explosion visual effect
    Texture* explosion_texture; // pointer to texture resource for explosion animation frames

public:
    TaraBomb();
    virtual ~TaraBomb(); // virtual destructor ensures proper cleanup of animation and texture pointers
    void update(float delta_time) override; // overrides update to apply gravity and check for ground impact
    void trigger_explosion() override; // initiates explosion animation and marks bomb as detonated
    bool has_exploded() const override { return exploded; } // returns explosion state for damage registration checks
    void deactivate() override; // cleans up resources and marks projectile for removal from game loop
};
