#include "Enemy.hpp"

Enemy::Enemy(
    const Point& position,
    EntityType entity_type,
    int max_health,
    int attack_damage,
    int attack_range
)
    : Entity(
        position,
        entity_type,
        max_health,
        attack_damage,
        attack_range
    )
{
}


Point Enemy::choose_move(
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

void Enemy::set_identity(int identity)
{
    identity_ = identity;
}