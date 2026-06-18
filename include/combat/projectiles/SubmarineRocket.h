#pragma once
#include "Projectile.h"
#include "../../render/Animation.h"
using namespace sf;

class SubmarineRocket : public Projectile
{
private:
    Animation anim; // animation object managing frame sequence for rocket 
    Texture texture; // texture resource containing all animation frames for the rocket

public:
    SubmarineRocket(); 
    virtual ~SubmarineRocket(); // virtual destructor ensures proper cleanup of animation and texture resources
    void update(float delta_time) override; // overrides update to advance animation and apply underwater physics
    bool is_explosive() const override { return true; } // marks submarine rocket as explosive for splash damage on impact
};