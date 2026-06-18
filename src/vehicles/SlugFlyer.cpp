#include "../../include/vehicles/SlugFlyer.h"
#include "../../include/combat/projectiles/Projectile.h"
#include "../../include/combat/projectiles/Bullet.h"
#include "../../include/combat/projectiles/Rocket.h"
#include <SFML/Window/Keyboard.hpp>
using namespace sf;

SlugFlyer::SlugFlyer() : Vehicle() {
    hp = 1000;
    max_hp = 1000; 
    speed = 350.0f; // sets multi directional flight speed
    missile_cooldown = 0.0f; // resets heavy weapon timer
    gun_cooldown = 0.0f; // resets light weapon timer
    tilt = 0.0f; // initializes rotation angle
    
    add_state(VSTATE_IDLE, "resources/vehicles/slugflyer/idle-driving.png", 79, 52, 0.1f); // loads neutral flight animation
    add_state(VSTATE_ENTER, "resources/vehicles/slugflyer/enter-takeoff.png", 79, 64, 0.1f, false); // loads vertical takeoff sequence
    add_state(VSTATE_EXIT, "resources/vehicles/slugflyer/land-exit.png", 79, 64, 0.1f, false); // loads vertical landing sequence
    
    set_state(VSTATE_IDLE); // applies default flight state
}

void SlugFlyer::update(float dt) {
    if (!is_active) return; // skips logic if aircraft is destroyed
    
    if (missile_cooldown > 0) missile_cooldown -= dt; // decrements heavy weapon timer
    if (gun_cooldown > 0) gun_cooldown -= dt; // decrements light weapon timer
    
    if (is_occupied) { // checks if player is piloting
        handle_input(dt); // delegates logic to flight controls
    }
    
    Vehicle::update(dt); // cascades update to base vehicle
}

void SlugFlyer::handle_input(float dt) {
    bool moving = false; // tracks if any translation occurs
    float target_tilt = 0.0f; // initializes base rotation angle
    
    float scale_x = sprite.getScale().x; // gets current horizontal scale
    if (scale_x < 0) scale_x = -scale_x; // normalizes horizontal scale to positive absolute value
    float scale_y = sprite.getScale().y; // gets current vertical scale

    if (Keyboard::isKeyPressed(Keyboard::Left)) { // checks left directional input
        pos_x -= speed * dt; // applies leftward velocity
        sprite.setScale(-scale_x, scale_y); // flips sprite to face left
        moving = true; // flags movement state
    } else if (Keyboard::isKeyPressed(Keyboard::Right)) { // checks right directional input
        pos_x += speed * dt; // applies rightward velocity
        sprite.setScale(scale_x, scale_y); // resets sprite to face right
        moving = true; // flags movement state
    }
    
    if (Keyboard::isKeyPressed(Keyboard::Up)) { // checks upward directional input
        pos_y -= speed * dt; // applies upward velocity
        target_tilt = -15.0f; // pitches nose upward
        moving = true; // flags movement state
    } else if (Keyboard::isKeyPressed(Keyboard::Down)) { // checks downward directional input
        pos_y += speed * dt; // applies downward velocity
        target_tilt = 15.0f; // pitches nose downward
        moving = true; // flags movement state
    }
    
    tilt += (target_tilt - tilt) * 10.0f * dt; // smoothly interpolates actual rotation towards target pitch
    sprite.setRotation((sprite.getScale().x > 0) ? tilt : -tilt); // applies rotation accounting for horizontal flip
    
    if (Keyboard::isKeyPressed(Keyboard::Z) && missile_cooldown <= 0) { // checks heavy weapon input
        fire_missile(); // triggers homing or dumbfire missile
    }
    
    if (Keyboard::isKeyPressed(Keyboard::C) && gun_cooldown <= 0) { // checks light weapon input
        fire_gun(); // triggers vulcan cannon spread
    }
    
    set_state(VSTATE_IDLE); // locks visual state to default flight animation
}


void SlugFlyer::fire_missile() {
    if (missile_ammo <= 0) return; // prevents firing if magazine is empty
    missile_cooldown = 0.5f; // resets delay timer for next shot
    missile_ammo--; // decrements limited payload
    
    Rocket* r = new Rocket(); // allocates new explosive projectile
    float dir_x = (sprite.getScale().x > 0) ? 1.0f : -1.0f; // determines horizontal direction based on facing
    
    r->set_position(pos_x + (dir_x * 200.0f), pos_y + 80.0f); // places missile at scaled wing pylon offset
    r->set_sprite_scale(3.0f, 3.0f); // enlarges missile projectile graphic
    r->set_active(true); // enables collision logic
    
    pending_projectile = r; // passes ownership to external spawner
}

void SlugFlyer::fire_gun() {
    gun_cooldown = 0.08f; // resets delay timer for high rapid fire
    
    Bullet* b = new Bullet(); // allocates new ballistic projectile
    float dir_x = (sprite.getScale().x > 0) ? 1.0f : -1.0f; // determines horizontal direction based on facing
    
    bool up = Keyboard::isKeyPressed(Keyboard::Up); // determines if pitching up
    bool down = Keyboard::isKeyPressed(Keyboard::Down); // determines if pitching down
    float dir_y = up ? -1.0f : (down ? 1.0f : 0.0f); // calculates vertical trajectory component

    b->set_position(pos_x + (dir_x * 200.0f), pos_y + (dir_y * 60.0f) + 80.0f); // places bullet at scaled nose turret offset
    b->set_velocity(dir_x * 800.0f, dir_y * 800.0f); // applies rapid multi directional propulsion
    b->set_damage(3); // sets light aircraft damage value
    b->set_sprite_scale(2.0f, 2.0f); // scales bullet graphic
    b->set_active(true); // enables collision logic
    
    pending_projectile = b; // passes ownership to external spawner
}
