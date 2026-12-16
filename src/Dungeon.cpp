#include "Dungeon.hpp"
#include <iostream>
#include <cstddef>
#include <stdexcept>

Point::Point(std::size_t row, std::size_t col)
    : row_(row), col_(col)
{

}

Dungeon::Dungeon(Point end)
    : grid_{}, end_{end}
{
    // Make this more robust in the future so actual rows and columns can be passed
    // instead of manual indices starting from 0
    if (end.col_ < 0 || end.col_ >= width_)
        throw std::runtime_error{"End point column out of range"};
    if (end.row_ < 0 || end.col_ >= height_)
        throw std::runtime_error{"End point row out of range"};
    create_floors();
    create_walls();
}

void Dungeon::print()
{
    for (std::size_t i = 0; i < grid_.size(); ++i) 
    {
        if (i % 10 == 0) 
        {
            std::cout << '\n';
        }
        std::cout << grid_[i] << ' ';
    }
}

void Dungeon::create_floors()
{
    for (auto& x : grid_) 
    {
        x = '.';
    }
}

void Dungeon::create_walls()
{
    for (std::size_t i = 0; i < grid_.size(); ++i)
    {
        std::size_t row = i / width_;
        std::size_t col = i % width_;
        if (row == 0 || row == height_ - 1 || col == 0 || col == width_ - 1)
            grid_[i] = '#';
    }
}
