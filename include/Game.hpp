#pragma once

#include "Dungeon.hpp"
#include "Entity.hpp"
#include "Player.hpp"

#include <vector>
#include <memory>

class Game
{
private:
    Dungeon dungeon_;
    Player player_;
    std::vector<std::unique_ptr<Entity>> enemies_;
public:
    Game();
    void print_game() const;
    void player_move(char move);
    void start_game();
    void add_enemy(EntityType entity_type, Point position);
    bool enemy_square(Point position);
};