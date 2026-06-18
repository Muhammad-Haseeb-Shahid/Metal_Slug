#pragma once


class Block {
public:
    int x, y;
    int type;
    bool destructible;
    bool is_indestructible;
    bool is_water;
    float water_fill_level;
    bool is_slant_right; // New slant support
    bool is_slant_left;

    Block();
    virtual ~Block();
};

