#include <cstdlib>
#include <stdexcept>

#include "game_state.h"

#include "tile.h"
#include "snake.h"
#include "fruit.h"
#include "random.h"


GameState::GameState(int x, int y, int t, int seed) : map (Map(x, y)), rng (Random(seed))
{
    currentScore = 0;
    frameTime = t;
    active = false;
    fruit = NULL;

    // a kígyó létrehozása
    snake = new SnakeHead(Coord(x/2, y/2));
    setTile(Coord(x/2, y/2), snake, true);
    snake = snake->grow(*this)->grow(*this);

    spawnFruit();
}

void GameState::spawnFruit()
{
    // hogyha nem a kígyó szedte fel akkor kitörli az előző gyümölcsöt
    if (fruit != NULL)
        setTile(fruit->getPos(), new Tile(), true);

    Coord pos = Coord(rng.rand()%(map.size.x-2)+1, rng.rand()%(map.size.y-2)+1);
    // új random hely ameddig a kígyóba ütközik
    while(map.get(pos)->getType() == TileType::snake || map.get(pos)->getType() == TileType::head)
        pos = Coord(rng.rand()%(map.size.x-2)+1, rng.rand()%(map.size.y-2)+1);

    switch (rng.rand()%5)
    {
    case 1: // gyorsít
        fruit = new Fruit1();
        break;
    case 2: // lassít
        fruit = new Fruit2();
        break;
    case 3: // mérgezett
        fruit = new Fruit3();
        break;
    
    default: // sima, nagyobb eséllyel
        fruit = new Fruit();
        break;
    }

    setTile(pos, fruit, true);
}

void GameState::update(Dir dir)
{
    // a kígyó utolsó elemének elfoglalt helyét üresíti
    setTile(snake->getPos(), new Tile());
    // mozgás
    snake->move(*this, dir);
}

void GameState::score()
{
    fruit = NULL;
    // új kígyó elem
    snake = snake->grow(*this);
    currentScore++;
    // max score
    if (currentScore+3 == (map.size.x-2) * (map.size.y-2))
    {
        active = false;
        return;
    }

    spawnFruit();
}

void GameState::setTile(Coord loc, Tile* tile, bool del)
{
    // opcionálisan felszabadítja az előzőleg a helyet foglaló Tile-t
    if (del)
        delete map.get(loc);
    map.set(loc, tile);
}

Tile* GameState::getTile(Coord loc) const
{
    return map.get(loc);
}

Coord GameState::size() const
{
    return map.size;
}

Tile* Map::get(Coord loc) const
{
    if (loc.x < 0 || loc.x > size.x ||
        loc.y < 0 || loc.y > size.y   )
        throw std::out_of_range("index out of map range");
    return tiles[loc.y][loc.x];
}

void Map::set(Coord loc, Tile* tile)
{
    if (loc.x < 0 || loc.x > size.x ||
        loc.y < 0 || loc.y > size.y   )
        throw std::out_of_range("index out of map range");
    tiles[loc.y][loc.x] = tile;
    tile->setPos(loc);
}

Map::Map(int px, int py) : size(Coord(px, py))
{
    tiles = new Tile**[size.y];
    for (int y = 0; y < size.y; y++)
    {   
        tiles[y] = new Tile*[size.x];
        for (int x = 0; x < size.x; x++)
        {
            // falak és üres helyek, a kígyó és a gyümölcs külön jön létre
            if (y == 0 || y == size.y-1 || x == 0 || x == size.x-1)
                tiles[y][x] = new Wall(Coord(x,y));
            else
                tiles[y][x] = new Tile(Coord(x,y));
        }
    }
}

Map::~Map()
{
    for (int y = 0; y < size.y; y++)
    {
        for (int x = 0; x < size.x; x++)
            delete tiles[y][x];
        delete[] tiles[y];
    }
    delete[] tiles;
}