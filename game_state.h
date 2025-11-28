#ifndef gamestateh
#define gamestateh


#include <ctime>

#include "tile.h"
#include "snake.h"
#include "fruit.h"
#include "random.h"


class Map
{
    //a játék elemei (-nek pointerei) mátrixa
    Tile*** tiles;

 public:
    const Coord size;

    //x és y méret
    Map(int x, int y);
    // get Tile
    Tile* get(Coord loc) const;
    // set Tile
    void set(Coord loc, Tile* tile);
    // minden Tile itt szabadul fel, a kígyó is
    ~Map();
};

class GameState
{
    Map map;
    Snake* snake; // a kígyó utolsó eleme a sorban - a láncolt lista első eleme
    Fruit* fruit; // aktív gyümöcs
    Random rng;
    
 public:
    bool active;
    int currentScore;
    int frameTime; // ms a frissítések között

    // x,y: x és y méret; frameTime: ms idő az állapot frissítések között; seed: random seed
    GameState(int x, int y, int t = 150, int seed = time(0));
    // egy (új) iránnyal mozgatja a kígyót és frissíti a játék állapotát
    void update(Dir dir);
    // random gyümölcs lehelyezése
    void spawnFruit();
    // get Tile
    Tile* getTile(Coord loc) const;
    // pályaméret
    Coord size() const;
    // a map setterét hívja, del: kitörölje-e az ez előtt itt lévő tile-t
    void setTile(Coord loc, Tile* tile, bool del = false);
    // pontszám és játékállapot frissítése egy gyümölcs után
    void score();
};


#endif