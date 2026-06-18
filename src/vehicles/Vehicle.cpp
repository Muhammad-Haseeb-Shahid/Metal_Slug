#include "../../include/vehicles/Vehicle.h"
#include "../../include/combat/projectiles/Projectile.h"
#include <iostream>

Vehicle::Vehicle() : Character() {
    is_occupied = false; // defaults to empty vehicle
    hp = 100; 
    max_hp = 100; 
    speed = 200.0f; // sets base movement velocity
    is_active = true; // flags vehicle as operational
    current_state_idx = -1; // invalidates animation state
    pending_projectile = nullptr; // clears unspawned attack reference
    
    for (int i = 0; i < VSTATE_MAX; i++) { // iterates over all possible graphic states
        states[i].tex = nullptr; // initializes state texture pointer
        states[i].anim = nullptr; // initializes state animation pointer
        states[i].is_valid = false; // flags state as unloaded
    }
}

Vehicle::~Vehicle() {
    for (int i = 0; i < VSTATE_MAX; i++) { // iterates over all possible graphic states
        if (states[i].tex) delete states[i].tex; // frees state texture memory
        if (states[i].anim) delete states[i].anim; // frees state animation memory
    }
}

void Vehicle::update(float dt) {
    if (!is_active) return; // aborts loop if vehicle is destroyed
    
    if (current_state_idx != -1 && states[current_state_idx].is_valid) { // verifies valid active state exists
        states[current_state_idx].anim->update(dt); // advances animation frame logic
        states[current_state_idx].anim->apply_to_sprite(sprite); // updates visual graphic
    }
    
    Character::update(dt); // cascades update to base physics
}

void Vehicle::draw(RenderWindow& window) {
    if (!is_active) return; // hides vehicle if destroyed
    window.draw(sprite); // renders current visual state
}

void Vehicle::add_state(int id, const char* path, int frame_width, int frame_height, float duration, bool loops) {
    if (id < 0 || id >= VSTATE_MAX) return; // guards against invalid state indices
    
    Texture* tex = new Texture(); // allocates new texture object
    if (tex->loadFromFile(path)) { // attempts disk load
        states[id].tex = tex; // stores valid texture reference
        
        int frames = (int)(tex->getSize().x / frame_width); // calculates total animation frames
        if (frames < 1) frames = 1; // ensures minimum frame count
        
        Animation* anim = new Animation(); // allocates new animation controller
        anim->setup_single_row(frames, duration, frame_width, frame_height); // configures sprite sheet slicing
        anim->set_looping(loops); // applies playback mode
        
        states[id].anim = anim; // stores configured controller reference
        states[id].is_valid = true; // flags state as ready for playback
    } else {
        delete tex; // frees failed texture memory
    }
}

void Vehicle::set_state(int id) {
    if (id < 0 || id >= VSTATE_MAX) return; // guards against invalid state indices
    if (!states[id].is_valid) return; // guards against unloaded states
    
    if (current_state_idx != (int)id) { // checks if state change is necessary
        current_state_idx = (int)id; // updates active tracker
        sprite.setTexture(*states[id].tex); // binds new visual source

        states[id].anim->reset(); // rewinds animation controller
        states[id].anim->play(); // triggers playback
    }
}

void Vehicle::repair(int amount) {
    hp += amount; // adds structural integrity
    if (hp > max_hp) hp = max_hp; // caps repairs at absolute maximum
}

void Vehicle::take_damage(int amount, bool is_explosive) {
    hp -= amount; // subtracts structural integrity
    if (hp <= 0) { // checks if vehicle sustained lethal damage
        hp = 0; // floors health value
        is_active = false; // triggers destruction logic flag
    }
}

Projectile* Vehicle::pop_new_projectile() {
    Projectile* p = pending_projectile; // reads generated attack reference
    pending_projectile = nullptr; // clears internal storage to prevent duplicate spawns
    return p; // transfers ownership to external caller
}
