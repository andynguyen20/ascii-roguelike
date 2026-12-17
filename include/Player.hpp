#pragma once

#include "Dungeon.hpp"

enum class Entity : char
{
    Player = '@'
};

class Player 
{
private:
    Point position;
    Entity entity = Entity::Player;
    int maximum_hp = 8;
    int attack_damage = 2;
    int attack_range = 1;
};