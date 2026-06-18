#include "../../include/core/GameStateManager.h"

GameStateManager::GameStateManager() : current_state(nullptr) {}

GameStateManager::~GameStateManager() {
    if (current_state) {
        delete current_state;
    }
}

void GameStateManager::change_state(GameState* new_state) {
    if (current_state) {
        delete current_state;
    }
    current_state = new_state;
}

void GameStateManager::update(float dt) {
    if (current_state) {
        current_state->update(dt);
    }
}

void GameStateManager::render(sf::RenderWindow& window) {
    if (current_state) {
        current_state->render(window);
    }
}
