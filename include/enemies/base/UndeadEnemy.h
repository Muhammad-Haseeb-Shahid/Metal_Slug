#pragma once
#include "Enemy.h"

class UndeadEnemy : public Enemy
{
protected:
    float walk_speed;
    
    // Shared constants for all undead types
    static const int STATE_IDLE = 0;
    static const int STATE_WALK = 1;
    static const int STATE_ATTACK = 2;
    static const int STATE_HURT = 3;
    static const int STATE_DEATH = 4;
    
    // Pointers for animations (inherited but managed by subclasses)
    class Animation* animations[5];
    int current_state;
    int previous_state;
    float state_timer;

public:
    UndeadEnemy();
    virtual ~UndeadEnemy();
    
    virtual void update(float delta_time) override;
};
