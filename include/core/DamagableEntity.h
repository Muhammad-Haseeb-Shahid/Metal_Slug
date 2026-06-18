#pragma once
#include "Entity.h"

class DamagableEntity : public Entity {
protected:
    int hp;
    int max_hp; // for full health restoration reference

public:
    DamagableEntity(int m_hp) : Entity(), hp(m_hp), max_hp(m_hp) {}
    virtual ~DamagableEntity() {} // virtual destructor ensures proper cleanup for derived damagable types

    virtual void take_damage(int amount, bool is_explosive = false) { // reduces health and deactivates entity if killed
        hp -= amount; // subtract damage amount from current health
        if (hp <= 0) { // check if health has dropped to zero or below
            hp = 0; // clamp health to zero to prevent negative values
            is_active = false; // deactivate entity to remove from game loop updates and rendering
        }
    }

    int get_hp() const { return hp; } // returns current health points for external checks
    int get_max_hp() const { return max_hp; } // returns maximum health points for hud or logic calculations
    bool is_alive_state() const { return hp > 0 && is_active; } // checks if entity is both healthy and active for game logic
};

