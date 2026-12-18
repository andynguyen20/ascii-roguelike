#include "Player.hpp"

Player::Player()
{
    
}

Point Player::position() const
{
    return position_;
}

EntityType Player::entity_type() const
{
    return entity_type_;
}

void Player::move_player(Point next_position)
{
    position_ = next_position;
}
