#pragma once

#include <cstddef>

enum class Direction
{
    Up,
    Down,
    Left, 
    Right,
    None
};

struct Point 
{
    int row_;
    int col_;
    Point(int row, int col);
    bool operator==(const Point& a) const;
    Point check_move(Direction direction) const;
};