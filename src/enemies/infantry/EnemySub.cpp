#include "../../../include/enemies/infantry/EnemySub.h"
#include "../../../include/combat/projectiles/SubmarineRocket.h"
#include <cmath>

EnemySub::EnemySub() : Enemy()
{
    hp = 7;
    current_anim_idx = -1; // initializes animation index to invalid state
    attack_timer = 0.0f; // resets attack cooldown timer
    is_dying = false; // initializes dying state flag
    death_timer = 0.0f; // resets timer for death animation duration
    patrol_timer = 3.0f; // turn every 3 seconds

    const char* paths[] = {  "resources/animation/enemy/submarine/drive.png","resources/animation/enemy/submarine/left_right_turn.png", "resources/animation/enemy/submarine/die.png"}; // array of paths to animation sprite sheets

    const int frame_counts[] = { 6, 10, 6 }; // array of frame counts corresponding to each animation

    for (int i = 0; i < 3; i++) // loop to allocate and load textures and animations
    {
        textures[i] = new sf::Texture(); // allocates new texture for current animation state
        textures[i]->loadFromFile(paths[i]); // loads texture data from specified path
        animations[i] = new Animation(); // allocates new animation object for current state
    }

    // drive - restored working precise analysis
    animations[0]->setup_frames(6, 0.12f, 104, 57); // sets up frames for drive animation
    animations[0]->set_frame_position(0, 35, 5); // configures specific coordinates for frame 0
    animations[0]->set_frame_position(1, 138, 5); // configures specific coordinates for frame 1
    animations[0]->set_frame_position(2, 240, 2); // configures specific coordinates for frame 2
    animations[0]->set_frame_position(3, 336, 4); // configures specific coordinates for frame 3
    animations[0]->set_frame_position(4, 436, 4); // configures specific coordinates for frame 4
    animations[0]->set_frame_position(5, 537, 2); // configures specific coordinates for frame 5
    animations[0]->set_looping(true); // sets drive animation to loop continuously

    // turn - 10 frames of 128x128
    animations[1]->setup_single_row(10, 0.12f, 128, 128, 0, 0); // sets up single row animation for turning
    animations[1]->set_looping(false); // sets turn animation to play exactly once

    // die - restored working precise analysis
    animations[2]->setup_frames(6, 0.12f, 112, 65); // sets up frames for death animation
    animations[2]->set_frame_position(0, -13, 13); // configures specific coordinates for death frame 0
    animations[2]->set_frame_position(1, 90, 10); // configures specific coordinates for death frame 1
    animations[2]->set_frame_position(2, 194, 8); // configures specific coordinates for death frame 2
    animations[2]->set_frame_position(3, 298, 6); // configures specific coordinates for death frame 3
    animations[2]->set_frame_position(4, 406, 5); // configures specific coordinates for death frame 4
    animations[2]->set_frame_position(5, 514, 3); // configures specific coordinates for death frame 5
    animations[2]->set_looping(false); // sets death animation to play exactly once

    // default to drive animation
    set_sub_animation(0); // applies drive animation on initialization
    origin_x = 52.0f; // sets horizontal origin point
    origin_y = 28.0f; // half of 104x57
    
    // initial scale: faces left in sheet, -2.5f faces right
    sprite.setScale(-2.5f, 2.5f); // applies scale to sprite for correct orientation and size
    is_alive = true; // marks submarine as active in the world
}

EnemySub::~EnemySub() // destructor cleans up allocated memory
{
    for (int i = 0; i < 3; i++) // loops through all animation states
    {
        if (textures[i]) delete textures[i]; // deletes texture if it was allocated
        if (animations[i]) delete animations[i]; // deletes animation object if it was allocated
    }
}

