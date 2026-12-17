#include "Dungeon.hpp"
#include <iostream>
#include <stdexcept>

int main()
{
    try 
    {
        Point end = { 8, 8};
        Dungeon dungeon(end);
        dungeon.print();
        for (std::size_t i = 0; i < 100; ++i) 
        {
            std::size_t row = i / dungeon.width();
            std::size_t col = i % dungeon.width();
            Terrain temp = dungeon.current_terrain({row, col});
            std::cout << "Point: {" << row << ", " << col << "} | Current Terrain: " << static_cast<char>(temp) << "\n"; 
        }
    } 
    catch (const std::runtime_error& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
