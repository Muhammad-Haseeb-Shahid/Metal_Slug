#include "../../core/Entity.h"
#include "../projectiles/Projectile.h"

class Weapon : public Entity { 
protected:
    Projectile* projectile_prototype; // pointer to prototype projectile used for cloning when firing

public:
    Weapon() : Entity(), projectile_prototype(nullptr) {} // constructor initializes base entity and nullifies prototype
    virtual ~Weapon() {} // virtual destructor ensures proper cleanup for derived weapon types

    virtual void fire(float x, float y, float vx, float vy) = 0; // pure virtual function for firing logic with position and velocity

    void set_projectile_prototype(Projectile* proto) { projectile_prototype = proto; } // sets the prototype projectile for this weapon
    Projectile* get_projectile_prototype() const { return projectile_prototype; } // returns the current projectile prototype pointer

    void update(float delta_time) override {} // empty update as weapons are static equipment not dynamic entities
    MyRect get_bounds() const override { return MyRect(0, 0, 0, 0); } // returns zero sized bounds as weapons have no physical collision box
};
