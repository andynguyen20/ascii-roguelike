#include "Dungeon.hpp"
#include <iostream>
#include <cstddef>
#include <stdexcept>
#include <vector>

Point::Point(std::size_t row, std::size_t col)
    : row_{row}, col_{col}
{

}

Dungeon::Dungeon(Point exit)
    : grid_{}, exit_{exit}
{
    // Make this more robust in the future so actual rows and columns can be passed
    // into exit instead of manual indices starting from 0 
    if (exit.col_ < 0 || exit.col_ >= width_)
        throw std::runtime_error{"Exit point column out of range"};
    if (exit.row_ < 0 || exit.col_ >= height_)
        throw std::runtime_error{"Exit point row out of range"};
    create_floors();
    create_walls();
    add_exit_point();
    add_inner_walls();
}

void Dungeon::print() const
{
    for (std::size_t i = 0; i < grid_.size(); ++i) 
    {
        if (i % 10 == 0) 
        {
            std::cout << '\n';
        }
        auto terrain = static_cast<char>(grid_[i]);
        std::cout << terrain << ' ';
    }
    std::cout << '\n';
}

void Dungeon::create_floors()
{
    for (auto& x : grid_) 
    {
        x = Terrain::Floor;
    }
}

void Dungeon::create_walls()
{
    for (std::size_t position = 0; position < grid_.size(); ++position)
    {
        std::size_t row = position / width_;
        std::size_t col = position % width_;
        if (row == 0 || row == height_ - 1 || col == 0 || col == width_ - 1)
            grid_[position] = Terrain::Wall;
    }
}

void Dungeon::add_exit_point()
{
    std::size_t index = (exit_.row_ * height_) + exit_.col_;
    grid_[index] = Terrain::Exit;
}


void Dungeon::add_inner_walls()
// Inner walls are currently hardcoded to work with a rough copy of the 
// Dungeon. Fair randomization will be implemented in the future once a 
// tested version of the game is playable 
{
    std::size_t index = 0;
    std::vector<Point> points = 
    {
        { 2, 4}, 
        { 2, 5}, 
        { 4, 6}, 
        { 5, 6},
        { 7, 2},
        { 7, 3}
    };
    for (const Point& point : points) 
    {
        index = (point.row_ * height_) + point.col_;
        grid_[index] = Terrain::Wall;
    }
}

bool Dungeon::within_bounds(Point coordinate) const
{
    std::size_t position = (coordinate.row_ * height_) + coordinate.col_; 
    std::size_t row = position / width_;
    std::size_t col = position % width_;
    if (row <= 0 || row >= height_ - 1 || col <= 0 || col >= width_ - 1)
        return false;
    return true;   
}

Terrain Dungeon::current_terrain(Point coordinate) const
{
    std::size_t position = (coordinate.row_ * height_) + coordinate.col_; 
    Terrain terrain = grid_[position];
    return terrain;
}

bool Dungeon::is_walkable(Point coordinate) const
{
    auto terrain = static_cast<char>(current_terrain(coordinate));
    if (terrain == '#' || !within_bounds(coordinate))
        return false;
    return true;
}