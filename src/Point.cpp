#include "Point.hpp"

Point::Point(std::size_t row, std::size_t col)
    : row_{row}, col_{col}
{

}

bool Point::operator==(const Point& a) const
{
    if (row_ == a.row_ && col_ == a.col_)
        return true;
    return false;
}