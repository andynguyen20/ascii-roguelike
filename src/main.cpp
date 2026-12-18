#include "Game.hpp"
#include <iostream>
#include <stdexcept>

int main()
{
    try 
    {
        Game game;
        game.print_game();
    } 
    catch (const std::runtime_error& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
