#include "Dungeon.hpp"
#include <iostream>
#include <cstddef>
#include <stdexcept>

Point::Point(char value, std::size_t row, std::size_t col)
    : value_{value}, row_{row}, col_{col}
{

}

Dungeon::Dungeon(Point end)
    : grid_{}, end_{end}
{
    // Make this more robust in the future so actual rows and columns can be passed
    // into end instead of manual indices starting from 0 
    if (end.col_ < 0 || end.col_ >= width_)
        throw std::runtime_error{"End point column out of range"};
    if (end.row_ < 0 || end.col_ >= height_)
        throw std::runtime_error{"End point row out of range"};
    create_floors();
    create_walls();
    add_end_point();
    add_inner_walls();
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

void Dungeon::add_end_point()
{
    std::size_t index = (end_.row_ * height_) + end_.col_;
    grid_[index] = end_.value_;
}


void Dungeon::add_inner_walls()
// Inner walls are currently hardcoded to work with a rough copy of the 
// Dungeon. Fair randomization will be implemented in the future once a 
// tested version of the game is playable 
{
// use a vector of points and traverse through and add it to the grid
    std::size_t index = 0;
    Point wall1 = {'#', 2, 4};
    index = (wall1.row_ * height_) + wall1.col_;
    grid_[index] = wall1.value_;
    Point wall2 = {'#', 2, 5};
    index = (wall2.row_ * height_) + wall2.col_;
    grid_[index] = wall2.value_;
    Point wall3 = {'#', 4, 6};
    index = (wall3.row_ * height_) + wall3.col_;
    grid_[index] = wall3.value_;
    Point wall4 = {'#', 5, 6};
    index = (wall4.row_ * height_) + wall4.col_;
    grid_[index] = wall4.value_;
    Point wall5 = {'#', 7, 2};
    index = (wall5.row_ * height_) + wall5.col_;
    grid_[index] = wall5.value_;
    Point wall6 = {'#', 7, 3};
    index = (wall6.row_ * height_) + wall6.col_;
    grid_[index] = wall6.value_;
}