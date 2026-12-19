#include "Entity.hpp"

Entity::Entity(
    const Point& position,
    EntityType entity_type,
    int attack_damage,
    int attack_range,
    int current_health)
    : position_{position}, 
      entity_type_{entity_type}, 
      attack_damage_{attack_damage}, 
      attack_range_{attack_range}, 
      current_health_{current_health}
{
}

void Entity::move(Point next_position)
{
    position_ = next_position;
}

