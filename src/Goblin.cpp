#include "Goblin.hpp"
#include "Enemy.hpp"
#include "Point.hpp"

Goblin::Goblin(const Point& position)
    : Enemy{
        position,
        EntityType::Goblin,
        GOBLIN_MAX_HEALTH,
        GOBLIN_ATTACK_DAMAGE,
        GOBLIN_ATTACK_RANGE
    }
{
}

Point Goblin::choose_move(
    const Point& player_position,
    const std::vector<Point>& valid_positions
) const
{
    return Point{1,2};
}

