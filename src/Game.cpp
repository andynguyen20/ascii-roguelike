#include "Game.hpp"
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
            std::cout << static_cast<char>(player_.entity()) << ' ';
        else if (temp == dungeon_.exit())
            std::cout << static_cast<char>(Terrain::Exit) << ' ';
        else
        {
        auto terrain = static_cast<char>(dungeon_.current_terrain({row, col}));
        std::cout << terrain << ' ';
        }
    }
}