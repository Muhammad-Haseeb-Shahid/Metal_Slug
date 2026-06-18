#include "../../include/enemies/base/Martian.h"
#include "../../include/render/Animation.h"
#include "../../include/combat/projectiles/Bullet.h"
#include "../../include/combat/projectiles/LaserBeam.h"
#include <cmath>

Martian::Martian() : Enemy()
{
    hp = 3;
    phase = 1;
    attack_timer = 0.0f;
    current_anim_idx = -1;

    for (int i = 0; i < 6; i++) {
        textures[i] = new sf::Texture();
        animations[i] = new Animation();
    }

    const char* paths[] = {  "resources/animation/enemy/martian/idle.png","resources/animation/enemy/martian/walk.png","resources/animation/enemy/martian/shoot.png","resources/animation/enemy/martian/turn.png","resources/animation/enemy/martian/death.png", "resources/animation/enemy/martian/death_by_flame.png"};

    // Frame widths (handle 96x96 for shoot, 64x64 for others, custom for idle/walk)
    for (int i = 0; i < 6; i++) {
        if (textures[i]->loadFromFile(paths[i])) {
            int tex_w = textures[i]->getSize().x;
            int tex_h = textures[i]->getSize().y;
            
            int fw = tex_h; // default square
            int frames = tex_w / fw;
            
            if (i == 0) {
                fw = 52; // idle is 52 wide
                tex_h = 45; // idle is 45 high
                frames = 4;
            }
            if (i == 1) {
                fw = 51; // walk is 51 wide
                frames = 16;
            }
            
            if (frames < 1) frames = 1;
            
            frame_widths[i] = fw;
            float duration = (i == 2) ? 0.08f : 0.12f; 
            animations[i]->setup_single_row(frames, duration, fw, tex_h, 0, 0);
            animations[i]->set_looping(i < 4); 
        }
    }

    sprite.setScale(3.0f, 3.0f);
    set_martian_animation(0); // idle
    is_alive = true;
}

Martian::~Martian()
{
    for (int i = 0; i < 6; i++) {
        if (textures[i]) delete textures[i];
        if (animations[i]) delete animations[i];
    }
}

void Martian::set_martian_animation(int idx) {
    if (idx < 0 || idx >= 6) return;
    if (current_anim_idx == idx) return;
    
    current_anim_idx = idx;
    sprite.setTexture(*textures[idx]);
    
    int h = textures[idx]->getSize().y;
    int w = frame_widths[idx];
    
    // Custom origins to align character feet across different sprite heights
    if (idx == 0) { origin_x = (float)w / 2.0f; origin_y = 45.0f; } // idle (height 45)
    else if (idx == 1) { origin_x = (float)w / 2.0f; origin_y = (float)h; } // walk
    else if (idx == 2)
    {
        origin_x = (float)w / 2.0f;
        origin_y = (h == 96) ? 69.0f : (float)h; // Shoot frame alignment
    }
    else if (idx == 3) {
        origin_x = (float)w / 2.0f;
        origin_y = (h == 64) ? 60.0f : (float)h; // Turn frame alignment
    }
    else { origin_x = (float)w / 2.0f; origin_y = (float)h; } // others
    
    animations[idx]->reset();
    animations[idx]->play();
    has_fired = false;
}

void Martian::take_damage(int amount, bool is_explosive)
{
    if (!is_alive || current_anim_idx >= 4) return;
    
    hp -= amount;
    
    if (hp <= 0)
    {
        if (is_explosive) // Fire damage counts as explosive here
        {
            // Die immediately with burning animation
            set_martian_animation(5);
            hp = 0; // ensure we stay dead
        }
        else if (phase == 1)
        {
            // Transition to Phase 2: ground walking
            phase = 2;
            hp = 1;
            is_on_ground = false;
        }
        else
        {
            // Die
            set_martian_animation(4);
        }
    }
}

void Martian::update(float delta_time)
{
    if (!is_alive) return;
    
    if (current_anim_idx >= 4) {
        // Death animation update
        animations[current_anim_idx]->update(delta_time);
        animations[current_anim_idx]->apply_to_sprite(sprite);
        if (animations[current_anim_idx]->is_finished()) {
            is_alive = false;
        }
        Character::update(delta_time);
        return;
    }

    attack_timer -= delta_time;
    
    if (phase == 1)
    {
        // Hover
        set_martian_animation(0);
        float dx = target_x - pos_x;
        if (dx > 0) { pos_x += 1.5f; sprite.setScale(-3.0f, 3.0f); }
        else { pos_x -= 1.5f; sprite.setScale(3.0f, 3.0f); }
        
        if (std::abs(dx) < 50.0f && attack_timer <= 0.0f)
        {
            if (current_anim_idx != 2) {
                set_martian_animation(2); // shoot
                has_fired = false;
            }

            if (!has_fired && animations[2]->get_current_frame() == 4) {
                has_fired = true;
                attack_timer = 2.5f;
                LaserBeam* l = new LaserBeam(false);
                l->set_position(pos_x, pos_y);
                l->set_active(true);
                pending_projectile = l;
            }
        }
    }
    else
    {
        // Walking phase
        if (!is_on_ground)
        {
            velocity_y += 0.8f;
            pos_y += velocity_y;
        }
        else
        {
            float dx = target_x - pos_x;
            float dist = std::abs(dx);
            if (dist < 400.0f && attack_timer <= 0.0f)
            {
                if (current_anim_idx != 2) {
                    set_martian_animation(2); // shoot
                    has_fired = false;
                }

                if (!has_fired && animations[2]->get_current_frame() == 4) {
                    
                    has_fired = true;
                    attack_timer = 3.0f;
                    Bullet* b = new Bullet();
                    int move_dir = (dx > 0) ? 1 : -1;
                    b->set_position(pos_x + (move_dir * 40.0f), pos_y - 45.0f);
                    b->set_velocity(move_dir * 300.0f, 0.0f);
                    b->set_active(true);
                    pending_projectile = b;
                    
                }
            }
            else if (current_anim_idx != 2 || animations[2]->is_finished()) {

                set_martian_animation(1); // walk

                if (dx > 0) { pos_x += 1.2f; sprite.setScale(-3.0f, 3.0f); }

                else { pos_x -= 1.2f; sprite.setScale(3.0f, 3.0f); }
            }
        }
    }
    
    if (animations[current_anim_idx]) {

        animations[current_anim_idx]->update(delta_time);
        animations[current_anim_idx]->apply_to_sprite(sprite);

        if (current_anim_idx == 2 && animations[current_anim_idx]->is_finished()) {
            set_martian_animation(phase == 1 ? 0 : 1);
        }

    }

    Character::update(delta_time);
}

