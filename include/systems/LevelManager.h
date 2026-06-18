#pragma once


#include "../world/level/Level.h"

class LevelManager {
private:
    Level* current_level;

public:
    LevelManager();
    virtual ~LevelManager();

    Level* create_level(int level_number);
    void destroy_level();
    Level* get_current_level() const { return current_level; }
};


