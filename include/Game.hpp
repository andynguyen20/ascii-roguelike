#pragma once

#include "Dungeon.hpp"
#include "Entity.hpp"
#include "Player.hpp"
#include "Enemy.hpp"
#include "Point.hpp"

#include <vector>
#include <memory>

class Game
{
private:
    Dungeon dungeon_;
    Player player_;
    std::vector<std::unique_ptr<Enemy>> enemies_;
public:
    Game();
    void print_game() const;
    void player_move(const char move);
    void start_game();
    void add_enemy(const EntityType entity_type, const Point& position);
    Entity* enemy_square(const Point& position) const;
    bool player_square(const Point& position) const;
    bool can_move_to(const Point& position) const;
    std::vector<Point> valid_neighbours(const Point& position);
};