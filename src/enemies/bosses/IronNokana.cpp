#include "../../include/enemies/bosses/IronNokana.h"
#include "../../include/combat/projectiles/Rocket.h"
#include "../../include/combat/projectiles/FlameStream.h"
#include "../../include/combat/projectiles/FireBombGrenade.h"
#include "../../include/render/Animation.h"
#include <cmath>
#include <cstdlib>

IronNokana::IronNokana() : Boss(30)   //  30 HP as specified
{
    //  missile burst of 2 fires at random intervals
    missile_fire_interval = 2.0f + (rand() % 30) / 10.0f;
    missile_cooldown = missile_fire_interval;
    missiles_left_in_burst = 0;

    //  flamethrower opens at random intervals
    flame_fire_interval = 4.0f + (rand() % 30) / 10.0f;
    flame_cooldown = flame_fire_interval;
    is_flaming = false;
    flame_duration = 0.0f;

    //  fire-bomb lob every 7 seconds
    firebomb_cooldown = 6.0f;
    firebomb_fire_interval = 7.0f;

    //  retreat state starts off; triggered when hp hits 50%
    retreat_triggered = false;
    retreat_speed = 220.0f;
    fully_retreated = false;
    retreat_start_x = 0.0f;

    //  infantry minion batch every 8 seconds
    minion_spawn_timer = 0.0f;
    minion_spawn_interval = 8.0f;

    //  store scale
    sprite_scale_x = 2.0f;
    sprite_scale_y = 2.0f;

    current_anim_idx = -1;
    for (int i = 0; i < 7; i++) {
        textures[i] = nullptr;
        animations[i] = nullptr;
    }

    load_textures();
    set_nokana_animation(STATE_WALK);
}

IronNokana::~IronNokana()
{
    for (int i = 0; i < 7; i++) {
        if (textures[i]) delete textures[i];
        if (animations[i]) delete animations[i];
    }
}

void IronNokana::load_textures()
{
    for (int i = 0; i < 7; i++) {
        textures[i] = new sf::Texture();
        animations[i] = new Animation();
    }

    const char* paths[] = { "resources/animation/enemy/bosses/iron_nokana/walk.png", "resources/animation/enemy/bosses/iron_nokana/rise.png", "resources/animation/enemy/bosses/iron_nokana/flatwalk.png", "resources/animation/enemy/bosses/iron_nokana/destroy.png", "resources/animation/enemy/bosses/iron_nokana/rised.png", "resources/animation/enemy/bosses/iron_nokana/risedflame.png", "resources/animation/enemy/bosses/iron_nokana/rise.png" };

    const int frame_counts[] = { 4, 19, 4, 20, 16, 33, 19 };

    for (int i = 0; i < 7; i++) {
        if (textures[i]->loadFromFile(paths[i])) {
            int total_w = textures[i]->getSize().x;
            int total_h = textures[i]->getSize().y;
            int frames = frame_counts[i];
            int frame_w = total_w / frames;
            
            frame_widths[i] = frame_w;
            float duration = 0.1f;
            
            if (i == STATE_RISE || i == STATE_LOWER || i == STATE_DESTROY) duration = 0.15f;
            else if (i == STATE_RISEDFLAME) duration = 0.08f;
            
            if (i == STATE_LOWER) {
                //  reverse the frames manually to create the lowering animation
                animations[i]->setup_frames(frames, duration, frame_w, total_h);
                for (int f = 0; f < frames; f++) {
                    animations[i]->set_frame_position(f, (frames - 1 - f) * frame_w, 0);
                }
            } else {
                animations[i]->setup_single_row(frames, duration, frame_w, total_h, 0, 0);
            }
            
            bool loop = true;
            if (i == STATE_RISE || i == STATE_LOWER || i == STATE_DESTROY) loop = false;
            animations[i]->set_looping(loop);
        }
    }

    body_sprite.setScale(sprite_scale_x, sprite_scale_y);
}

void IronNokana::set_nokana_animation(int idx)
{
    if (idx < 0 || idx >= 7) return;
    if (current_anim_idx == idx) return;
    
    current_anim_idx = idx;
    
    if (textures[idx] != nullptr)
    {
        body_sprite.setTexture(*textures[idx], true);
    }
    
    if (animations[idx] != nullptr)
    {
        animations[idx]->reset();
        animations[idx]->play();
    }
}

