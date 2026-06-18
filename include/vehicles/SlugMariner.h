#pragma once

#include "Vehicle.h"

class SlugMariner : public Vehicle {
private:
    float torpedo_cooldown;
    int ammo_horizontal;
    int ammo_vertical;
    int ammo_reverse;

    static const int MISSILE_HORIZONTAL = 0;
    static const int MISSILE_VERTICAL = 1;
    static const int MISSILE_REVERSE = 2;

public:
    SlugMariner();
    virtual void update(float dt) override;
    virtual void handle_input(float dt) override;
    
    void fire_missile(int type);

    void set_water_surface_y(float y) override { water_y = y; }

private:
    float water_y;
};