void EnemySub::set_sub_animation(int idx) // switches active animation by index
{
    if (idx < 0 || idx >= 3 || !animations[idx]) return; // validates index and ensures animation exists
    current_anim_idx = idx; // updates current animation index
    current_anim = animations[idx]; // sets active animation pointer
    current_anim->reset(); // resets animation to first frame
    current_anim->play(); // starts playing the selected animation
    sprite.setTexture(*textures[idx]); // applies correct texture for the animation state
    
    // dynamically adjust origin to current frame size
    origin_x = current_anim->get_frame_width() / 2.0f; // updates horizontal origin based on current frame
    origin_y = current_anim->get_frame_height() / 2.0f; // updates vertical origin based on current frame
}

void EnemySub::take_damage(int amount, bool is_explosive) // processes incoming damage
{
    if (is_dying) return; // ignores damage if already dying
    hp -= amount; // subtracts damage amount from health
    if (hp <= 0) // checks if health has depleted
    {
        hp = 0; // clamps health to zero
        is_dying = true; // triggers dying state
        set_sub_animation(2); // switches to death animation
    }
}

void EnemySub::update(float delta_time) // processes per-frame logic updates
{
    if (!is_alive) return; // skips update if entity is dead

    if (is_dying) // handles death sequence logic
    {
        update_animations(delta_time); // progresses death animation
        if (animations[2]->is_finished()) // checks if death animation has completed
        {
            is_alive = false; // marks entity for removal
        }
        return; // exits early during death sequence
    }

    // horizontal patrol logic
    float speed = 80.0f; // sets base movement speed
    
    patrol_timer -= delta_time; // decrements patrol timer by elapsed time
    if (patrol_timer <= 0.0f) // checks if time to turn has been reached
    {
        // start turning
        set_sub_animation(1); // switches to turn animation
        patrol_timer = 5.0f; // resets timer for next turn
    }

    // if turning, check if finished
    if (current_anim_idx == 1) // executes logic specific to turning state
    {
        if (animations[1]->is_finished()) // checks if turn animation is complete
        {
            // flip scale and return to drive
            sprite.setScale(-sprite.getScale().x, sprite.getScale().y); // reverses horizontal scale to flip facing
            set_sub_animation(0); // switches back to drive animation
        }
        // don't move while turning
    }
    else // executes standard movement logic
    {
        // now moving: sprite scale < 0 means facing right, scale > 0 means facing left
        pos_x += (sprite.getScale().x < 0 ? 1.0f : -1.0f) * speed * delta_time; // applies movement based on current facing direction
    }

    // rocket firing logic
    attack_timer += delta_time; // increments attack cooldown timer
    if (attack_timer > 4.0f) // checks if ready to fire
    {
        attack_timer = 0.0f; // resets attack timer
        
        // spawn a rocket
        SubmarineRocket* r = new SubmarineRocket(); // allocates new rocket projectile
        r->set_position(pos_x, pos_y); // sets initial rocket position to submarine location
        
        // fire towards player (target_x, target_y are from enemy base)
        float dx = target_x - pos_x; // calculates horizontal distance to target
        float dy = target_y - pos_y; // calculates vertical distance to target
        float dist = std::sqrt(dx*dx + dy*dy); // calculates direct line distance to target
        if (dist > 0) // verifies target is not at exact same position
        {
            float r_speed = 300.0f; // sets rocket travel speed
            r->set_velocity((dx / dist) * r_speed, (dy / dist) * r_speed); // applies normalized velocity  towards target
            pending_projectile = r; // queues rocket for game logic to process
        }
        else // fallback if distance is zero
        {
            delete r; // safely deletes unused rocket
        }
    }
    
    // vertical bobbing effect
    static float bob_timer = 0.0f; // static timer for continuous sine wave evaluation
    bob_timer += delta_time; // increments bob timer
    pos_y += std::sin(bob_timer * 2.0f) * 0.5f; // applies sinusoidal offset to vertical position

    update_animations(delta_time); // updates current animation frame
    Character::update(delta_time); // calls base character update logic
}

