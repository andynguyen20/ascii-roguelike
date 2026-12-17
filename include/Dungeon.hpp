#pragma once
#include <array>
#include <cstddef>

enum class Terrain : char {
    Wall = '#',
    Floor = '.',
    Exit = 'E',
};

struct Point 
{
    std::size_t row_;
    std::size_t col_;
    Point(std::size_t row, std::size_t col);
};

class Dungeon 
{
private:
    static constexpr std::size_t width_ = 10;
    static constexpr std::size_t height_ = 10;
    std::array<Terrain, width_ * height_> grid_ {};
    Point exit_;
public:
    Dungeon(Point exit);
    void print() const;
    void create_floors();
    void create_walls();
    void create_exit();
    void add_exit_point();
    void add_inner_walls(); // Hardcoded for now, add fair randomization in the future
    bool within_bounds(Point coordinate) const;
    std::size_t width() const { return width_; }; 
    std::size_t height() const {return height_; };
    Terrain current_terrain(Point coordinate) const;
    bool is_walkable(Point coordinate) const;
};