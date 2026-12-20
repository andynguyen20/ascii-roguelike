#include "Entity.hpp"

Entity::Entity(
    const Point& position,
    EntityType entity_type,
    int max_health,
    int attack_damage,
    int attack_range)
    : position_{position}, 
      entity_type_{entity_type}, 
      max_health_{max_health},
      attack_damage_{attack_damage}, 
      attack_range_{attack_range}
{
    current_health_ = max_health;
}

void Entity::move(const Point& next_position)
{
    position_ = next_position;
}

void Entity::take_damage(int damage)
{
    current_health_ -= damage;
}

bool Entity::is_dead() const
{
    if (current_health_ <= 0) 
        return true;
    return false;
}
