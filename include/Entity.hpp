#pragma once

#include "Point.hpp"

enum class EntityType : char 
{
    Player = '@',
    Goblin = 'G',
    Archer = 'A'
};

class Entity 
{
private:
    Point position_;
    EntityType entity_type_;
    const int max_health_;
    int attack_damage_;
    int attack_range_;
    int current_health_;
public:
    Entity(
        const Point& position, 
        EntityType entity_type, 
        int max_health,
        int attack_damage,
        int attack_range
    );
    virtual ~Entity() = default;
    Point position() const {return position_; };
    EntityType entity_type() const {return entity_type_; };
    void move(const Point& next_position);
    int current_health() const { return current_health_; };
    int attack_damage() const {return attack_damage_; };
    void take_damage(int damage);
    bool is_dead() const;
    int max_health() const {return max_health_; };
    int attack_range() const {return attack_range_; };
};