void IronNokana::update(float delta_time)
{
    //  base boss handles physics (gravity, on-ground snap, invincibility tick)
    Boss::update(delta_time);

    //  update the current animation
    if (current_anim_idx >= 0 && animations[current_anim_idx] != nullptr)
    {
        animations[current_anim_idx]->update(delta_time);
        animations[current_anim_idx]->apply_to_sprite(body_sprite);
    }

    //  if destroyed
    if (get_hp() <= 0)
    {
        if (current_anim_idx != STATE_DESTROY)
        {
            set_nokana_animation(STATE_DESTROY);
        }
        else if (animations[STATE_DESTROY] && animations[STATE_DESTROY]->is_finished())
        {
            set_alive(false);
        }
        return;
    }

    //  once retreat is triggered only move; no more attacking
    if (retreat_triggered)
    {
        if (current_anim_idx != STATE_FLATWALK)
        {
            set_nokana_animation(STATE_FLATWALK);
        }
        handle_retreat(delta_time);
        return;
    }

    //  latch retreat the moment hp drops to or below half
    if (get_hp() <= get_max_hp() / 2)
    {
        retreat_triggered = true;
        retreat_start_x = get_x();
        return;
    }

    //  only attack when the game has given us a target (the player)
    if (has_target())
    {
        //  manage flamethrower state transitions
        if (current_anim_idx == STATE_RISE)
        {
            //  wait for rise to finish before flaming
            if (animations[STATE_RISE] && animations[STATE_RISE]->is_finished())
            {
                is_flaming = true;
                set_nokana_animation(STATE_RISEDFLAME);
                flame_duration = 2.64f; // 33 frames * 0.08
                
                //  Spawn the flame stream projectile here
                float dir_x = 1.0f;
                if (get_target_x() < get_x())
                {
                    dir_x = -1.0f;
                }

                FlameStream* flame = new FlameStream();
                flame->set_position(get_x() + dir_x * 32.0f, get_y() + 48.0f);   //  bottom of chassis
                flame->set_velocity(dir_x * 200.0f, 0.0f);
                flame->load_texture("resources/projectile/flame/flame.png");
                queue_projectile(flame);
            }
        }
        else if (current_anim_idx == STATE_RISEDFLAME)
        {
            flame_duration -= delta_time;
            if (flame_duration <= 0.0f || (animations[STATE_RISEDFLAME] && animations[STATE_RISEDFLAME]->is_finished()))
            {
                is_flaming = false;
                set_nokana_animation(STATE_LOWER);
            }
        }
        else if (current_anim_idx == STATE_LOWER)
        {
            if (animations[STATE_LOWER] && animations[STATE_LOWER]->is_finished())
            {
                set_nokana_animation(STATE_WALK);
            }
        }

        fire_missiles(delta_time);
        fire_flamethrower(delta_time);
        fire_firebomb(delta_time);
    }
    else
    {
        //  only snap to walk if not currently doing a transition sequence
        if (current_anim_idx != STATE_WALK && current_anim_idx != STATE_RISE && current_anim_idx != STATE_RISEDFLAME && current_anim_idx != STATE_LOWER)
        {
            set_nokana_animation(STATE_WALK);
        }
    }

    minion_spawn_timer += delta_time;
}

void IronNokana::draw(sf::RenderWindow& window)
{
    float h = 118.0f; // default walk height
    if (current_anim_idx >= 0 && textures[current_anim_idx] != nullptr)
    {
        h = (float)textures[current_anim_idx]->getSize().y;
    }
    
    //  adjust offset so the bottom wheels always align with walk height
    float offset_y = (h - 118.0f) * sprite_scale_y;

    body_sprite.setPosition(get_x(), get_y() - offset_y);
    window.draw(body_sprite);

    //  let base class draw health bar overlay on top
    Boss::draw(window);
}

void IronNokana::take_damage(int amount, bool is_explosive)
{
    //  ignore damage if retreating or destroyed
    if (retreat_triggered || get_hp() <= 0) return;

    Boss::take_damage(amount, is_explosive);
    
    //  if this hit killed us
    if (get_hp() <= 0)
    {
        set_alive(true); // stay alive to play the animation
        set_nokana_animation(STATE_DESTROY);
    }
}

