#pragma once


#include <SFML/Graphics.hpp>
#include "../world/level/Level.h"
#include "Camera.h"

using namespace sf;

class Renderer {
public:
    Renderer();
    virtual ~Renderer();

    void drawTerrain(Level* level, RenderWindow& window, Camera* cam);
};

