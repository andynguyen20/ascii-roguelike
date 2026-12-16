#include "Dungeon.hpp"
#include <stdexcept>

int main()
{
    Point end = {8, 8};
    Dungeon dungeon(end);
    dungeon.print();
}
