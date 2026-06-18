#include "../../include/enemies/bosses/UltimateBoss.h"
#include "../../include/combat/projectiles/Rocket.h"
#include "../../include/combat/projectiles/FlameStream.h"
#include "../../include/combat/projectiles/Bullet.h"
#include "../../include/combat/projectiles/SubmarineRocket.h"
#include "../../include/combat/projectiles/FireBombGrenade.h"
#include <cmath>
#include <cstdlib>   //  rand()

//  Combined HP is 90 (30 per component). The outer Boss class tracks the
//  running total so the shared health bar stays accurate without changes to it.
UltimateBoss::UltimateBoss(): Boss(90)
{
    component_max_hp = 30;
    ground_hp = component_max_hp;
    aerial_hp = component_max_hp;
    aquatic_hp = component_max_hp;

    //  start in ground state; the player sees the tank form first
    current_state = STATE_GROUND;
    state_timer = 0.0f;
    state_duration = 12.0f;

    //  ground-state attack timers
    missile_cooldown = 2.0f;
    flame_cooldown = 3.0f;

    //  aerial-state values; hover_y latched on first transition into aerial
    hover_y = 0.0f;
    hover_lerp_speed = 3.0f;
    strafe_dir = 1.0f;
    strafe_speed = 180.0f;
    rocket_cooldown = 2.0f;
    firebomb_cooldown = 3.5f;

    //  aquatic-state values; water_surface_y set by Game
    water_surface_y = 0.0f;
    patrol_dir = 1.0f;
    patrol_speed = 90.0f;
    hmg_cooldown = 0.5f;
    aquatic_rocket_cooldown = 3.0f;

    //  minion batch every 8 seconds
    minion_spawn_timer = 0.0f;
    minion_spawn_interval = 8.0f;

    //  stored scale so getScale() is never called
    sprite_scale_x = 4.5f;
    sprite_scale_y = 4.5f;

    load_textures();
}

UltimateBoss::~UltimateBoss()
{
}

void UltimateBoss::load_textures()
{
    //  each state reuses the sprite from its original boss
    if (ground_texture.loadFromFile("resources/animation/enemy/bosses/iron_nokana.png"))
    {
        ground_sprite.setTexture(ground_texture);
        ground_sprite.setScale(sprite_scale_x, sprite_scale_y);
    }
    if (aerial_texture.loadFromFile("resources/animation/enemy/bosses/hairbuster_riberts.png"))
    {
        aerial_sprite.setTexture(aerial_texture);
        aerial_sprite.setScale(sprite_scale_x, sprite_scale_y);
    }
    if (aquatic_texture.loadFromFile("resources/animation/enemy/bosses/sea_satan.png"))
    {
        aquatic_sprite.setTexture(aquatic_texture);
        aquatic_sprite.setScale(sprite_scale_x * 1.1f, sprite_scale_y * 1.1f);
    }
}

void UltimateBoss::set_water_surface_y(float y)
{
    water_surface_y = y;
}

//  DAMAGE ROUTING  always hits the currently active state's HP pool

void UltimateBoss::take_damage(int amount, bool is_explosive)
{
    //  route the hit to the active pool
    if (current_state == STATE_GROUND)
    {
        ground_hp -= amount;
        if (ground_hp < 0) ground_hp = 0;
    }
    else if (current_state == STATE_AERIAL)
    {
        aerial_hp -= amount;
        if (aerial_hp < 0) aerial_hp = 0;
    }
    else if (current_state == STATE_AQUATIC)
    {
        aquatic_hp -= amount;
        if (aquatic_hp < 0) aquatic_hp = 0;
    }

    //  keep the shared HP total in sync so the base health-bar still works
    int total = ground_hp + aerial_hp + aquatic_hp;
    set_hp_direct(total);

    //  if the active pool just emptied, force an immediate state transition
    bool active_pool_empty = false;
    if (current_state == STATE_GROUND && ground_hp <= 0) active_pool_empty = true;
    if (current_state == STATE_AERIAL && aerial_hp <= 0) active_pool_empty = true;
    if (current_state == STATE_AQUATIC && aquatic_hp <= 0) active_pool_empty = true;

    if (active_pool_empty)
    {
        if (is_fully_dead())
        {
            //  all three pools exhausted; the boss truly dies
            set_alive(false);
        }
        else
        {
            //  switch to the next available state immediately
            current_state = pick_next_state();
            state_timer = 0.0f;
            state_duration = (float)rand_range(10, 15);
        }
    }
}

