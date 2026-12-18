#pragma once

#include "Point.hpp"

constexpr int PLAYER_MAX_HEALTH = 8;
constexpr int PLAYER_ATTACK_DAMAGE = 2;
constexpr int PLAYER_ATTACK_RANGE = 1;

enum class EntityType : char 
// Eventually have an Entity class that will hold a base class
// Two other mobs will be introduced: Goblin and Archer
// This enum will move into there
{
    Player = '@'
};

class Player 
{
private:
    Point position_ {1, 1}; // top left square by default
    EntityType entity_type_ = EntityType::Player;
    int attack_damage_ = PLAYER_ATTACK_DAMAGE;
    int attack_range_ = PLAYER_ATTACK_RANGE;
    int current_health_ = PLAYER_MAX_HEALTH;
public:
    Player();
    Point position() const;
    EntityType entity_type() const;
    void move_player(Point next_position);
    int current_health() const { return current_health_; }; 
};