#include "../../include/world/level/Block.h"


Block::Block() : x(0), y(0), type(0), destructible(false), is_indestructible(false), is_water(false), water_fill_level(0.0f), is_slant_right(false), is_slant_left(false) {}
Block::~Block() {}

