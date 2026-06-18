#include "../../include/enemies/bosses/SeaSatan.h"
#include "../../include/combat/projectiles/Bullet.h"
#include "../../include/combat/projectiles/SubmarineRocket.h"
#include <cmath>

SeaSatan::SeaSatan()
    : Boss(30)   //  30 HP as specified
{
    //  water surface latched from Game after spawn; start at 0 as a sentinel
    water_surface_y = 0.0f;
    bob_lerp_speed = 2.5f;

    //  slow patrol so the player can actually fight back
    patrol_speed = 80.0f;
    patrol_dir = 1.0f;
    patrol_left_bound = 200.0f;
    patrol_right_bound = 3200.0f;

    //  HMG fires both guns at once every 0.125 s (double pistol rate per spec)
    hmg_cooldown = 0.5f;
    hmg_fire_interval = 0.125f;

    //  aimed rocket every 4 seconds
    rocket_cooldown = 3.0f;
    rocket_fire_interval = 4.0f;

    //  dives downward on retreat
    retreat_triggered = false;
    retreat_speed = 240.0f;
    fully_retreated = false;
    retreat_start_y = 0.0f;

    //  aquatic minion batch every 12 seconds
    minion_spawn_timer = 0.0f;
    minion_spawn_interval = 12.0f;

    //  store scale so getScale() is never needed
    sprite_scale_x = 5.0f;
    sprite_scale_y = 5.0f;

    idle_texture = new sf::Texture();
    death_texture = new sf::Texture();
    idle_anim = new Animation();
    death_anim = new Animation();
    current_anim = nullptr;

    load_textures();
}

SeaSatan::~SeaSatan()
{
    if (idle_texture) delete idle_texture;
    if (death_texture) delete death_texture;
    if (idle_anim) delete idle_anim;
    if (death_anim) delete death_anim;
}

void SeaSatan::load_textures()
{
    if (idle_texture->loadFromFile("resources/animation/enemy/bosses/sea_satan/idle.png"))
    {
        int total_w = idle_texture->getSize().x;
        int total_h = idle_texture->getSize().y;
        
        // Guessing 4 frames for idle submarine bobbing
        idle_anim->setup_single_row(4, 0.15f, total_w / 4, total_h);
        idle_anim->set_looping(true);
        idle_anim->play();
        
        current_anim = idle_anim;
        sprite.setTexture(*idle_texture);
        sprite.setScale(sprite_scale_x, sprite_scale_y);
    }
    
    if (death_texture->loadFromFile("resources/animation/enemy/bosses/sea_satan/death.png"))
    {
        int total_w = death_texture->getSize().x;
        int total_h = death_texture->getSize().y;
        
        // Death animations are usually longer, guessing 10 frames
        death_anim->setup_single_row(10, 0.1f, total_w / 10, total_h);
        death_anim->set_looping(false);
    }
}

void SeaSatan::set_water_surface_y(float y)
{
    water_surface_y = y;
    retreat_start_y = y;   //  initialise retreat reference at the same time
}

void SeaSatan::update(float delta_time)
{
    //  aquatic boss floats; base physics are skipped to prevent sinking
    //  Boss::update() is intentionally NOT called here

    //  latch water surface on first frame if Game did not call set_water_surface_y
    if (water_surface_y == 0.0f)
    {
        water_surface_y = get_y();
        retreat_start_y = get_y();
    }

    if (retreat_triggered)
    {
        handle_retreat(delta_time);
        if (current_anim)
        {
            current_anim->update(delta_time);
            current_anim->apply_to_sprite(sprite);
        }
        return;
    }

    //  check HP for death or retreat
    if (get_hp() <= 0)
    {
        if (current_anim != death_anim)
        {
            current_anim = death_anim;
            sprite.setTexture(*death_texture);
            current_anim->reset();
            current_anim->play();
        }
    }
    else if (get_hp() <= get_max_hp() / 2)
    {
        retreat_triggered = true;
        retreat_start_y = get_y();
        return;
    }

    do_bob(delta_time);
    do_patrol(delta_time);
    
    if (has_target())
    {
        fire_hmg(delta_time);
        fire_rockets(delta_time);
    }

    if (current_anim)
    {
        current_anim->update(delta_time);
        current_anim->apply_to_sprite(sprite);
    }

    minion_spawn_timer += delta_time;
}

void SeaSatan::draw(sf::RenderWindow& window)
{
    sprite.setPosition(get_x(), get_y());
    Boss::draw(window);
}


//  MOVEMENT


void SeaSatan::do_bob(float dt)
{
    //  gently keep the submarine at just below the water surface
    float target_y = water_surface_y + 20.0f;
    float current_y = get_y();
    float diff = target_y - current_y;
    float correction = diff * bob_lerp_speed * dt;
    set_position(get_x(), current_y + correction);
}

void SeaSatan::do_patrol(float dt)
{
    float new_x = get_x() + patrol_dir * patrol_speed * dt;

    if (new_x > patrol_right_bound)
    {
        patrol_dir = -1.0f;
        new_x = patrol_right_bound;
    }
    if (new_x < patrol_left_bound)
    {
        patrol_dir = 1.0f;
        new_x = patrol_left_bound;
    }

    set_position(new_x, get_y());
}


//  ATTACKS


void SeaSatan::fire_hmg(float dt)
{
    hmg_cooldown -= dt;
    if (hmg_cooldown > 0.0f) return;

    Bullet* left_bullet = new Bullet();
    left_bullet->set_position(get_x() - 96.0f, get_y());
    left_bullet->set_velocity(-500.0f, 0.0f);
    left_bullet->load_texture("resources/projectile/bullet/right.png");
    queue_projectile(left_bullet);

    //  right gun fires simultaneously as per spec
    Bullet* right_bullet = new Bullet();
    right_bullet->set_position(get_x() + 96.0f, get_y());
    right_bullet->set_velocity(500.0f, 0.0f);
    right_bullet->load_texture("resources/projectile/bullet/right.png");
    queue_projectile(right_bullet);

    hmg_cooldown = hmg_fire_interval;
}

void SeaSatan::fire_rockets(float dt)
{
    rocket_cooldown -= dt;
    if (rocket_cooldown > 0.0f) return;

    float dx = get_target_x() - get_x();
    float dy = get_target_y() - get_y();
    float dist = sqrt(dx * dx + dy * dy);

    if (dist > 0.0f)
    {
        dx = dx / dist;
        dy = dy / dist;
    }

    SubmarineRocket* r = new SubmarineRocket();
    r->set_position(get_x(), get_y() - 48.0f);   //  fired from the conning tower
    r->set_velocity(dx * 400.0f, dy * 400.0f);
    r->load_texture("resources/projectile/rocket/down.png");
    queue_projectile(r);

    rocket_cooldown = rocket_fire_interval;
}


//  RETREAT: dives straight down into the depths


void SeaSatan::handle_retreat(float dt)
{
    float new_y = get_y() + retreat_speed * dt;
    set_position(get_x(), new_y);

    //  600 pixels below the retreat start position is far enough off screen
    if (new_y > retreat_start_y + 600.0f)
    {
        fully_retreated = true;
        set_alive(false);
    }
}

bool SeaSatan::has_fully_retreated() const
{
    return fully_retreated;
}


//  MINION TIMER


bool SeaSatan::is_minion_spawn_ready()
{
    if (minion_spawn_timer >= minion_spawn_interval)
    {
        minion_spawn_timer = 0.0f;
        return true;
    }
    return false;
}