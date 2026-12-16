#pragma once
#include <array>
#include <cstddef>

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
    std::array<char, width_ * height_> grid_ {};
    Point end_;
public:
    Dungeon(Point end);
    void print();
    void create_floors();
    void create_walls();
    void create_end();
};