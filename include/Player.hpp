#pragma once

#include "Point.hpp"

constexpr int PLAYER_MAX_HEALTH = 10;
constexpr int PLAYER_ATTACK_DAMAGE = 2;
constexpr int PLAYER_ATTACK_RANGE = 1;

enum class Entity : char
{
    Player = '@'
};

class Player 
{
private:
    Point position_ {1, 1}; // top left square
    Entity entity_ = Entity::Player;
    int attack_damage_ = PLAYER_ATTACK_DAMAGE;
    int attack_range_ = PLAYER_ATTACK_RANGE;
    int current_health_ = PLAYER_MAX_HEALTH;
public:
    Player();
    Point position();
    Entity entity();
};