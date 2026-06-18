#include "../../include/enemies/bosses/HairbusterRiberts.h"
#include "../../include/combat/projectiles/Rocket.h"
#include "../../include/combat/projectiles/FireBombGrenade.h"
#include <cmath>

HairbusterRiberts::HairbusterRiberts() : Boss(30)   //  30 HP
{
    //  hover altitude is latched from the spawn position on the very first frame
    hover_y = 0.0f;
    hover_lerp_speed = 3.0f;

    //  strafe back and forth in a wide patrol band
    strafe_speed = 160.0f;
    strafe_dir = 1.0f;
    strafe_left_bound = 200.0f;
    strafe_right_bound = 2400.0f;

    //  fire a rocket every 2.5 seconds
    rocket_cooldown = 1.5f;
    rocket_fire_interval = 2.5f;

    //  fire-bomb salvo of 2 every 5 seconds
    firebomb_cooldown = 4.0f;
    firebomb_fire_interval = 5.0f;
    firebomb_burst_left = 0;

    //  flies straight up and off-screen on retreat
    retreat_triggered = false;
    retreat_speed = 280.0f;
    fully_retreated = false;
    retreat_start_y = 0.0f;

    //  aerial minion batch every 10 seconds (paratroopers / flying tara)
    minion_spawn_timer = 0.0f;
    minion_spawn_interval = 10.0f;

    //  store scale locally so getScale() is never needed
    sprite_scale_x = 4.0f;
    sprite_scale_y = 4.0f;

    load_textures();
}

HairbusterRiberts::~HairbusterRiberts()
{
}

void HairbusterRiberts::load_textures()
{
    if (body_texture.loadFromFile("resources/animation/enemy/bosses/hairbuster_riberts.png"))
    {
        body_sprite.setTexture(body_texture);
        //  position is driven from top-left corner
        body_sprite.setScale(sprite_scale_x, sprite_scale_y);
    }
}

void HairbusterRiberts::update(float delta_time)
{
    //  aerial boss ignores gravity entirely; hover height is managed manually
    //  so we do NOT call Boss::update() here to skip the physics step

    //  latch the spawn altitude on the very first frame
    if (hover_y == 0.0f)
    {
        hover_y = get_y();
        retreat_start_y = hover_y;
    }

    if (retreat_triggered)
    {
        handle_retreat(delta_time);
        return;
    }

    //  check 50% HP threshold
    if (get_hp() <= get_max_hp() / 2)
    {
        retreat_triggered = true;
        retreat_start_y = get_y();
        return;
    }

    do_hover(delta_time);
    do_strafe(delta_time);

    if (has_target())
    {
        fire_rockets(delta_time);
        fire_firebombs(delta_time);
    }

    minion_spawn_timer += delta_time;
}

void HairbusterRiberts::draw(sf::RenderWindow& window)
{
    //  flip the sprite to face the player using stored scale values
    float face_x = sprite_scale_x;
    if (has_target() && get_target_x() < get_x())
    {
        face_x = -sprite_scale_x;   //  mirror horizontally to face left
    }
    body_sprite.setScale(face_x, sprite_scale_y);
    body_sprite.setPosition(get_x(), get_y());
    window.draw(body_sprite);

    Boss::draw(window);
}

MyRect HairbusterRiberts::get_bounds() const
{
    return MyRect(body_sprite.getGlobalBounds().left, body_sprite.getGlobalBounds().top, body_sprite.getGlobalBounds().width, body_sprite.getGlobalBounds().height);
}


//  MOVEMENT


void HairbusterRiberts::do_hover(float dt)
{
    //  gently interpolate back to the target hover altitude each frame
    float current_y = get_y();
    float diff = hover_y - current_y;
    float correction = diff * hover_lerp_speed * dt;
    set_position(get_x(), current_y + correction);
}

void HairbusterRiberts::do_strafe(float dt)
{
    //  move horizontally and flip direction at the patrol boundaries
    float new_x = get_x() + strafe_dir * strafe_speed * dt;

    if (new_x > strafe_right_bound)
    {
        strafe_dir = -1.0f;
        new_x = strafe_right_bound;
    }
    if (new_x < strafe_left_bound)
    {
        strafe_dir = 1.0f;
        new_x = strafe_left_bound;
    }

    set_position(new_x, get_y());
}


//  ATTACKS


void HairbusterRiberts::fire_rockets(float dt)
{
    rocket_cooldown -= dt;
    if (rocket_cooldown > 0.0f) return;

    //  aim directly at the player
    float dx = get_target_x() - get_x();
    float dy = get_target_y() - get_y();
    float dist = sqrt(dx * dx + dy * dy);

    if (dist > 0.0f)
    {
        dx = dx / dist;
        dy = dy / dist;
    }

    Rocket* r = new Rocket();
    r->set_position(get_x(), get_y() + 32.0f);   //  wing-mounted launcher position
    r->set_velocity(dx * 420.0f, dy * 420.0f);
    r->load_texture("resources/projectile/rocket/right.png");
    queue_projectile(r);

    rocket_cooldown = rocket_fire_interval;
}

void HairbusterRiberts::fire_firebombs(float dt)
{
    firebomb_cooldown -= dt;
    if (firebomb_cooldown > 0.0f) return;

    //  mid burst: fire the next bomb with a small gap between them
    if (firebomb_burst_left > 0)
    {
        float dx = get_target_x() - get_x();
        float raw_speed = abs_val(dx) * 0.5f;
        float horiz_spd = 300.0f;

        //  cap speed without std::min
        if (raw_speed < horiz_spd)
        {
            horiz_spd = raw_speed;
        }

        //  preserve the correct direction
        if (dx < 0.0f)
        {
            horiz_spd = -horiz_spd;
        }

        FireBombGrenade* fbg = new FireBombGrenade();
        fbg->set_position(get_x(), get_y() + 16.0f);
        fbg->set_velocity(horiz_spd, -350.0f);
        fbg->load_texture("resources/projectile/grenade/hand_grenade.png");
        queue_projectile(fbg);

        firebomb_burst_left--;
        firebomb_cooldown = 0.3f;   //  short gap between the two bombs in a salvo
        return;
    }

    //  start a fresh 2-bomb salvo
    firebomb_burst_left = 2;
    firebomb_cooldown = firebomb_fire_interval;
}


//  RETREAT - flies straight upward off-screen


void HairbusterRiberts::handle_retreat(float dt)
{
    float new_y = get_y() - retreat_speed * dt;
    set_position(get_x(), new_y);

    //  800 pixels above the retreat start means well off-screen
    if (new_y < retreat_start_y - 800.0f)
    {
        fully_retreated = true;
        set_alive(false);
    }
}

bool HairbusterRiberts::has_fully_retreated() const
{
    return fully_retreated;
}


//  MINION TIMER


bool HairbusterRiberts::is_minion_spawn_ready()
{
    if (minion_spawn_timer >= minion_spawn_interval)
    {
        minion_spawn_timer = 0.0f;
        return true;
    }
    return false;
}


//  UTILITY


float HairbusterRiberts::abs_val(float v) const
{
    if (v < 0.0f) return -v;
    return v;
}