#ifndef fruith
#define fruith


#include "tile.h"
#include "coord.h"


class Fruit : public Tile
{
 public:
    Fruit() {}
    bool update(GameState& state) const;
    virtual TileType getType() const;
    // return: vége-e a játéknak
    virtual bool effect(GameState& state) const;
};

//gyorsít
class Fruit1 : public Fruit
{
 public:
    Fruit1() {}
    // új effect
    bool effect(GameState& state) const;
    TileType getType() const;
};

//lassít
class Fruit2 : public Fruit
{
 public:
    Fruit2() {}
    bool effect(GameState& state) const;
    TileType getType() const;
};

// "mérgezett" gyümölcs
class Fruit3 : public Fruit
{
 public:
    Fruit3() {}
    // játék leállítása
    bool effect(GameState& state) const;
    TileType getType() const;
};


#endif