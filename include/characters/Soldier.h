#pragma once
#include "Character.h"

class TransformationState {
public:
    virtual ~TransformationState() {}
    virtual void update(class Soldier& soldier, float delta_time) = 0;
    virtual void handle_input(class Soldier& soldier) = 0;
};

class Soldier : public Character {
protected:
    TransformationState* transformation_state;
    class Weapon* current_weapon;

public:
    Soldier() : Character(), transformation_state(nullptr), current_weapon(nullptr) {}
    virtual ~Soldier() {
        if (transformation_state) delete transformation_state;
    }

    // Make Soldier abstract
    virtual void handle_input() = 0;

    void set_transformation_state(TransformationState* state) {
        if (transformation_state) delete transformation_state;
        transformation_state = state;
    }

    TransformationState* get_transformation_state() const { return transformation_state; }
};
