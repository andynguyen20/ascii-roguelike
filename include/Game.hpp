#pragma once

#include "Dungeon.hpp"
#include "Player.hpp"

class Game
{
private:
    Dungeon dungeon_;
    Player player_;
public:
    Game();
    void print_game();
    void player_move(char move);
    void start_game();
};