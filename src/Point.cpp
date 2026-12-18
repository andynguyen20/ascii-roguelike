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

void Point::up()
{
    row_--;
}

void Point::down()
{
    row_++;
}

void Point::left()
{
    col_--;
}

void Point::right()
{
    col_++;
}

Point Point::check_up()
{
    return Point{row_ - 1, col_};
}

Point Point::check_down()
{
    return Point{row_ + 1, col_};
}

Point Point::check_left()
{
    return Point{row_, col_ - 1};
}

Point Point::check_right()
{
    return Point{row_, col_ + 1};
}