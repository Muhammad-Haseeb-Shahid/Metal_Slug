#include "../../include/app/PlayState.h"
#include "../../include/app/Game.h"


PlayState::PlayState(Game* game) : game_context(game), entity_manager(nullptr), level_manager(nullptr) {
    // constructor
}

PlayState::~PlayState() {
    // destructor
}

// definitions for the virtual methods 
void PlayState::update(float dt) {
}

void PlayState::render(sf::RenderWindow& window) {
}
