#pragma once

#include "Vehicle.h"

class SlugFlyer : public Vehicle {
private:
    float missile_cooldown;
    float gun_cooldown;
    float tilt;
    int missile_ammo;

public:
    SlugFlyer();
    virtual void update(float dt) override;
    virtual void handle_input(float dt) override;
    
    void fire_missile();
    void fire_gun();
};
