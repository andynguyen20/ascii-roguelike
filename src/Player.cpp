#include "Player.hpp"
#include "Entity.hpp"

Player::Player()
    : Entity{
        Point{1,1},
        EntityType::Player,
        PLAYER_MAX_HEALTH,
        PLAYER_ATTACK_DAMAGE,
        PLAYER_ATTACK_RANGE
      }
{
}