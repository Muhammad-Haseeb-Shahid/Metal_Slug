#include "../../include/combat/projectiles/BallisticProjectile.h"

BallisticProjectile::BallisticProjectile() : Projectile(), gravity(200.0f) {}
BallisticProjectile::~BallisticProjectile() {}

void BallisticProjectile::update(float delta_time)
{
    // apply gravity to vertical velocity
    vel_y += gravity * delta_time;
    Projectile::update(delta_time);
}

