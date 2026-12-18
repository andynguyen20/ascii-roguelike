#include "Player.hpp"

Player::Player()
{
    
}

Point Player::position()
{
    return position_;
}

EntityType Player::entity_type()
{
    return entity_type_;
}

void Player::move_player(Direction direction)
{
    switch (direction)
    {
        case Direction::Up:
            position_.up();
            break;
        case Direction::Down:
            position_.down();
            break;
        case Direction::Left:
            position_.left();
            break;
        case Direction::Right:
            position_.right();
            break;
        default:
            break;
    }
}
