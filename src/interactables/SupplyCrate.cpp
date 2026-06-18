#include <cmath>
#include "../../include/interactables/SupplyCrate.h"
#include "../../include/characters/player/Player.h"
#include <cstdlib>

SupplyCrate::SupplyCrate()
{
    pos_x = 0.0f;
    pos_y = 0.0f;
    is_collected = false;
    is_opening = false;
    velocity_y = 0.0f;
    is_on_ground = false;
    
    //  initialize textures for different crate states
    idle_texture = new sf::Texture(); // allocate idle texture object
    open_texture = new sf::Texture(); // allocate open texture object

    //  load textures from asset directory
    idle_texture->loadFromFile("resources/animation/NPC/pow_crate.png"); // load closed crate image
    open_texture->loadFromFile("resources/animation/NPC/pow_crate.png"); // load opening sequence image

    //  setup animation for idle state (first frame only)
    idle_anim = new Animation(); // allocate idle animation object
    idle_anim->setup_single_row(1, 0.1f, 64, 64, 0, 0); // configure single frame static state
    idle_anim->set_looping(true); // loop idle state indefinitely

    //  setup animation for opening sequence
    open_anim = new Animation(); // allocate open animation object
    open_anim->setup_single_row(6, 0.1f, 64, 64, 0, 0); // configure 6 frame opening sequence
    open_anim->set_looping(false); // play opening sequence once

    //  start with idle animation
    current_anim = idle_anim; // set active animation to idle
    current_anim->play(); // start idle loop
    sprite.setTexture(*idle_texture); // assign idle texture to sprite

    //  set visual properties for the crate
    origin_x = 32.0f; // set horizontal origin to center
    origin_y = 64.0f; // set vertical origin to bottom
    sprite.setScale(2.0f, 2.0f); // scale up for visibility

    //  set 1 second delay before player can collect the crate
    collection_delay_timer = 1.0f; // prevent immediate pickup on spawn
}

SupplyCrate::~SupplyCrate() // destructor cleans up dynamic resources
{
    if (idle_texture) delete idle_texture; // free idle texture memory
    if (open_texture) delete open_texture; // free open texture memory
    if (idle_anim) delete idle_anim; // free idle animation memory
    if (open_anim) delete open_anim; // free open animation memory
}

void SupplyCrate::set_position(float x, float y) // updates position and syncs sprite
{
    pos_x = x; // store new horizontal coordinate
    pos_y = y; // store new vertical coordinate
    float __sx = sprite.getScale().x; // cache horizontal scale
    float __sy = sprite.getScale().y; // cache vertical scale
    float __angle = sprite.getRotation() * 3.14159265f / 180.0f; // convert rotation to radians
    float __cos_a = cos(__angle); // calculate cosine
    float __sin_a = sin(__angle); // calculate sine
    float __dx = origin_x * __sx * __cos_a - origin_y * __sy * __sin_a; // compute offset x
    float __dy = origin_x * __sx * __sin_a + origin_y * __sy * __cos_a; // compute offset y
    sprite.setPosition(pos_x - __dx, pos_y - __dy); // apply position with offset
}

void SupplyCrate::update(float delta_time) // updates physics and animation state
{
    //  decrement collection delay timer
    if (collection_delay_timer > 0.0f) // check if delay is still active
    {
        collection_delay_timer -= delta_time; // reduce time remaining
    }

    if (is_collected) return; // skip logic if already opened

    if (is_opening) // check if currently playing open animation
    {
        current_anim->update(delta_time); // step through open frames
        current_anim->apply_to_sprite(sprite); // update sprite texture rect
        if (current_anim->is_finished()) // check if animation complete
        {
            is_collected = true; // Delete or hide crate
        }
    }
    else
    {
        // Gravity
        if (!is_on_ground) // apply force if airborne
        {
            velocity_y += 0.8f; // increase downward speed
        }
        else
        {
            velocity_y = 0.0f; // stop vertical movement
        }
        pos_y += velocity_y; // update vertical position

        current_anim->update(delta_time); // step through idle frames
        current_anim->apply_to_sprite(sprite); // update sprite texture rect
    }

    float __sx = sprite.getScale().x; // cache horizontal scale
    float __sy = sprite.getScale().y; // cache vertical scale
    float __angle = sprite.getRotation() * 3.14159265f / 180.0f; // convert rotation to radians
    float __cos_a = cos(__angle); // calculate cosine
    float __sin_a = sin(__angle); // calculate sine
    float __dx = origin_x * __sx * __cos_a - origin_y * __sy * __sin_a; // compute offset x
    float __dy = origin_x * __sx * __sin_a + origin_y * __sy * __cos_a; // compute offset y
    sprite.setPosition(pos_x - __dx, pos_y - __dy); // apply position with offset
}

void SupplyCrate::draw(sf::RenderWindow& window) // renders crate to window
{
    if (!is_collected) window.draw(sprite); // only draw if not yet opened
}

void SupplyCrate::on_collect(Player* p) // distributes loot when player interacts
{
    //  prevent collection during opening animation or if delay timer is still active
    if (!p || is_collected || is_opening || collection_delay_timer > 0.0f) // check validity
    {
        return; // abort if conditions not met
    }

    is_opening = true; // start opening sequence
    current_anim = open_anim; // switch to open animation
    current_anim->reset(); // reset to first frame
    current_anim->play(); // start animation
    sprite.setTexture(*open_texture, true); // switch to opening texture sheet

    // add grenades
    int g_add = 3 + (rand() % 3); // 3 to 5
    p->set_grenade_count(p->get_grenade_count() + g_add); // increase player grenade count

    // weapon loot table:
    // 90%: HMG / Flame / Rocket (equal)
    // 10%: Laser
    int roll = rand() % 100; // generate random number for loot chance
    if (roll < 10) // 10 percent chance for laser
    {
        int ammo = 5 + (rand() % 6); // 5 to 10
        p->add_laser_ammo(ammo); // give laser ammo
        p->set_current_weapon(4); // equip laser gun
    }
    else
    {
        int w = rand() % 3; // 0,1,2
        if (w == 0) // hmg case
        {
            int ammo = 120 + (rand() % 81); // 120 to 200
            p->add_hmg_ammo(ammo); // give hmg ammo
            p->set_current_weapon(1); // equip hmg
        }
        else if (w == 1) // flame case
        {
            int ammo = 80 + (rand() % 71); // 80 to 150
            p->add_flame_ammo(ammo); // give flame ammo
            p->set_current_weapon(3); // equip flame shot
        }
        else // rocket case
        {
            int ammo = 6 + (rand() % 7); // 6 to 12
            p->add_rocket_ammo(ammo); // give rocket ammo
            p->set_current_weapon(2); // equip rocket launcher
        }
    }

    // wait for animation to finish before destroying
    // is_collected = true; is handled in update() now
}

MyRect SupplyCrate::get_bounds() const // returns bounding box for collision
{
    return MyRect(sprite.getGlobalBounds().left, sprite.getGlobalBounds().top, sprite.getGlobalBounds().width, sprite.getGlobalBounds().height); // construct rect from sfml bounds
}