MyRect IronNokana::get_bounds() const
{
    return MyRect(body_sprite.getGlobalBounds().left, body_sprite.getGlobalBounds().top, body_sprite.getGlobalBounds().width, body_sprite.getGlobalBounds().height);
}

//  ATTACK HELPERS


void IronNokana::fire_missiles(float dt)
{
    //  don't decrement cooldown if currently doing the rise/lower/flame sequence
    if (is_flaming || current_anim_idx == STATE_RISE || current_anim_idx == STATE_LOWER || current_anim_idx == STATE_RISEDFLAME) return;

    missile_cooldown -= dt;
    if (missile_cooldown <= 0.0f)
    {
        missiles_left_in_burst = 2;
        missile_fire_interval = 2.0f + (rand() % 30) / 10.0f;
        missile_cooldown = missile_fire_interval;
    }

    if (missiles_left_in_burst > 0)
    {
        float dir_x = 1.0f;
        if (get_target_x() < get_x())
        {
            dir_x = -1.0f;
        }

        Rocket* r1 = new Rocket();
        r1->set_position(get_x(), get_y() - 64.0f);   //  top of chassis
        r1->set_velocity(dir_x * 400.0f, -50.0f);
        r1->load_texture("resources/projectile/rocket/right.png");
        queue_projectile(r1);

        missiles_left_in_burst--;

        if (missiles_left_in_burst > 0)
        {
            Rocket* r2 = new Rocket();
            r2->set_position(get_x(), get_y() - 64.0f);
            r2->set_velocity(dir_x * 400.0f, -150.0f); //  second one arcs higher
            r2->load_texture("resources/projectile/rocket/right.png");
            queue_projectile(r2);
            missiles_left_in_burst--;
        }
    }
}

void IronNokana::fire_flamethrower(float dt)
{
    //  don't decrement cooldown if currently doing the rise/lower/flame sequence
    if (is_flaming || current_anim_idx == STATE_RISE || current_anim_idx == STATE_LOWER || current_anim_idx == STATE_RISEDFLAME) return;

    flame_cooldown -= dt;
    if (flame_cooldown <= 0.0f)
    {
        //  Start the rise sequence
        set_nokana_animation(STATE_RISE);
        
        //  Reset cooldown with random interval so it doesn't trigger repeatedly
        flame_fire_interval = 4.0f + (rand() % 30) / 10.0f;
        flame_cooldown = flame_fire_interval;
    }
}

void IronNokana::fire_firebomb(float dt)
{
    firebomb_cooldown -= dt;
    if (firebomb_cooldown > 0.0f) return;

    //  lob a fire bomb in a ballistic arc toward the player
    float dx = get_target_x() - get_x();
    float raw_speed = abs_val(dx) * 0.6f;
    float horiz_spd = 350.0f;

    //  cap horizontal speed manually  
    if (raw_speed < horiz_spd)
    {
        horiz_spd = raw_speed;
    }

    //  preserve direction
    if (dx < 0.0f)
    {
        horiz_spd = -horiz_spd;
    }

    FireBombGrenade* fbg = new FireBombGrenade();
    fbg->set_position(get_x(), get_y() + 48.0f); //  Spawns from the hidden flamethrower at the bottom
    fbg->set_velocity(horiz_spd, -400.0f);   //  upward initial velocity gives a nice arc
    fbg->load_texture("resources/projectile/grenade/hand_grenade.png");
    queue_projectile(fbg);

    firebomb_cooldown = firebomb_fire_interval;
}


//  RETREAT drives off screen to the right


void IronNokana::handle_retreat(float dt)
{
    //  move positively along X until far off screen
    float new_x = get_x() + retreat_speed * dt;
    set_position(new_x, get_y());

    //  if moved roughly one full screen width away from its starting position
    if (new_x > retreat_start_x + 1000.0f)
    {
        fully_retreated = true;
        set_alive(false);
    }
}

bool IronNokana::has_fully_retreated() const
{
    return fully_retreated;
}


bool IronNokana::is_minion_spawn_ready()
{
    if (minion_spawn_timer >= minion_spawn_interval)
    {
        minion_spawn_timer = 0.0f;
        return true;
    }
    return false;
}


//  UTILITY


float IronNokana::abs_val(float v) const
{
    if (v < 0.0f) return -v;
    return v;
}