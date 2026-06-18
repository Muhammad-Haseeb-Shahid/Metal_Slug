#include "../../include/interactables/POWPrisoner.h"
#include "../../include/interactables/SupplyCrate.h"

POWPrisoner::POWPrisoner() : Enemy()
{
    is_rescued = false; // mark as not yet freed by player
    is_untying = false; // mark as not currently playing rescue animation

    // load idle and walk textures
    load_idle_texture("resources/animation/NPC/POW_roped_to_free.png"); // load texture for tied up state
    load_walk_texture("resources/animation/NPC/POW_walk.png"); // load texture for running away state

    // setup animations
    idle_anim = new Animation(); // allocate animation object for idle state
    idle_anim->setup_single_row(9, 0.15f, 64, 64, 0, 0); // configure 9 frame untying sequence
    idle_anim->set_looping(false); // Play once when rescued

    walk_anim = new Animation(); // allocate animation object for walking state
    walk_anim->setup_single_row(12, 0.1f, 64, 64, 0, 0); // configure 12 frame running sequence
    walk_anim->set_looping(true); // loop running animation continuously

    // start with idle (roped) and stop to hold on first frame
    current_anim = idle_anim; // set active animation to idle
    current_anim->stop(); // pause animation at start frame
    sprite.setTexture(*idle_texture_ptr); // assign idle texture to sprite

    origin_x = 32.0f; // set horizontal origin to center of sprite
    origin_y = 64.0f; // set vertical origin to bottom center for grounding
    sprite.setScale(2.0f, 2.0f); // scale up sprite for visibility
    //  yellow tint to distinguish POW from enemies
    sprite.setColor(sf::Color::Yellow); // apply yellow color overlay for identification
    hp = 1; // set health to 1 as prisoners are fragile
    is_alive = true; // mark as active entity
    velocity_y = 0.0f; // initialize vertical velocity
    gravity = 0.8f; // set gravity constant for physics
    //  initialize reward flag to false until player collects it
    reward_dropped = false; // ensure crate hasn't been spawned yet
}

POWPrisoner::~POWPrisoner() {} // default destructor handles cleanup via base class

void POWPrisoner::rescue() // triggers the rescue sequence and animation
{
    if (!is_rescued && !is_untying) // check if rescue hasn't started yet
    {
        is_untying = true; // mark as currently untying
        current_anim->play(); // start the untying animation
    }
}

void POWPrisoner::update(float delta_time) // updates state physics and animation
{
    if (!is_alive) return; // skip update if entity is dead

    if (is_untying) // check if currently playing rescue animation
    {
        if (current_anim->is_finished()) // check if animation has completed
        {
            is_untying = false; // clear untying flag
            is_rescued = true; // mark as successfully rescued

            // switch to walk animation on rescue
            current_anim = walk_anim; // change active animation to walking
            current_anim->reset(); // reset animation to first frame
            current_anim->play(); // start walking loop
            if (walk_texture_ptr != nullptr) sprite.setTexture(*walk_texture_ptr); // switch texture to walking sheet
            sprite.setScale(-2.0f, 2.0f); // flip along x-axis for walking right
        }
    }
    else if (is_rescued) // check if rescued and running away
    {
        // walk away to the right
        pos_x += 100.0f * delta_time; // move horizontally at constant speed
        // deactivate after walking offscreen
        if (pos_x > 5000.0f) is_alive = false; // remove from game when far off screen
    }

    // Apply gravity
    if (!is_on_ground) // apply downward force if airborne
    {
        velocity_y += gravity; // increase vertical speed
    }
    else
    {
        velocity_y = 0.0f; // stop vertical movement when grounded
    }
    pos_y += velocity_y; // update vertical position

    // advance the active animation frames
    update_animations(delta_time); // step through animation frames

    Character::update(delta_time); // call base update for sprite syncing
}

void POWPrisoner::take_damage(int amount, bool is_explosive) // handles damage events
{
    //  bullets and explosions trigger rescue sequence instead of killing the POW
    rescue(); // start rescue animation on any hit
}

void POWPrisoner::on_player_collision(Player& player) // handles contact with player
{
    if (is_alive && !is_rescued && !is_untying) // check if valid for rescue
    {
        rescue(); // trigger rescue sequence
    }
}

SupplyCrate* POWPrisoner::pop_reward() // generates supply crate reward after rescue
{
    if (is_rescued && !reward_dropped) // check if rescued and reward not yet given
    {
        reward_dropped = true; // mark reward as distributed
        SupplyCrate* crate = new SupplyCrate(); // create new crate object
        crate->set_position(pos_x, pos_y); // place at prisoner location
        return crate; // return pointer for game to add
    }
    return nullptr; // return null if no reward available
}