bool UltimateBoss::is_fully_dead() const
{
    return (ground_hp <= 0 && aerial_hp <= 0 && aquatic_hp <= 0);
}


//  STATE TRANSITION

void UltimateBoss::try_transition()
{
    if (state_timer < state_duration) return;

    current_state = pick_next_state();
    state_timer = 0.0f;
    state_duration = (float)(10 + rand() % 6); // 10-15 seconds

    //  reset all attack timers on entry so nothing fires instantly
    missile_cooldown = 1.5f;
    flame_cooldown = 2.0f;
    rocket_cooldown = 2.0f;
    firebomb_cooldown = 2.5f;
    hmg_cooldown = 0.5f;
    aquatic_rocket_cooldown = 2.5f;

    //  latch hover altitude if we just entered aerial mode
    if (current_state == STATE_AERIAL && hover_y == 0.0f)
    {
        hover_y = get_y() - 400.0f;   //  rise 400 pixels above current position
    }
}

int UltimateBoss::pick_next_state() const
{
    //  build a list of states whose HP pool is not yet empty
    int available[3];
    int       count = 0;

    if (ground_hp > 0) { available[count] = STATE_GROUND;  count++; }
    if (aerial_hp > 0) { available[count] = STATE_AERIAL;  count++; }
    if (aquatic_hp > 0) { available[count] = STATE_AQUATIC; count++; }

    if (count == 0) return current_state;   //  all dead; caller handles this

    //  prefer a different state when more than one is available
    if (count > 1)
    {
        int other[3];
        int other_count = 0;

        for (int i = 0; i < count; i++)
        {
            if (available[i] != current_state)
            {
                other[other_count] = available[i];
                other_count++;
            }
        }

        if (other_count > 0)
        {
            return other[rand() % other_count];
        }
    }

    return available[rand() % count];
}

//  UPDATE  polymorphic dispatch by current state

void UltimateBoss::update(float delta_time)
{
    state_timer += delta_time;
    try_transition();

    //  call the correct per-state method via virtual dispatch
    if (current_state == STATE_GROUND)
    {
        update_ground(delta_time);
    }
    else if (current_state == STATE_AERIAL)
    {
        update_aerial(delta_time);
    }
    else if (current_state == STATE_AQUATIC)
    {
        update_aquatic(delta_time);
    }

    minion_spawn_timer += delta_time;
}

//  PER-STATE UPDATES 

void UltimateBoss::update_ground(float dt)
{
    //  ground state respects gravity; base Boss physics apply
    Boss::update(dt);

    if (!has_target()) return;

    //  ---- missile burst ----
    missile_cooldown -= dt;
    if (missile_cooldown <= 0.0f)
    {
        float dx = get_target_x() - get_x();
        float dy = get_target_y() - get_y();
        float dist = sqrt(dx * dx + dy * dy);

        if (dist > 0.0f)
        {
            dx = dx / dist;
            dy = dy / dist;
        }

        Rocket* r = new Rocket();
        r->set_position(get_x(), get_y() - 64.0f);
        r->set_velocity(dx * 380.0f, dy * 380.0f);
        r->load_texture("resources/projectile/rocket/right.png");
        queue_projectile(r);

        missile_cooldown = 2.5f;
    }

    //   flamethrower 
    flame_cooldown -= dt;
    if (flame_cooldown <= 0.0f)
    {
        float dir_x = 1.0f;
        if (get_target_x() < get_x())
        {
            dir_x = -1.0f;
        }

        FlameStream* flame = new FlameStream();
        flame->set_position(get_x() + dir_x * 32.0f, get_y() + 48.0f);
        flame->set_velocity(dir_x * 200.0f, 0.0f);
        flame->load_texture("resources/projectile/flame/flame.png");
        queue_projectile(flame);

        flame_cooldown = 5.0f;
    }
}

