#pragma once

#include "Enemy.hpp"
#include "Point.hpp"

#include <vector>

constexpr int GOBLIN_MAX_HEALTH = 4;
constexpr int GOBLIN_ATTACK_DAMAGE = 1;
constexpr int GOBLIN_ATTACK_RANGE = 1;

class Goblin : public Enemy
{
private:
public:
    Goblin(const Point& position);
    Point choose_move(
        const Point& player_position,
        const std::vector<Point>& valid_positions
    ) const override;
};