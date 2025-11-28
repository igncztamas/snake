#include "snake.h"

#include "tile.h"
#include "game_state.h"



Snake::Snake(Coord loc, Dir pdir, Snake* nxt) : Tile(loc), dir(pdir), next(nxt) {}

void Snake::move(GameState& state, Dir d)
{
    // új irány = amerre az előző elem mozgott ezelőtt
    dir = next->dir;
    state.setTile(pos+dir, this);
    // a köv. elem mozog
    next->move(state, d);
}

TileType Snake::getType() const
{
    return TileType::snake;
}

void SnakeHead::move(GameState& state, Dir d)
{
    // jelenlegivel ütköző irány inputok kiszűrése
    if (d != Dir::forward &&    !(dir == Dir::right && d == Dir::left ) &&
                                !(dir == Dir::left  && d == Dir::right) &&
                                !(dir == Dir::up    && d == Dir::down ) &&
                                !(dir == Dir::down  && d == Dir::up   )   )
        {   dir = d;    }
    
    // tovább mozog
    if (state.getTile(pos + dir)->update(state))
        state.setTile(pos + dir, this, true);
    // a kígyó halott
    else
    {
        state.setTile(pos, this, true);
        state.active = false;
        dead = true;
    }
}

bool Snake::update(GameState& state) const
{
    return false;
}

Snake* Snake::grow(GameState& state)
{
    // új kígyó elem ott ahonnan ez az elem (logikusan az utolsó) jött az előző frame-ben
    Snake* snake = new Snake(pos - dir, dir, this);
    state.setTile(pos - dir, snake, true);
    // return hogy a lista működjön
    return snake;
}

SnakeHead::SnakeHead(Coord loc, Dir pdir, Snake* nxt) : Snake(loc, pdir, nxt), dead(false) {}

TileType SnakeHead::getType() const
{
    if (!dead)
        return TileType::head;
    // halott - 'X'
    else
        return TileType::collision;
}
    