#pragma once
#include "Enemy.h"
#include "../../combat/projectiles/Projectile.h"
#include <SFML/Graphics.hpp>

class EnemyManager
{
private:
    Enemy** enemies;
    int enemy_count;
    int enemy_capacity;

    Projectile** projectiles;
    int projectile_count;
    int projectile_capacity;

    void resize_enemies();
    void resize_projectiles();

public:
    EnemyManager();
    ~EnemyManager();

    void add_enemy(Enemy* enemy);
    void add_projectile(Projectile* proj);

    void update(float delta_time, float player_x, float player_y);
    void render(sf::RenderWindow& window);

    void handle_collisions(class Level& level, class Player& player);
    
    void clear_dead_enemies();
};
