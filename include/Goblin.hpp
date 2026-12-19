#pragma once

#include "Entity.hpp"

constexpr int GOBLIN_MAX_HEALTH = 4;
constexpr int GOBLIN_ATTACK_DAMAGE = 1;
constexpr int GOBLIN_ATTACK_RANGE = 1;

class Goblin : public Entity
{
private:
public:
    Goblin(Point position);
};