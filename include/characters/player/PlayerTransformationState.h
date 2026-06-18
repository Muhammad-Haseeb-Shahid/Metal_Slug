#pragma once

#include "../../characters/Soldier.h"

class PlayerTransformationState : public TransformationState {
public:
    PlayerTransformationState();
    virtual ~PlayerTransformationState();

    void update(Soldier& soldier, float delta_time) override;
    void handle_input(Soldier& soldier) override;
};
