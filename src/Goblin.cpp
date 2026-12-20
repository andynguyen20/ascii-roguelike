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
    int greedy_movement = manhattan_distance(position(), player_position);
    Point greedy_point = position();
    for (const auto& positions : valid_positions)
    {
        auto temp = manhattan_distance(positions, player_position);
        if (temp < greedy_movement)
        {
            greedy_movement = temp;
            greedy_point = positions;
        }
    }
    return greedy_point;
}