void UltimateBoss::update_aerial(float dt)
{
    //  aerial state: manually hover, no base gravity
    if (hover_y == 0.0f)
    {
        hover_y = get_y();
    }

    //  drift back to hover altitude
    float diff = hover_y - get_y();
    float correction = diff * hover_lerp_speed * dt;
    set_position(get_x(), get_y() + correction);

    //  horizontal strafe
    float new_x = get_x() + strafe_dir * strafe_speed * dt;
    if (new_x > 2400.0f)
    {
        strafe_dir = -1.0f;
        new_x = 2400.0f;
    }
    if (new_x < 200.0f)
    {
        strafe_dir = 1.0f;
        new_x = 200.0f;
    }
    set_position(new_x, get_y());

    if (!has_target()) return;

    //   rockets 
    rocket_cooldown -= dt;
    if (rocket_cooldown <= 0.0f)
    {
        float dx = get_target_x() - get_x();
        float dy = get_target_y() - get_y();
        float dist = sqrt(dx * dx + dy * dy);

        if (dist > 0.0f)
        {
            dx = dx / dist;
            dy = dy / dist;
        }

        Rocket* r = new Rocket();
        r->set_position(get_x(), get_y() + 32.0f);
        r->set_velocity(dx * 420.0f, dy * 420.0f);
        r->load_texture("resources/projectile/rocket/right.png");
        queue_projectile(r);

        rocket_cooldown = 2.5f;
    }

    //   fire-bomb 
    firebomb_cooldown -= dt;
    if (firebomb_cooldown <= 0.0f)
    {
        float dx = get_target_x() - get_x();
        float raw_speed = abs_val(dx) * 0.5f;
        float horiz_spd = 300.0f;

        if (raw_speed < horiz_spd)
        {
            horiz_spd = raw_speed;
        }
        if (dx < 0.0f)
        {
            horiz_spd = -horiz_spd;
        }

        FireBombGrenade* fbg = new FireBombGrenade();
        fbg->set_position(get_x(), get_y() + 16.0f);
        fbg->set_velocity(horiz_spd, -350.0f);
        fbg->load_texture("resources/projectile/grenade/hand_grenade.png");
        queue_projectile(fbg);

        firebomb_cooldown = 4.5f;
    }
}

