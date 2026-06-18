#include "../../../include/enemies/infantry/ShieldedSoldier.h"
#include "../../../include/combat/projectiles/Bullet.h"
using namespace sf;

ShieldedSoldier::ShieldedSoldier() : InfantryEnemy()
{
    hp = 5; // sets initial health points for shielded soldier
    patrol_range = 100.0f; // defines maximum distance for horizontal patrolling

    const char* paths[] = { "resources/animation/enemy/shielded_soldier/idle.png", "resources/animation/enemy/shielded_soldier/run.png", "resources/animation/enemy/shielded_soldier/fire.png", "resources/animation/enemy/shielded_soldier/idle.png", "resources/animation/enemy/shielded_soldier/idle.png"   }; // array of paths to animation sprite sheets

    for (int i = 0; i < 5; i++) { // loop to allocate and load textures and animations
        textures[i] = new Texture(); // allocates new texture for current state
        animations[i] = new Animation(); // allocates new animation object for current state
        if (textures[i]->loadFromFile(paths[i])) { // loads texture data and verifies success
            int total_w = textures[i]->getSize().x; // retrieves total width of sprite sheet
            int frames = total_w / 64; // calculates number of frames based on standard width
        
            if (frames < 1) frames = 1; // ensures at least one frame exists
            
            // frame width remains 64, but shielded soldier sprite height is 39
            animations[i]->setup_single_row(frames, 0.1f, 64, 64, 0, 0); // configures animation row parameters
            animations[i]->set_looping(i < 2); // idle and run loop continuously
        }
    }
    
    // set origin and scale
    origin_x = 32.0f; // sets horizontal origin point
    origin_y = 40.0f; // sets vertical origin point
    sprite.setScale(3.0f, 3.0f); // applies scale to sprite for visibility
}

ShieldedSoldier::~ShieldedSoldier() // destructor cleans up allocated memory
{
    for (int i = 0; i < 5; i++) { // loops through all animation states
        if (textures[i]) delete textures[i]; // deletes texture if it was allocated
    }
}

void ShieldedSoldier::take_damage(int amount, bool is_explosive) // processes incoming damage with directional blocking logic
{
    if (is_explosive) // bypasses shield check for explosive damage
    {
        Enemy::take_damage(amount, is_explosive); // applies damage via base enemy logic
        hurt_timer = 0.5f; // sets brief invulnerability or stagger timer
        return; // exits early
    }

    bool player_is_to_right = (target_x > pos_x); // checks if attacker is on the right
    bool facing_right = (move_direction == 1); // checks current facing direction
    bool is_hit_from_front = (facing_right && player_is_to_right) || (!facing_right && !player_is_to_right); // determines if attack hit the front
    bool player_is_above = (target_y < pos_y - 60.0f); // checks if attacker is vertically above
    
    if (is_hit_from_front && !player_is_above) return; // blocks damage if hit from front and not above
    
    Enemy::take_damage(amount, is_explosive); // applies damage via base enemy logic
    hurt_timer = 0.5f; // sets brief invulnerability or stagger timer
}

void ShieldedSoldier::update(float delta_time) // processes per-frame logic updates
{
    int old_state = current_state; // stores previous state for transition checking
    InfantryEnemy::update(delta_time); // calls base infantry update logic
    
    if (current_state != old_state) // checks if animation state has changed
    {
        if (textures[current_state]) // verifies valid texture exists for new state
        {
            sprite.setTexture(*textures[current_state]); // applies new texture to sprite
            if (animations[current_state]) // verifies valid animation exists for new state
            {
                animations[current_state]->apply_to_sprite(sprite); // updates sprite texture rect
            }
        }
    }

    if (current_state == STATE_ATTACK) // handles attack logic when in attack state
    {
        // wait for specific animation frame to fire
        if (animations[STATE_ATTACK] && animations[STATE_ATTACK]->get_current_frame() == 6 && attack_timer <= 0.0f) // checks firing conditions
        {
            attack_timer = 2.0f; // sets cooldown after firing
            Bullet* b = new Bullet(); // allocates new bullet projectile
            b->set_position(pos_x + (move_direction * 45.0f), pos_y - 45.0f); // sets initial bullet position with offset
            b->set_velocity(move_direction * 500.0f, 0.0f); // applies horizontal velocity in facing direction
            b->set_active(true); // activates bullet projectile
            pending_projectile = b; // queues bullet for game logic to process
        }
        
        // return to idle after animation finishes
        if (animations[STATE_ATTACK] && animations[STATE_ATTACK]->is_finished()) // checks if attack animation is complete
        {
            current_state = STATE_IDLE; // transitions back to idle state
        }
    }
}

