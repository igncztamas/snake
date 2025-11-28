#include "coord.h"


Coord::Coord(int px, int py) : x(px), y(py) {}

Coord::Coord() : x(-1), y(-1) {}

Coord Coord::operator+(Dir dir) const
{
    Coord r = Coord(x,y);
    switch (dir)
    {
    case Dir::up:
        r.y--;
        break;
    case Dir::down:
        r.y++;
        break;
    case Dir::right:
        r.x++;
        break;
    case Dir::left:
        r.x--;
        break;
    default:
        break;
    }
    return r;
}

Coord Coord::operator-(Dir dir) const
{
    Coord r = Coord(x,y);
    switch (dir)
    {
    case Dir::up:
        r.y++;
        break;
    case Dir::down:
        r.y--;
        break;
    case Dir::right:
        r.x--;
        break;
    case Dir::left:
        r.x++;
        break;
    default:
        break;
    }
    return r;
}