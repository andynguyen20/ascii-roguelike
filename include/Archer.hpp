#pragma once

#include "Enemy.hpp"
#include "Point.hpp"

#include <vector>

constexpr int ARCHER_MAX_HEALTH = 2;
constexpr int ARCHER_ATTACK_DAMAGE = 1;
constexpr int ARCHER_ATTACK_RANGE = 3;

class Archer : public Enemy
{
private:
public:
    Archer(const Point& position);
};