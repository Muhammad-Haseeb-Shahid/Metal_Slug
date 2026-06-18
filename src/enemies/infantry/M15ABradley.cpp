#include "../../../include/enemies/infantry/M15ABradley.h"
#include "../../../include/combat/projectiles/Bullet.h"
#include "../../../include/combat/projectiles/Rocket.h"

const float M15ABradley::SHOOT_COOLDOWN = 2.0f;

M15ABradley::M15ABradley() : Enemy()
{
    hp = 7;
    shoot_timer = 0.0f; // resets cooldown timer for main cannon
    move_direction = -1; // defaults initial movement direction to left
    current_anim_idx = -1; // initializes animation index to invalid state
    target_x = 0; // will be set on first update or by spawn

    for (int i = 0; i < 5; i++) { // loop to allocate textures and animations
        textures[i] = new sf::Texture(); // allocates new texture for current state
        animations[i] = new Animation(); // allocates new animation object for current state
    }

    const char* paths[] = { "resources/animation/enemy/Bradley/down_bradley_walk.png", "resources/animation/enemy/Bradley/shooting.png",  "resources/animation/enemy/Bradley/left-right_turn.png", "resources/animation/enemy/Bradley/jump_takeoff_flame_500x500.png", "resources/animation/enemy/Bradley/wrecked_500x500.png" }; // array of paths to tank sprite sheets

    for (int i = 0; i < 5; i++) { // loop to load textures and configure animations
        if (textures[i]->loadFromFile(paths[i])) { // loads texture data and verifies success
            int frame_size = (i >= 3) ? 500 : textures[i]->getSize().y; // determines frame dimension based on specific sprite sheets
            int frames = textures[i]->getSize().x / frame_size; // calculates number of frames
            if (frames < 1) frames = 1; // ensures at least one frame exists
            animations[i]->setup_single_row(frames, 0.15f, frame_size, frame_size, 0, 0); // configures animation row parameters
            animations[i]->set_looping(i != 4); // sets all animations to loop continuously except death
        }
    }

    origin_x = 250.0f; // centers horizontal origin point for 500px frames
    origin_y = 480.0f; // foot position in the 500x500 frame
    sprite.setScale(-1.2f, 1.2f); // applies global scale to match desired tank size
    
    burst_count = 0; // initializes burst shot counter
    burst_timer = 0.0f; // resets timer between individual burst shots
    rocket_pending = false; // initializes flag for queued rocket attack

    set_bradley_animation(0); // applies idle/walk animation on initialization
    is_alive = true; // marks tank entity as active in the world
}

M15ABradley::~M15ABradley() // destructor cleans up allocated memory
{
    for (int i = 0; i < 5; i++) { // loops through all animation states
        if (textures[i]) delete textures[i]; // deletes texture if it was allocated
        if (animations[i]) delete animations[i]; // deletes animation object if it was allocated
    }
}

void M15ABradley::set_bradley_animation(int idx) { // switches active animation by index
    if (idx < 0 || idx >= 5) return; // validates index exists
    if (current_anim_idx == idx) return; // skips if requested animation is already active
    
    current_anim_idx = idx; // updates current animation index
    sprite.setTexture(*textures[idx]); // applies correct texture for new state
    animations[idx]->reset(); // resets animation to first frame
    animations[idx]->play(); // starts playing the selected animation
}

