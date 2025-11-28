#include <cstddef>


#include "game_state.h"

#include "coord.h"


Tile::Tile(Coord loc) : pos(loc) {}

Coord Tile::getPos()
{
    return pos;
}

void Tile::setPos(Coord p)
{
    pos = p;
}

TileType Tile::getType() const
{
    return TileType::empty;
}

bool Tile::update(GameState& state) const
{
    return true;
}

Wall::Wall(Coord loc) : Tile(loc) {}

bool Wall::update(GameState& state) const
{
    return false;
}

TileType Wall::getType() const
{
    return TileType::wall;
}