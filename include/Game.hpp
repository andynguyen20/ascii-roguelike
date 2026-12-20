#pragma once

#include "Dungeon.hpp"
#include "Entity.hpp"
#include "Player.hpp"
#include "Enemy.hpp"
#include "Point.hpp"

#include <vector>
#include <memory>

constexpr int HEALTH_BAR_WIDTH = 8;

enum class GameState
{
    Running,
    Won,
    Lost
};

enum class TileStatus
{
    Free, 
    OccupiedByPlayer,
    OccupiedByEnemy,
    Blocked
};

class Game
{
private:
    Dungeon dungeon_;
    Player player_;
    std::vector<std::unique_ptr<Enemy>> enemies_;
public:
    Game();
    void print_game();
    GameState player_move(const char move);
    void start_game();
    void add_enemy(const EntityType entity_type, const Point& position);
    Enemy* enemy_square(const Point& position) const;
    bool player_square(const Point& position) const;
    TileStatus get_tile_status(const Point& position) const;
    std::vector<Point> valid_neighbours(const Point& position);
    void enemy_move();
    void remove_dead_enemies();
    void display_player_health() const;
    void display_enemy_health() const;
    void display_all_health() const;
    bool is_within_attack_range(const Entity* attacker) const;
    void set_enemy_identity();
};