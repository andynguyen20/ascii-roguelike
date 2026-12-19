#include "Game.hpp"
#include "Entity.hpp"

#include <iostream>
#include <stdexcept>

int main()
{
    try 
    {
        Game game;
        game.add_enemy(EntityType::Goblin, Point{1, 8});
        game.start_game();
    } 
    catch (const std::runtime_error& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