void M15ABradley::update(float delta_time) // processes per-frame logic updates
{
    if (!is_alive) return; // skips update if tank is destroyed
    
    if (target_x == 0) target_x = pos_x; // anchors initial patrol point to current location

    if (current_anim_idx == 4) { // executes logic for wrecked state
        animations[4]->update(delta_time); // progresses wreck animation
        animations[4]->apply_to_sprite(sprite); // updates sprite texture rect
        // wrecked tank stays on ground or eventually disappears
        Character::update(delta_time); // calls base character logic for physical interaction
        return; // exits early during wreck state
    }

    // slow ground patrol
    pos_x += move_direction * 60.0f * delta_time; // applies continuous horizontal patrol movement
    if (pos_x > target_x + 300.0f || pos_x < target_x - 300.0f) // checks if patrol bounds exceeded
    {
        move_direction *= -1; // reverses patrol direction
        sprite.setScale((float)move_direction * 1.2f, 1.2f); // flips sprite horizontally to face new direction
    }

    // gravity / grounding
    if (!get_is_on_ground()) // checks if tank is airborne
    {
        velocity_y += 0.8f; // applies constant gravity force
        pos_y += velocity_y; // applies vertical velocity to position
    }
    else // logic when tank is grounded
    {
        velocity_y = 0.0f; // zeroes out vertical velocity upon landing
    }

    // shooting burst logic
    shoot_timer += delta_time; // increments cooldown timer for main cannon
    if (shoot_timer >= SHOOT_COOLDOWN && burst_count == 0) // checks if ready to start a new burst
    {
        burst_count = 3; // sets number of bullets in a burst sequence
        burst_timer = 0.0f; // resets inter-shot timer
        shoot_timer = 0.0f; // resets main cooldown timer
        
        set_bradley_animation(1); // transitions to shooting animation
    }

    if (burst_count > 0) // processes ongoing burst attack
    {
        burst_timer += delta_time; // increments timer between burst shots
        if (burst_timer >= 0.2f) // 0.2s between shots in burst
        {
            burst_timer = 0.0f; // resets inter-shot timer
            burst_count--; // decrements remaining bullets in current burst

            Bullet* b = new Bullet(); // allocates new bullet projectile
            // offset bullet from tank turret
            float gun_x = pos_x + (move_direction * 100.0f); // calculates horizontal spawn offset for main gun
            float gun_y = pos_y - 120.0f; // calculates vertical spawn offset for main gun
            b->set_position(gun_x, gun_y); // applies calculated offset position to bullet
            b->set_velocity(move_direction * 550.0f, 0.0f); // applies high horizontal velocity towards target direction
            b->set_active(true); // activates bullet projectile
            pending_projectile = b; // queues bullet for game logic to process
            
            if (burst_count == 0) rocket_pending = true; // flags secondary rocket launch after primary burst completes
        }
    }
    else if (rocket_pending) // processes pending secondary attack
    {
        // fire a rocket after the burst finishes
        rocket_pending = false; // clears pending rocket flag
        Rocket* r = new Rocket(); // allocates new rocket projectile
        float rx = pos_x + (move_direction * -40.0f); // fire from back rocket launcher
        float ry = pos_y - 150.0f; // sets vertical spawn offset for rocket launcher
        r->set_position(rx, ry); // applies calculated offset position to rocket
        r->set_velocity(move_direction * 400.0f, -350.0f); // arc up with backward/forward horizontal momentum
        r->set_active(true); // activates rocket projectile
        pending_projectile = r; // queues rocket for game logic to process
    }

    // use shooting anim if playing, otherwise walk
    int next_idx = (animations[1]->get_is_playing() && !animations[1]->is_finished()) ? 1 : 0; // determines next state based on burst completion
    if (current_anim_idx != next_idx && burst_count == 0) { // transitions back to patrol walk if done attacking
        set_bradley_animation(next_idx); // applies calculated next animation state
    }

    if (animations[current_anim_idx]) { // verifies active animation exists
        animations[current_anim_idx]->update(delta_time); // updates current animation progress
        animations[current_anim_idx]->apply_to_sprite(sprite); // updates sprite texture rect based on frame
    }

    Character::update(delta_time); // calls base character update logic for basic movement
}

MyRect M15ABradley::get_bounds() const // calculates collision bounding box
{
    // bradley tank is approx 200x120 at 1.2 scale
    float w = 240.0f; // defines constant bounding box width
    float h = 144.0f; // defines constant bounding box height
    return MyRect(pos_x - (w / 2.0f), pos_y - h, w, h); // returns calculated bounding box rectangle
}

void M15ABradley::take_damage(int amount, bool is_explosive) { // processes incoming damage
    if (!is_alive || current_anim_idx == 4) return; // ignores damage if already dead or wrecked
    hp -= amount; // subtracts damage amount from health
    if (hp <= 0) { // checks if health has depleted
        current_anim_idx = 4; // forcefully sets internal state to wrecked
        sprite.setTexture(*textures[4]); // applies wrecked texture
        animations[4]->reset(); // resets wreck animation to first frame
        animations[4]->play(); // starts playing wreck animation
    }
}
