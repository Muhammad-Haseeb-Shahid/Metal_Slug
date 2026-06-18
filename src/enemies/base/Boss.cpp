#include "../../include/enemies/base/Boss.h"

Boss::Boss()
{
    hp = 1;
    max_hp = 1;

    target_x = 0.0f;
    target_y = 0.0f;
    target_set = false;

    proj_count = 0;
    for (int i = 0; i < PROJ_QUEUE_SIZE; i++)
    {
        proj_queue[i] = nullptr;
    }

    // Load UI textures once
    bar_bg_texture.loadFromFile("resources/ui/bar_bg.png");
    bar_fg_texture.loadFromFile("resources/ui/bar_fg.png");
    bar_bg_sprite.setTexture(bar_bg_texture);
    bar_fg_sprite.setTexture(bar_fg_texture);
}

Boss::Boss(int hp)
{
    this->hp = hp;
    max_hp = hp;

    target_x = 0.0f;
    target_y = 0.0f;
    target_set = false;

    proj_count = 0;
    for (int i = 0; i < PROJ_QUEUE_SIZE; i++)
    {
        proj_queue[i] = nullptr;
    }

    // Load UI textures once
    bar_bg_texture.loadFromFile("resources/ui/bar_bg.png");
    bar_fg_texture.loadFromFile("resources/ui/bar_fg.png");
    bar_bg_sprite.setTexture(bar_bg_texture);
    bar_fg_sprite.setTexture(bar_fg_texture);
}

Boss::~Boss()
{
    //  drain any projectiles not yet popped by Game
    for (int i = 0; i < proj_count; i++)
    {
        if (proj_queue[i] != nullptr)
        {
            delete proj_queue[i];
            proj_queue[i] = nullptr;
        }
    }
    proj_count = 0;
}


//  CORE LOOP


void Boss::update(float delta_time)
{
    //  base Enemy handles gravity, velocity, and on ground snapping
    Enemy::update(delta_time);
}

void Boss::draw(sf::RenderWindow& window)
{
    //  subclasses draw their sprite first, then call Boss::draw() for the bar
    draw_health_bar(window);
}

void Boss::take_damage(int amount, bool is_explosive)
{
    hp -= amount;
    if (hp < 0) hp = 0;
    if (hp == 0) set_alive(false);
}


//  HP


void Boss::set_hp(int value)
{
    hp = value;
    if (hp < 0) hp = 0;
}

void Boss::set_max_hp(int value)
{
    max_hp = value;
    if (max_hp < 1) max_hp = 1;
}

void Boss::set_hp_direct(int value)
{
    //  used by UltimateBoss to keep the shared total in sync
    hp = value;
    if (hp < 0) hp = 0;
    if (hp == 0) set_alive(false);
}

int Boss::get_hp()     const { return hp; }
int Boss::get_max_hp() const { return max_hp; }


//  TARGET


void Boss::set_target(float x, float y)
{
    target_x = x;
    target_y = y;
    target_set = true;
}

float Boss::get_target_x() const { return target_x; }
float Boss::get_target_y() const { return target_y; }
bool  Boss::has_target()   const { return target_set; }


//  PROJECTILE QUEUE


void Boss::queue_projectile(Projectile* p)
{
    if (p == nullptr)             return;
    if (proj_count >= PROJ_QUEUE_SIZE) { delete p; return; }

    proj_queue[proj_count] = p;
    proj_count++;
}

Projectile* Boss::pop_new_projectile()
{
    if (proj_count <= 0) return nullptr;

    //  pull from the front and shift the array down
    Projectile* out = proj_queue[0];
    for (int i = 0; i < proj_count - 1; i++)
    {
        proj_queue[i] = proj_queue[i + 1];
    }
    proj_queue[proj_count - 1] = nullptr;
    proj_count--;

    return out;
}

void Boss::draw_health_bar(sf::RenderWindow& window)
{
    if (max_hp <= 0) return;

    //  bar dimensions in screen pixels
    float bar_width = 400.0f;
    float bar_height = 20.0f;
    float bar_x = get_x() - bar_width / 2.0f;
    float bar_y = get_y() - 80.0f;   //  float above the boss sprite

    //  background bar
    if (bar_bg_texture.getSize().x > 0)
    {
        bar_bg_sprite.setScale(bar_width / bar_bg_texture.getSize().x, bar_height / bar_bg_texture.getSize().y);
        bar_bg_sprite.setPosition(bar_x, bar_y);
        window.draw(bar_bg_sprite);
    }

    //  foreground bar scaled to current HP ratio
    float ratio = (float)hp / (float)max_hp;
    float fg_width = bar_width * ratio;

    if (fg_width > 0.0f && bar_fg_texture.getSize().x > 0)
    {
        bar_fg_sprite.setScale(fg_width / bar_fg_texture.getSize().x, bar_height / bar_fg_texture.getSize().y);
        bar_fg_sprite.setPosition(bar_x, bar_y);
        window.draw(bar_fg_sprite);
    }
}