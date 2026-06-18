#pragma once
#include "Projectile.h"

// inherits from base projectile to get shared properties like position and damage
class BallisticProjectile : public Projectile {
protected:
    float gravity; // force applied each frame to create arc trajectory

public:
    BallisticProjectile();
    virtual ~BallisticProjectile(); // virtual destructor ensures proper cleanup for derived types
    virtual void update(float delta_time) override; // overrides base update to apply gravity and move along arc
};

