#pragma once

class EnemyAIState {
public:
    virtual ~EnemyAIState() {}
    virtual void update(class Enemy& enemy, float delta_time) = 0;
};
