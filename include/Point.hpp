#pragma once

#include <cstddef>

struct Point 
{
    std::size_t row_;
    std::size_t col_;
    Point(std::size_t row, std::size_t col);
    bool operator==(const Point& a) const;
    void up();
    void down();
    void left();
    void right();
    Point check_up();
    Point check_down();
    Point check_left();
    Point check_right();
};