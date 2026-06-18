#pragma once
#include "../enemies/base/Enemy.h"

class Chicken : public Enemy
{
private:
    float state_timer;
    bool is_walking;
    float gravity;

public:
    Chicken();
    virtual ~Chicken();
    Enemy* clone() const override { return new Chicken(); }

    void update(float delta_time) override;
};
