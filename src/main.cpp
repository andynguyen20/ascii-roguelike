#include "Dungeon.hpp"
#include <iostream>
#include <stdexcept>

int main()
{
    try 
    {
        Point end = {'E', 8, 8};
        Dungeon dungeon(end);
        dungeon.print();
    } 
    catch (const std::runtime_error& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
