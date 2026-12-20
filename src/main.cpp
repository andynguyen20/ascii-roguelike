#include "Game.hpp"
#include "Entity.hpp"

#include <iostream>
#include <stdexcept>

int main()
{
    try 
    {
        Game game;
        game.add_enemy(EntityType::Goblin, Point{1, 8}); // adds a goblin to the top right
        game.add_enemy(EntityType::Goblin, Point{8,1});
        game.add_enemy(EntityType::Goblin, Point{7,7});
        game.start_game();
    } 
    catch (const std::runtime_error& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
