#include "../../../include/enemies/base/EnemyManager.h"
#include "../../../include/enemies/infantry/ShieldedSoldier.h"
#include "../../../include/enemies/infantry/MummyWarrior.h"
#include "../../../include/enemies/infantry/Zombie.h"
#include "../../../include/characters/player/Player.h"
#include "../../../include/world/level/Level.h"
#include "../../../include/combat/projectiles/Rocket.h"
#include "../../../include/combat/projectiles/Grenade.h"
#include <cmath>

EnemyManager::EnemyManager()
{
    enemy_capacity = 10;
    enemy_count = 0;
    enemies = new Enemy*[enemy_capacity];

    projectile_capacity = 20;
    projectile_count = 0;
    projectiles = new Projectile*[projectile_capacity];
}

EnemyManager::~EnemyManager()
{
    for (int i = 0; i < enemy_count; i++) if (enemies[i]) delete enemies[i];
    delete[] enemies;

    for (int i = 0; i < projectile_count; i++) if (projectiles[i]) delete projectiles[i];
    delete[] projectiles;
}

void EnemyManager::resize_enemies()
{
    int new_cap = enemy_capacity * 2;
    if (new_cap < 1) new_cap = 10;
    
    Enemy** new_arr = new Enemy*[new_cap];
    for (int i = 0; i < new_cap; i++)
    {
        new_arr[i] = (i < enemy_count) ? enemies[i] : nullptr;
    }
    
    delete[] enemies;
    enemies = new_arr;
    enemy_capacity = new_cap;
}

void EnemyManager::resize_projectiles()
{
    int new_cap = projectile_capacity * 2;
    if (new_cap < 1) new_cap = 10;
    
    Projectile** new_arr = new Projectile*[new_cap];
    for (int i = 0; i < new_cap; i++)
    {
        new_arr[i] = (i < projectile_count) ? projectiles[i] : nullptr;
    }
    
    delete[] projectiles;
    projectiles = new_arr;
    projectile_capacity = new_cap;
}

void EnemyManager::add_enemy(Enemy* enemy)
{
    if (enemy_count >= enemy_capacity) resize_enemies();
    
    if (enemy_count < enemy_capacity)
    {
        enemies[enemy_count++] = enemy;
    }
}

void EnemyManager::add_projectile(Projectile* proj)
{
    if (projectile_count >= projectile_capacity) resize_projectiles();
    
    if (projectile_count < projectile_capacity)
    {
        projectiles[projectile_count++] = proj;
    }
}

void EnemyManager::update(float delta_time, float player_x, float player_y)
{
    for (int i = 0; i < enemy_count; i++)
    {
        if (enemies[i] && enemies[i]->is_alive_state())
        {
            enemies[i]->set_target(player_x, player_y);
            enemies[i]->update(delta_time);

            Projectile* new_p = enemies[i]->pop_new_projectile();
            if (new_p) add_projectile(new_p);
        }
    }

    for (int i = 0; i < projectile_count; i++)
    {
        if (projectiles[i] && projectiles[i]->get_is_active())
        {
            projectiles[i]->update(delta_time);
        }
    }
}

void EnemyManager::render(sf::RenderWindow& window)
{
    for (int i = 0; i < enemy_count; i++)
    {
        if (enemies[i] && enemies[i]->is_alive_state()) enemies[i]->draw(window);
    }

    for (int i = 0; i < projectile_count; i++)
    {
        if (projectiles[i] && projectiles[i]->get_is_active()) projectiles[i]->draw(window);
    }
}

void EnemyManager::handle_collisions(Level& level, Player& player)
{
    MyRect player_bounds = player.get_bounds();

    for (int i = 0; i < projectile_count; i++)
    {
        if (!projectiles[i] || !projectiles[i]->get_is_active()) continue;
        
        MyRect proj_bounds = projectiles[i]->get_bounds();

        // projectile vs player
        if (proj_bounds.intersects(player_bounds))
        {
            // player.take_damage(projectiles[i]->get_damage());
            projectiles[i]->deactivate();
            continue;
        }
        
        // Projectile vs Terrain
        // Check center or corners for collision with tiles
        float px = proj_bounds.left + proj_bounds.width / 2.0f;
        float py = proj_bounds.top + proj_bounds.height / 2.0f;
        
        if (level.is_solid_at_pixel(px, py)) 
        {
            // Explosion logic for Rockets and Grenades
            if (projectiles[i]->is_explosive())
            {
                // explosion radius damage
                float radius = 100.0f;
                float dx = px - player.get_x();
                float dy = py - player.get_y();
                float dist_to_player = (float)sqrt(dx * dx + dy * dy);
                if (dist_to_player < radius)
                {
                    // player.take_damage(2);
                }
            }
            
            projectiles[i]->deactivate();
        }
    }

    // Enemy vs Player (Collisions and Transformations)
    for (int i = 0; i < enemy_count; i++)
    {
        if (!enemies[i] || !enemies[i]->is_alive_state()) continue;
        
        if (enemies[i]->get_bounds().intersects(player_bounds))
        {
            //  collision response (mummy/zombie transform, etc.)
            enemies[i]->on_player_collision(player);
        }
        
        float ex = enemies[i]->get_x();
        float ey = enemies[i]->get_y();
        
        // Check feet for grounding
        if (level.is_solid_at_pixel(ex, ey + 64.0f)) // 64 is typical height
        {
            enemies[i]->set_on_ground(true);
        }
        else
        {
            enemies[i]->set_on_ground(false);
        }
    }
}

void EnemyManager::clear_dead_enemies()
{
    // Implementation for removing inactive objects from the arrays to free memory
    for (int i = 0; i < enemy_count; )
    {
        if (enemies[i] && !enemies[i]->is_alive_state())
        {
            delete enemies[i];
            enemies[i] = enemies[--enemy_count];
        }
        else i++;
    }

    for (int i = 0; i < projectile_count; )
    {
        if (projectiles[i] && !projectiles[i]->get_is_active())
        {
            delete projectiles[i];
            projectiles[i] = projectiles[--projectile_count];
        }
        else i++;
    }
}
