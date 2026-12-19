#include "Entity.hpp"

Entity::Entity(
    const Point& position,
    EntityType entity_type,
    int current_health,
    int attack_damage,
    int attack_range)
    : position_{position}, 
      entity_type_{entity_type}, 
      current_health_{current_health},
      attack_damage_{attack_damage}, 
      attack_range_{attack_range}
{
}

void Entity::move(const Point& next_position)
{
    position_ = next_position;
}

