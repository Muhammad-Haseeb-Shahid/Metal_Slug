#include "../../../include/combat/projectiles/TaraBomb.h"

#include "../../../include/render/Animation.h"

TaraBomb::TaraBomb() : Projectile()
{
    damage = 5;
    gravity = 600.0f;
    exploded = false;

    load_texture("resources/animation/enemy/flying_tara/bomb.png"); // load bomb sprite texture
    sprite.setScale(0.5f, 0.5f); // scale down bomb for appropriate size

    explosion_texture = new sf::Texture(); // allocate explosion texture object
    if (explosion_texture->loadFromFile("resources/animation/explosion.png")) // load explosion sheet
    {
        // success
    }

    explosion_anim = new Animation(); // allocate explosion animation object
    explosion_anim->setup_single_row(20, 0.05f, 128, 128, 0, 0); // configure 20 frame explosion sequence
    explosion_anim->set_looping(false); // play explosion once then stop
}

TaraBomb::~TaraBomb() // destructor cleans up dynamic resources
{
    if (explosion_anim != nullptr) delete explosion_anim; // free explosion animation memory
    if (explosion_texture != nullptr) delete explosion_texture; // free explosion texture memory
}

void TaraBomb::update(float delta_time) // updates bomb physics and explosion state
{
    if (!is_active) return; // skip if inactive

    if (exploded) // check if already detonated
    {
        explosion_anim->update(delta_time); // step through explosion frames
        explosion_anim->apply_to_sprite(sprite); // update sprite texture rect

        if (explosion_anim->is_finished()) // check if animation complete
        {
            is_active = false; // mark for removal
        }
        return; // skip physics update
    }

    vel_y += gravity * delta_time; // apply gravity to vertical velocity
    Projectile::update(delta_time); // call base update for position sync
}

void TaraBomb::trigger_explosion() // initiates detonation sequence
{
    if (exploded) return; // prevent double explosion

    exploded = true; // mark as detonated

    // stop moving
    vel_x = 0.0f; // halt horizontal movement
    vel_y = 0.0f; // halt vertical movement
    gravity = 0.0f; // disable gravity

    // switch to explosion sprite
    if (explosion_texture != nullptr) // check if texture loaded
    {
        sprite.setTexture(*explosion_texture, true); // switch to explosion sheet
    }

    origin_x = 64.0f; // set horizontal origin to center
    origin_y = 128.0f; // Anchor at bottom for ground alignment // set vertical origin to bottom
    sprite.setScale(2.5f, 2.5f); // Explosion size // scale up explosion for visibility
    sprite.setRotation(0.0f); // reset rotation

    explosion_anim->reset(); // restart animation from first frame
    explosion_anim->play(); // start explosion sequence
    explosion_anim->apply_to_sprite(sprite); // update sprite texture rect
}

void TaraBomb::deactivate() // handles premature deactivation
{
    if (!exploded) // check if not yet exploded
    {
        trigger_explosion(); // force explosion on deactivation
    }
}