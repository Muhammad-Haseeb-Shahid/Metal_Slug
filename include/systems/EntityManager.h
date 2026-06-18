#pragma once


#include "../core/Entity.h"

class EntityManager {
private:
    static const int MAX_ENTITIES = 1000;
    Entity** entities;
    int entity_count;

public:
    EntityManager();
    virtual ~EntityManager();

    void add_entity(Entity* entity);
    void remove_dead_entities();
    void update_all(float delta_time);
    void render_all(sf::RenderWindow& window);
};

