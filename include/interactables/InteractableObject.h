#pragma once


class InteractableObject {
public:
    virtual ~InteractableObject() {}
    virtual void interact() = 0;
};

