#include "../../../include/combat/projectiles/Grenade.h"

Grenade::Grenade() : Projectile()
{
    damage = 5;
    timer = 0.0f;
    max_lifetime = 2.0f;
    gravity = 1500.0f;

    exploded = false;
    explosion_x = 0.0f;
    explosion_y = 0.0f;
    explosion_radius = 192.0f;
    
    // Load the grenade sprite to make it visible while flying
    load_texture("resources/projectile/grenade/hand_grenade.png");

    explosion_texture = new sf::Texture();
    if (explosion_texture->loadFromFile("resources/animation/explosion.png"))
    {
        // success
    }

    // explosion animation: 20 frames, 128x128 pixels each
    explosion_anim = new Animation();
    explosion_anim->setup_single_row(20, 0.05f, 128, 128, 0, 0);
    explosion_anim->set_looping(false);
}

Grenade::~Grenade()
{
    if (explosion_anim != nullptr) delete explosion_anim;
    if (explosion_texture != nullptr) delete explosion_texture;
}

void Grenade::update(float delta_time)
{
    if (!is_active) return;

    if (exploded)
    {
        // play explosion animation and stay in place
        explosion_anim->update(delta_time);
        explosion_anim->apply_to_sprite(sprite);

        if (explosion_anim->is_finished())
        {
            is_active = false;
        }
        return;
    }

    vel_y += gravity * delta_time;
    Projectile::update(delta_time);
    
    timer += delta_time;
    if (timer >= max_lifetime)
    {
        trigger_explosion();
    }
    
    // Rotate grenade as it flies
    sprite.rotate(10.0f);
}

void Grenade::trigger_explosion()
{
    if (exploded) return;

    exploded = true;
    explosion_x = pos_x;
    explosion_y = pos_y;
    
    // stop moving
    vel_x = 0.0f;
    vel_y = 0.0f;
    gravity = 0.0f;
    
    // switch to explosion sprite
    if (explosion_texture != nullptr)
    {
        sprite.setTexture(*explosion_texture, true);
    }
    
    origin_x = 64.0f;
    origin_y = 128.0f; // Explosion frame is 128px high, anchor at bottom
    sprite.setScale(3.0f, 3.0f); // Make the explosion bigger
    sprite.setRotation(0.0f); // Reset rotation for explosion

    explosion_anim->reset();
    explosion_anim->play();
    explosion_anim->apply_to_sprite(sprite); // apply first frame immediately so it doesn't draw the whole sheet
}

void Grenade::deactivate()
{
    if (!exploded)
    {
        trigger_explosion();
    }
}
