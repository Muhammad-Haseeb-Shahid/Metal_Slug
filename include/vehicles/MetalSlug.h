#pragma once

#include "Vehicle.h"

class MetalSlug : public Vehicle {
private:
    float cannon_cooldown;
    float gun_cooldown;
    bool is_crouched;
    float jump_force;
    float gravity;

public:
    MetalSlug();
    virtual void update(float dt) override;
    virtual void handle_input(float dt) override;
    
    void fire_cannon();
    void fire_gun();
};
