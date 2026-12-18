#pragma once

#include <cstddef>

struct Point 
{
    std::size_t row_;
    std::size_t col_;
    Point(std::size_t row, std::size_t col);
    bool operator==(const Point& a) const;
};