#pragma once

#include "../characters/Character.h"

class Projectile;

// Vehicle states defined as constants 
const int VSTATE_IDLE = 0;
const int VSTATE_DRIVING = 1;
const int VSTATE_FIRE = 2;
const int VSTATE_JUMP = 3;
const int VSTATE_ENTER = 4;
const int VSTATE_EXIT = 5;
const int VSTATE_CIDLE = 6;
const int VSTATE_CDRIVING = 7;
const int VSTATE_CFIRE = 8;
const int VSTATE_MAX = 9;

struct VehicleState {
    Texture* tex;
    Animation* anim;
    bool is_valid;
};

class Vehicle : public Character {
protected:
    bool is_occupied;
    // health/max_health now in DamagableEntity (hp/max_hp)
    float speed;
    
    VehicleState states[VSTATE_MAX];
    int current_state_idx;
    Projectile* pending_projectile;
    
public:
    Vehicle();
    virtual ~Vehicle();

    virtual void update(float dt) override;
    virtual void draw(RenderWindow& window) override;
    
    virtual void handle_input(float dt) = 0;
    
    void set_occupied(bool occupied) { is_occupied = occupied; }
    bool get_occupied() const { return is_occupied; }
    
    void add_state(int state_id, const char* path, int frame_width = 64, int frame_height = 64, float duration = 0.1f, bool loops = true);
    void set_state(int state_id);

    int get_health() const { return hp; }
    void repair(int amount);
    void take_damage(int amount, bool is_explosive = false) override;

    Projectile* pop_new_projectile();

    virtual void set_water_surface_y(float y) {}
};

class GroundVehicle : public Vehicle {
public:
    GroundVehicle() : Vehicle() {}
    virtual ~GroundVehicle() {}
};

class AerialVehicle : public Vehicle {
public:
    AerialVehicle() : Vehicle() {}
    virtual ~AerialVehicle() {}
};

class AquaticVehicle : public Vehicle {
public:
    AquaticVehicle() : Vehicle() {}
    virtual ~AquaticVehicle() {}
};
