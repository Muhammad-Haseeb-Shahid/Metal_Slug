#pragma once
#include "../weapons/Weapon.h"

class ProjectileWeapon : public Weapon {
public:
    ProjectileWeapon() : Weapon() {}
    virtual ~ProjectileWeapon() {}
};

