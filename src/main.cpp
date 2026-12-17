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
        std::size_t row = -2;
        std::size_t col = -2;
        bool temp = dungeon.is_walkable({row, col});
        std::cout << temp << '\n';
        
        row = 17;
        col = 19;
        temp = dungeon.is_walkable({row, col});
        std::cout << temp << '\n';

        row = end.row_;
        col = end.col_;
        temp = dungeon.is_walkable({row, col});
        std::cout << temp << '\n';
    } 
    catch (const std::runtime_error& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
