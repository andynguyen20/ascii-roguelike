#pragma once

#include "Entity.hpp"

constexpr int PLAYER_MAX_HEALTH = 8;
constexpr int PLAYER_ATTACK_DAMAGE = 2;
constexpr int PLAYER_ATTACK_RANGE = 1;

class Player : public Entity
{
private:
public: 
    Player();
};