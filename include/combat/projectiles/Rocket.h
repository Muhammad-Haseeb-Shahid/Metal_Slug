#pragma once
#include "Projectile.h"
using namespace sf;

// a ballistic projectile that accelerates downward under gravity
class Rocket : public Projectile
{
private:

  //tecture for rocket sprite when moving in diff dir.
    Texture tex_up;
    Texture tex_down;
    Texture tex_left;
    Texture tex_right;
    int current_dir; // 0=up, 1=down, 2=left, 3=right
    float gravity;   // gravity acceleration 
public:
    Rocket(); // constructor initializes gravity value and directional textures
    virtual ~Rocket(); // virtual destructor ensures proper cleanup of texture resources
    void update(float delta_time) override; // overrides base update to apply gravity and update position
    bool is_explosive() const override { return true; } // marks rocket as explosive for area damage calculation on impact
};
