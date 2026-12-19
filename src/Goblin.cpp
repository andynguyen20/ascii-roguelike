#include "Goblin.hpp"
#include "Enemy.hpp"
#include "Point.hpp"

#include <cmath>
#include <iostream>

Goblin::Goblin(const Point& position)
    : Enemy{
        position,
        EntityType::Goblin,
        GOBLIN_MAX_HEALTH,
        GOBLIN_ATTACK_DAMAGE,
        GOBLIN_ATTACK_RANGE
    }
{
}

Point Goblin::choose_move(
    const Point& player_position,
    const std::vector<Point>& valid_positions
) const
{
    const int player_row = player_position.row();
    const int player_col = player_position.col();
    int goblin_row = position().row();
    int goblin_col = position().col();
    auto distance_to_player = [
        player_row, 
        player_col
    ] (int goblin_row, int goblin_col) -> int {
        return (std::abs(goblin_col - player_col) + std::abs(goblin_row - player_row));
    };
    int greedy_movement = distance_to_player(goblin_row, goblin_col);
    Point greedy_point = position();
    for (const auto& positions : valid_positions)
    {
        goblin_col = positions.col();
        auto temp = distance_to_player(positions.row(), positions.col());
        std::cout << temp << '\n';
        std::cout << positions.row() << ", " << positions.col() << '\n';
        if (temp < greedy_movement)
            greedy_point = positions;
    }
    std::cout << greedy_movement << '\n';
    std::cout << greedy_point.row() << ", " << greedy_point.col() << '\n';
    return greedy_point;
}

