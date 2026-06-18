#pragma once
#include "../enemies/base/Enemy.h"

class POW : public Enemy
{
private:
    bool is_rescued;
public:
    POW();
    virtual ~POW();
    void update(float delta_time) override;
    void rescue();
};
