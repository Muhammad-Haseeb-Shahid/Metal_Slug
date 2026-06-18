#include "../../include/systems/LevelManager.h"


LevelManager::LevelManager() : current_level(nullptr) {}

LevelManager::~LevelManager() {
    destroy_level();
}

Level* LevelManager::create_level(int level_number) {
    destroy_level();
    current_level = new Level();
    return current_level;
}

void LevelManager::destroy_level() {
    if (current_level) {
        delete current_level;
        current_level = nullptr;
    }
}


