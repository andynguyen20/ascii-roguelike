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
            bool temp = dungeon.within_bounds({row, col});
            std::cout << "Point: {" << row << ", " << col << "} | Within bounds: " << (temp ? "Yes" : "No") << "\n"; 
        }
    } 
    catch (const std::runtime_error& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
