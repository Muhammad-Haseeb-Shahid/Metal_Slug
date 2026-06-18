#include "../../include/core/PlayState.h"
#include "../../include/app/Game.h"

PlayState::PlayState(Game* game) : game_context(game) {
    entity_manager = new EntityManager();
    level_manager = new LevelManager();
}

PlayState::~PlayState() {
    delete entity_manager;
    delete level_manager;
}

void PlayState::update(float dt) {
    // Logic will be moved from Game here baad main karoon ga
}

void PlayState::render(sf::RenderWindow& window) {
    // Rendering logic will be moved from Game  baad main karoon ga
}
