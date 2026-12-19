#pragma once

#include "Point.hpp"

#include <array>
#include <cstddef>


enum class Terrain : char 
{
    Wall = '#',
    Floor = '.',
    Exit = 'E',
};

class Dungeon 
{
private:
    static constexpr std::size_t width_ = 10;
    static constexpr std::size_t height_ = 10;
    std::array<Terrain, width_ * height_> grid_ {};
    Point exit_ {8, 8}; // bottom right square by default
    void create_floors();
    void create_walls();
    void add_exit_point();
    void add_inner_walls(); // Hardcoded for now, add fair randomization in the future
public:
    Dungeon();
    void print() const;
    void create_exit(const Point& exit);
    bool within_bounds(const Point& coordinate) const;
    std::size_t width() const { return width_; }; 
    std::size_t height() const {return height_; };
    Terrain current_terrain(const Point& coordinate) const;
    bool is_walkable(const Point& coordinate) const;
    Point exit() const {return exit_; };
};