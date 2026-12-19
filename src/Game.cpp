#include "Game.hpp"
#include "Player.hpp"
#include "Entity.hpp"
#include "Goblin.hpp"

#include <iostream>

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

void Game::player_move(char move)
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
    Point next_position = player_current_position.check_move(direction);
    movable = dungeon_.is_walkable(next_position);
    if (movable)
        player_.move(next_position);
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

void Game::add_enemy(EntityType entity_type, Point position)
{
    switch (entity_type)
    {
        case EntityType::Goblin:
        {
            Goblin goblin{position};
            break;
        }
        default:
            break;
    }
}

bool Game::enemy_square(Point position)
{
    for (const auto& enemy : enemies_)
    {
    }
    return true;
}