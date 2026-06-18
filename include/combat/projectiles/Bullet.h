#pragma once
#include "Projectile.h"
using namespace sf;

class Bullet : public Projectile
{
private:
//tecture for bullet sprite when moving in diff dir.
    Texture tex_up;
    Texture tex_down;
    Texture tex_left;
    Texture tex_right;
    int current_dir; // 0=up, 1=down, 2=left, 3=right
public:
    Bullet();
    virtual ~Bullet(); // for proper cleanup of texture resources
    void update(float delta_time) override; // overrides base update to handle directional movement and texture switching

};
