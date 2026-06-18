#pragma once
#include "../base/Enemy.h"
#include "../../combat/projectiles/Projectile.h"
#include <SFML/Graphics.hpp>
using namespace sf;

class Boss : public Enemy
{
public:
    Boss();
    Boss(int);
    ~Boss();

    virtual void update(float delta_time) override; // overrides base update for boss specific ai and movement
    virtual void draw(RenderWindow& window) override; // overrides draw to render boss sprite and health bar
    virtual void take_damage(int amount, bool is_explosive = false) override; // handles damage reduction and phase transitions

    //  HP interface used by all three phase bosses
    // methods for managing boss health pool
    void set_hp(int value); // sets current health to specified value
    void set_max_hp(int value); // sets maximum health capacity for scaling
    void set_hp_direct(int value);   //  used by UltimateBoss to sync HP
    // directly modifies health without triggers
    int get_hp() const; // returns current health points for game logic checks
    int get_max_hp() const; // returns maximum health points for hud display calculations

    //  target interface Game sets player position each frame // methods for tracking player position
    void set_target(float x, float y); // stores player coordinates for aiming attacks
    float get_target_x() const; // returns stored player x coordinate
    float get_target_y() const; // returns stored player y coordinate
    bool has_target() const; // checks if valid player target has been set

    //  projectile queue boss adds projectiles, Game drains them // methods for managing attack output
    void  queue_projectile(Projectile* p); // adds new projectile to internal queue for game loop retrieval
    Projectile* pop_new_projectile(); // removes and returns next projectile from queue for spawning

    //  phase management // methods for handling multi-stage boss fights
    virtual bool has_fully_retreated() const { return false; } // checks if boss has completed retreat animation for phase change


private:
    int hp;
    int max_hp;

    float target_x;
    float target_y;
    bool target_set;

    static const int PROJ_QUEUE_SIZE = 8; // maximum number of projectiles that can be queued per frame
    Projectile* proj_queue[PROJ_QUEUE_SIZE]; // array of projectile pointers for pending attacks
    int  proj_count; // current number of projectiles in the queue


    //  health bar drawn by Boss::draw()
    Texture bar_bg_texture;
    Sprite bar_bg_sprite;
    Texture bar_fg_texture;
    Sprite bar_fg_sprite;

    void draw_health_bar(RenderWindow& window); // helper function to render health bar above boss sprite
};