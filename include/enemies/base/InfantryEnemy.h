#pragma once
#include "Enemy.h"

class InfantryEnemy : public Enemy
{
protected:

    //  distance enemy can walk from its spawn point
    float patrol_range;

    //  tracks distance moved for simple left-right patrol
    float distance_moved;
    float velocity_y;

    //  direction of movement (1 for right, -1 for left)
    int move_direction;

    //  behavioral states for infantry units defined as constants
    static const int STATE_IDLE = 0;
    static const int STATE_WALK = 1;
    static const int STATE_ATTACK = 2;
    static const int STATE_HURT = 3;
    static const int STATE_DEATH = 4;

    Animation* animations[5];
    int current_state;
    int previous_state;

    float hurt_timer;
    bool is_death_finished;

    //  cooldown between attacks
    float attack_timer;

public:

    //  constructor initializes patrol values
    InfantryEnemy();

    //  virtual destructor
    virtual ~InfantryEnemy();

    //  common infantry behavior for movement and shooting
    void update(float delta_time) override;
};

