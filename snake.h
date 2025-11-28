#ifndef snakeh
#define snakeh



#include "coord.h"
#include "tile.h"


class Snake : public Tile
{
 protected:
   // erre "néz" ez a kígyó elem
   Dir dir;
   // a láncolt lista köv. eleme
   Snake* next;

 public:
    //default: jobbra tartó, lista utolsó eleme
    Snake(Coord loc, Dir pdir = Dir::right, Snake* nxt = NULL);
    bool update(GameState& state) const;
    // új kígyó elem azon a koordinátán ahonnan ez az elem jött volna ha épp mozgott
    Snake* grow(GameState& state);
    virtual TileType getType() const;
    // mozog és továbbítja a mozgás parancsát (és az új irányt (input)) a lista köv. elemének
    virtual void move(GameState& state, Dir d);
    // a kígyók felszabadításáért a 'Map' fog felelni
    virtual ~Snake() {}
};

class SnakeHead : public Snake
{
    bool dead;

 public:
    //default: jobbra tartó, lista utolsó eleme
    SnakeHead(Coord loc, Dir pdir = Dir::right, Snake* nxt = NULL);
    TileType getType() const;
    // meghívja a kígyó által újonnan elfoglalt tile frissítését (és nem adja tovább a mozgás parancsát)
    void move(GameState& state, Dir d);
};

#endif