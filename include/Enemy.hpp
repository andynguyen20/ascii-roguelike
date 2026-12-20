#pragma once

#include "Entity.hpp"
#include "Point.hpp"

#include <vector>

class Enemy : public Entity
{
private:
    int identity_;
public:
    Enemy(
        const Point& position,
        EntityType entity_type,
        int max_health,
        int attack_damage,
        int attack_range
    );
    void set_identity(int identity);
    int identity() const {return identity_; };
    // currently Goblin and Archer use the exact same 
    // moving algorithm but when a new enemy is introduced
    // another algorithm may be implemented or the Goblin's and 
    // Archer's moving algorithm may be changed 
    virtual Point choose_move(
        const Point& player_position,
        const std::vector<Point>& valid_positions
    ) const;
};