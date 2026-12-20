#include "Archer.hpp"
#include "Enemy.hpp"
#include "Point.hpp"


Archer::Archer(const Point& position)
    : Enemy{
        position,
        EntityType::Archer,
        ARCHER_MAX_HEALTH,
        ARCHER_ATTACK_DAMAGE,
        ARCHER_ATTACK_RANGE
    }
{
}



