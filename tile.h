#ifndef tileh
#define tileh


#include <cstddef>


#include "coord.h"


class GameState;

enum class TileType
{
    wall, snake, fruit0, fruit1, fruit2, fruit3, empty, collision, head
};

class Tile
{
 protected:
    Coord pos; // pozíció
 public:
    Tile() {}
    Tile(Coord loc);
    // get Pos
    Coord getPos();
    // set Pos
    void setPos(Coord p);
    // típus lekérés elsősorban a renderer számára
    virtual TileType getType() const;
    // a megfelelő frissítés lekérése amikor a kígyó (feje) ide ért; return: folytatódik-e a játék
    virtual bool update(GameState& state) const;
    virtual ~Tile() {}
};

class Wall : public Tile
{
 public:
    Wall(Coord loc);
    // játék leállítása
    bool update(GameState& state) const;
    TileType getType() const;
};

#endif