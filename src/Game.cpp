#include "Game.hpp"
#include "Player.hpp"
#include "Entity.hpp"
#include "Goblin.hpp"
#include "Dungeon.hpp"

#include <iostream>
#include <stdexcept>
#include <vector>
#include <array>

Game::Game()
    : dungeon_{}, player_{}
{
    
}

void Game::print_game() const
{
    for (std::size_t position = 0; position < dungeon_.width() * dungeon_.height(); ++position) 
    {
        int row = position / dungeon_.width();
        int col = position % dungeon_.width();
        Point temp {row, col};
        if (col == 0) 
        {
            std::cout << '\n';
        }
        if (temp == player_.position())
            std::cout << static_cast<char>(player_.entity_type()) << ' ';
        else if (Entity* enemy = enemy_square(temp))
            std::cout << static_cast<char>(enemy->entity_type()) << ' ';
        else if (temp == dungeon_.exit())
            std::cout << static_cast<char>(Terrain::Exit) << ' ';
        else
        {
        auto terrain = static_cast<char>(dungeon_.current_terrain({row, col}));
        std::cout << terrain << ' ';
        }
    }
    std::cout << "\n\n";
    std::cout << "Health: " << player_.current_health() << '/' << PLAYER_MAX_HEALTH << '\n';
    std::cout << "Enter action (W/A/S/D): ";
}

void Game::player_move(const char move)
{
    if (move != 'w' && move != 'a' && move != 's' && move != 'd')
        throw std::runtime_error{"Invalid move"};  
    bool movable = false;
    Point player_current_position = player_.position();
    Direction direction = Direction::None;
    switch (move) 
    {
        case 'w':
            direction = Direction::Up;
            break;
        case 'a':
            direction = Direction::Left;
            break;
        case 's':
            direction = Direction::Down;
            break;
        case 'd':   
            direction = Direction::Right;
            break;
        default: 
            break;
    }
    auto next_point = player_current_position.next_position(direction);
    movable = can_move_to(next_point);
    if (movable)
    {
        player_.move(next_point);
        for (const auto& enemy : enemies_)
        {
            std::vector<Point> enemy_valid_neighbours = valid_neighbours(enemy->position());
            Point enemy_next_point = enemy->choose_move(
                player_current_position, 
                enemy_valid_neighbours
            );
            enemy->move(enemy_next_point);
            
        }
    }
}

void Game::start_game()
{
    while (true)
    {
        print_game();
        char input_move;
        if (!(std::cin >> input_move))
        {
            std::cout << "Input failure\n";
            return;
        }
        if (input_move == 'q')
        {
            std::cout << "You quit\n";
            return;
        }
        if (input_move != 'w' && input_move != 'a' && input_move != 's' && input_move != 'd')
        {
            std::cout << "Invalid move | W A S D\n";
            continue;
        }
        player_move(input_move);
        if (player_.position() == dungeon_.exit())
        {
            print_game();
            std::cout << "You win!!!\n";
            break;
        }
    }
}

void Game::add_enemy(const EntityType entity_type, const Point& position)
{
    if (!can_move_to(position)
        || position == player_.position())
        throw std::runtime_error{"Not a valid square to place an enemy"};
    switch (entity_type)
    {
        case EntityType::Goblin:
        {
            std::unique_ptr<Goblin> goblin = std::make_unique<Goblin>(position);
            enemies_.push_back(std::move(goblin));
            break;
        }
        default:
            break;
    }
}

Entity* Game::enemy_square(const Point& position) const
{
    for (const auto& enemy : enemies_)
    {
        if (enemy.get()->position() == position)
            return enemy.get();
    }
    return nullptr;
}

bool Game::player_square(const Point& position) const
{
    return (position == player_.position());
}

bool Game::can_move_to(const Point& position) const
{
    if (dungeon_.is_walkable(position) &&
        !enemy_square(position) &&
        !player_square(position))
        return true;
    return false;
}

std::vector<Point> Game::valid_neighbours(const Point& position)
{
    // Entities can only move adjacent to the square they're on
    // so Up, Down, Left, and Right 
    std::array<Point, 4> unvalidated_neighbours {
        position.next_position(Direction::Up),
        position.next_position(Direction::Down),
        position.next_position(Direction::Left),
        position.next_position(Direction::Right)
    };
    std::vector<Point> neighbours;

    for (auto& neighbour : unvalidated_neighbours)
    {
        if (can_move_to(neighbour))
        {
            neighbours.push_back(neighbour);
        }
    }
    return neighbours;
}
