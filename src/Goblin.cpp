#include "Goblin.hpp"
#include "Entity.hpp"

Goblin::Goblin(Point position)
    : Entity{
        position,
        EntityType::Goblin,
        GOBLIN_MAX_HEALTH,
        GOBLIN_ATTACK_DAMAGE,
        GOBLIN_ATTACK_RANGE
    }
{
}

