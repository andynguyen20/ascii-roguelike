#pragma once

#include <cmath>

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
    Point next_position(Direction direction) const;
    int row() const {return row_; };
    int col() const {return col_; };
};

int manhattan_distance(const Point& attacker, const Point& target);