void UltimateBoss::update_aquatic(float dt)
{
    //  aquatic state float at sea level, no base gravity
    if (water_surface_y == 0.0f)
    {
        water_surface_y = get_y();
    }

    //  bob toward the sea surface
    float target_y = water_surface_y + 20.0f;
    float diff = target_y - get_y();
    float correction = diff * 2.5f * dt;
    set_position(get_x(), get_y() + correction);

    //  slow patrol
    float new_x = get_x() + patrol_dir * patrol_speed * dt;
    if (new_x > 6000.0f)
    {
        patrol_dir = -1.0f;
        new_x = 6000.0f;
    }
    if (new_x < 200.0f)
    {
        patrol_dir = 1.0f;
        new_x = 200.0f;
    }
    set_position(new_x, get_y());

    if (!has_target()) return;

    //   twin HMG 
    hmg_cooldown -= dt;
    if (hmg_cooldown <= 0.0f)
    {
        Bullet* left_bullet = new Bullet();
        left_bullet->set_position(get_x() - 96.0f, get_y());
        left_bullet->set_velocity(-500.0f, 0.0f);
        left_bullet->load_texture("resources/projectile/bullet/right.png");
        queue_projectile(left_bullet);

        Bullet* right_bullet = new Bullet();
        right_bullet->set_position(get_x() + 96.0f, get_y());
        right_bullet->set_velocity(500.0f, 0.0f);
        right_bullet->load_texture("resources/projectile/bullet/right.png");
        queue_projectile(right_bullet);

        hmg_cooldown = 0.125f;
    }

    //   aimed rockets 
    aquatic_rocket_cooldown -= dt;
    if (aquatic_rocket_cooldown <= 0.0f)
    {
        float dx = get_target_x() - get_x();
        float dy = get_target_y() - get_y();
        float dist = sqrt(dx * dx + dy * dy);

        if (dist > 0.0f)
        {
            dx = dx / dist;
            dy = dy / dist;
        }

        SubmarineRocket* r = new SubmarineRocket();
        r->set_position(get_x(), get_y() - 48.0f);
        r->set_velocity(dx * 400.0f, dy * 400.0f);
        r->load_texture("resources/projectile/rocket/down.png");
        queue_projectile(r);

        aquatic_rocket_cooldown = 4.0f;
    }
}

//  DRAW   shows the sprite that matches the current active state

void UltimateBoss::draw(sf::RenderWindow& window)
{
    //  virtual dispatch picks the right sprite for the active state
    draw_active_sprite(window);
    Boss::draw(window);
}

void UltimateBoss::draw_active_sprite(sf::RenderWindow& window)
{
    if (current_state == STATE_GROUND)
    {
        ground_sprite.setPosition(get_x(), get_y());
        window.draw(ground_sprite);
    }
    else if (current_state == STATE_AERIAL)
    {
        //  flip to face the player using stored scale; no getScale() call
        float face_x = sprite_scale_x;
        if (has_target() && get_target_x() < get_x())
        {
            face_x = -sprite_scale_x;
        }
        aerial_sprite.setScale(face_x, sprite_scale_y);
        aerial_sprite.setPosition(get_x(), get_y());
        window.draw(aerial_sprite);
    }
    else if (current_state == STATE_AQUATIC)
    {
        aquatic_sprite.setPosition(get_x(), get_y());
        window.draw(aquatic_sprite);
    }
}

//  MINION TIMER

bool UltimateBoss::is_minion_spawn_ready()
{
    if (minion_spawn_timer >= minion_spawn_interval)
    {
        minion_spawn_timer = 0.0f;
        return true;
    }
    return false;
}

int UltimateBoss::get_current_state() const
{
    return current_state;
}

//  UTILITY

float UltimateBoss::abs_val(float v) const
{
    if (v < 0.0f) return -v;
    return v;
}

int UltimateBoss::rand_range(int lo, int hi) const
{
    //  inclusive range [lo, hi] using only the C standard rand()
    return lo + rand() % (hi - lo + 1);
}

MyRect UltimateBoss::get_bounds() const
{
    if (current_state == STATE_GROUND) {
        return MyRect(ground_sprite.getGlobalBounds().left, ground_sprite.getGlobalBounds().top, ground_sprite.getGlobalBounds().width, ground_sprite.getGlobalBounds().height);
    } else if (current_state == STATE_AERIAL) {
        return MyRect(aerial_sprite.getGlobalBounds().left, aerial_sprite.getGlobalBounds().top, aerial_sprite.getGlobalBounds().width, aerial_sprite.getGlobalBounds().height);
    } else if (current_state == STATE_AQUATIC) {
        return MyRect(aquatic_sprite.getGlobalBounds().left, aquatic_sprite.getGlobalBounds().top, aquatic_sprite.getGlobalBounds().width, aquatic_sprite.getGlobalBounds().height);
    }
    return MyRect(0.0f, 0.0f, 0.0f, 0.0f);
}