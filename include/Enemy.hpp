#pragma once

#include "Entity.hpp"
#include "Point.hpp"

#include <vector>

class Enemy : public Entity
{
private:
public:
    Enemy(
        const Point& position,
        EntityType entity_type,
        int current_health,
        int attack_damage,
        int attack_range
    );
    virtual Point choose_move(
        const Point& player_position,
        const std::vector<Point>& valid_positions
    ) const = 0;
};