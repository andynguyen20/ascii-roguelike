#include "Game.hpp"
#include "Player.hpp"
#include <iostream>

Game::Game()
    : dungeon_{}, player_{}
{
    
}

void Game::print_game()
{
    for (std::size_t position = 0; position < dungeon_.width() * dungeon_.height(); ++position) 
    {
        std::size_t row = position / dungeon_.width();
        std::size_t col = position % dungeon_.width();
        Point temp {row, col};
        if (position % dungeon_.width() == 0) 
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
            movable = dungeon_.is_walkable(player_current_position.check_up());
            break;
        case 'a':
            direction = Direction::Left;
            movable = dungeon_.is_walkable(player_current_position.check_left());
            break;
        case 's':
            direction = Direction::Down;
            movable = dungeon_.is_walkable(player_current_position.check_down());
            break;
        case 'd':   
            direction = Direction::Right;
            movable = dungeon_.is_walkable(player_current_position.check_right());
            break;
        default: 
            break;
    }
    if (movable)
        player_.move_player(direction);
}

void Game::start_game()
{
    while (1)
    {
        print_game();
        char input_move;
        std::cin >> input_move;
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