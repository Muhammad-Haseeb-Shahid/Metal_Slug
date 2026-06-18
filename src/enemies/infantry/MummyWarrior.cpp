#include "../../include/enemies/infantry/MummyWarrior.h"
#include "../../include/render/Animation.h"

MummyWarrior::MummyWarrior() : UndeadEnemy()
{
    // set base stats for mummy warrior according to game design specs
    hp = 5;
    walk_speed = 0.5f; // sets movement speed for slow shambling walk
    resurrection_timer = 0.0f; // resets timer for crumbling recovery
    is_crumbled = false; // initializes crumbled state flag
    killed_permanently = false; // initializes permanent death state flag

    // load idle animation texture and setup frame sequence
    idle_texture = new sf::Texture(); // allocates texture for idle state
    if (idle_texture->loadFromFile("resources/enemy/mummy/idle.png")) // loads texture data from disk
    {
        animations[STATE_IDLE] = new Animation(); // allocates animation object for idle state
        animations[STATE_IDLE]->setup_single_row(4, 0.15f, 30, 45, 0, 0); // configures animation row parameters
        animations[STATE_IDLE]->set_looping(true); // sets idle animation to loop continuously
        animations[STATE_IDLE]->play(); // starts playing idle animation
    }

    // load walking animation texture with more frames for smooth movement
    walk_texture = new sf::Texture(); // allocates texture for walking state
    if (walk_texture->loadFromFile("resources/enemy/mummy/mummy_walk.png")) // loads texture data from disk
    {
        animations[STATE_WALK] = new Animation(); // allocates animation object for walking state
        animations[STATE_WALK]->setup_single_row(18, 0.1f, 64, 64, 0, 0); // configures animation row parameters
        animations[STATE_WALK]->set_looping(true); // sets walk animation to loop continuously
        animations[STATE_WALK]->play(); // starts playing walk animation
    }

    // default to idle texture if available otherwise fall back to walk texture
    if (idle_texture != nullptr && idle_texture->getSize().x > 0) // verifies idle texture loaded correctly
    {
        sprite.setTexture(*idle_texture); // applies idle texture as default
    }
    else if (walk_texture != nullptr && walk_texture->getSize().x > 0) // fallback to walk texture if idle failed
    {
        sprite.setTexture(*walk_texture); // applies walk texture as default
    }
    else // final fallback if all animations fail
    {
        // fallback to static sprite if no animation sheets loaded properly
        load_texture("resources/static_sprites/mummy.png"); // loads static texture to prevent invisible entities
    }

    // set origin point for rotation and scaling centered on sprite body
    origin_x = 32.0f; // sets horizontal origin point
    origin_y = 64.0f; // sets vertical origin point
    sprite.setScale(3.0f, 3.0f); // applies scale to sprite for visibility
}

MummyWarrior::~MummyWarrior() // destructor cleans up allocated memory
{
    // clean up dynamically allocated textures to prevent memory leaks
    if (walk_texture != nullptr) { delete walk_texture; } // safely deletes walk texture
    if (idle_texture != nullptr) { delete idle_texture; } // safely deletes idle texture
}

void MummyWarrior::take_damage(int amount, bool is_explosive) // processes incoming damage with conditional resurrection logic
{
    // skip damage logic if already dead or in crumbled state waiting to respawn
    if (killed_permanently || is_crumbled) return; // exits early if damage should be ignored

    hp -= amount; // subtracts damage amount from health

    if (hp <= 0) // checks if health has depleted
    {
        if (is_explosive) // determines if damage type prevents resurrection
        {
            // explosive damage kills mummy permanently no resurrection allowed
            killed_permanently = true; // flags entity as unrecoverable
            is_alive = false; // marks entity as completely destroyed
            current_state = STATE_DEATH; // transitions to final death state
        }
        else // standard damage causes crumbling
        {
            // non explosive damage causes crumbling and starts resurrection timer
            is_crumbled = true; // triggers temporary crumbled state
            hp = 0; // clamps health to zero
            resurrection_timer = 3.0f; // sets time until mummy reforms
            current_state = STATE_DEATH; // transitions to death animation (crumbling)
        }
    }
}

void MummyWarrior::update(float delta_time) // processes per-frame logic updates
{
    int old_state = current_state; // stores previous state for transition checking
    if (is_crumbled && !killed_permanently) // executes logic during resurrection waiting period
    {
        // count down resurrection timer while mummy is in crumbled state
        resurrection_timer -= delta_time; // decrements timer
        if (resurrection_timer <= 0.0f) // checks if ready to reform
        {
            // timer expired so restore mummy to full health and walking state
            is_crumbled = false; // clears crumbled flag
            hp = 5; // restores maximum health points
            current_state = STATE_WALK; // transitions back to active walk state
            set_alive(true); // ensures entity is fully active
        }

        // update death animation frames during crumbled phase for visual feedback
        if (animations[STATE_DEATH]) // verifies death animation exists
        {
            animations[STATE_DEATH]->update(delta_time); // progresses crumbling animation
            animations[STATE_DEATH]->apply_to_sprite(sprite); // updates sprite texture rect
        }
        Character::update(delta_time); // calls base character logic for physical interaction
    }
    else if (killed_permanently) // executes logic for fully destroyed mummy
    {
        // permanently dead mummies just run base undead update logic
        UndeadEnemy::update(delta_time); // processes final base behavior
    }
    else // executes standard active logic
    {
        // alive and not crumbled mummies always stay in walking state chasing player
        if (!is_crumbled) current_state = STATE_WALK; // forces walk state continuously
        UndeadEnemy::update(delta_time); // calls base undead enemy update logic
    }

    // if the state changed ensure the sprite uses the correct texture sheet
    if (current_state != old_state) // checks for state transition
    {
        if (current_state == STATE_WALK && walk_texture != nullptr) // handles transition to walk
        {
            sprite.setTexture(*walk_texture); // applies walk texture
            if (animations[STATE_WALK]) animations[STATE_WALK]->apply_to_sprite(sprite); // resets frame rect for walk
        }
        else if (current_state == STATE_IDLE && idle_texture != nullptr) // handles transition to idle
        {
            sprite.setTexture(*idle_texture); // applies idle texture
            if (animations[STATE_IDLE]) animations[STATE_IDLE]->apply_to_sprite(sprite); // resets frame rect for idle
        }
        else // handles transitions to other states
        {
            // for other states prefer any assigned animation like death or attack
            if (animations[current_state]) animations[current_state]->apply_to_sprite(sprite); // attempts to apply current state animation
        }
    }

    // the mummy art faces left natively so we flip the final scale for right facing
    set_scale(-sprite.getScale().x, sprite.getScale().y); // applies constant scale flip
}

#include "../../include/characters/player/Player.h" // includes player class for collision interactions

void MummyWarrior::on_player_collision(Player& player) // handles physical intersection with player entity
{
    // only apply curse effect if mummy is alive and not currently crumbled on ground
    if (is_alive && !is_crumbled) // verifies mummy is actively dangerous
    {
        // transform player into mummy state and deal small contact damage
        player.set_state(2); // state_mummy triggers mummification curse on player
        player.take_damage(1); // inflicts direct damage to player health
    }
}