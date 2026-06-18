#include "../../include/systems/EntityManager.h"

EntityManager::EntityManager() {
    entity_count = 0;
    entities = new Entity*[MAX_ENTITIES];
    for (int i = 0; i < MAX_ENTITIES; i++) {
        entities[i] = nullptr;
    }
}

EntityManager::~EntityManager() {
    for (int i = 0; i < entity_count; i++) {
        if (entities[i] != nullptr) {
            delete entities[i];
            entities[i] = nullptr;
        }
    }
    delete[] entities;
}

void EntityManager::add_entity(Entity* entity) {
    if (entity == nullptr) return;
    if (entity_count < MAX_ENTITIES) {
        entities[entity_count] = entity;
        entity_count++;
    } else {
        delete entity; // Prevent memory leak if full
    }
}

void EntityManager::update_all(float delta_time) {
    for (int i = 0; i < entity_count; i++) {
        if (entities[i] != nullptr && entities[i]->get_is_active()) {
            entities[i]->update(delta_time);
        }
    }
    remove_dead_entities();
}

void EntityManager::render_all(sf::RenderWindow& window) {
    for (int i = 0; i < entity_count; i++) {
        if (entities[i] != nullptr && entities[i]->get_is_active()) {
            entities[i]->draw(window);
        }
    }
}

void EntityManager::remove_dead_entities() {
    for (int i = 0; i < entity_count; i++) {
        if (entities[i] != nullptr && !entities[i]->get_is_active()) {
            delete entities[i];
            entities[i] = nullptr;

            // Swap with last
            if (i < entity_count - 1) {
                entities[i] = entities[entity_count - 1];
                entities[entity_count - 1] = nullptr;
            }
            entity_count--;
            i--; // recheck this index
        }
    }
}
