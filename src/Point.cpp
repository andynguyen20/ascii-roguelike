#include "Point.hpp"

#include <stdexcept>

Point::Point(int row, int col)
    : row_{row}, col_{col}
{

}

bool Point::operator==(const Point& a) const
{
    if (row_ == a.row_ && col_ == a.col_)
        return true;
    return false;
}

Point Point::next_position(Direction direction) const
{
    switch (direction)
    {
        case Direction::Up:
            return Point{row_ - 1, col_};
        case Direction::Down:
            return Point{row_ + 1, col_};
        case Direction::Left:
            return Point{row_, col_ - 1};
        case Direction::Right:
            return Point{row_, col_ + 1};
        default:
            throw std::runtime_error{"Invalid Direction"};
    }
}

int manhattan_distance(const Point& attacker, const Point& target)
{
    return (std::abs(attacker.col() - target.col()) + 
            std::abs(attacker.row() - target.row()));
}