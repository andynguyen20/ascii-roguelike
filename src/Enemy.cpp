#include "Enemy.hpp"

Enemy::Enemy(
    const Point& position,
    EntityType entity_type,
    int current_health,
    int attack_damage,
    int attack_range
)
    : Entity(
        position,
        entity_type,
        current_health,
        attack_damage,
        attack_range
    )
{
}
