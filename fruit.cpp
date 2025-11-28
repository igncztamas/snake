#include "fruit.h"

#include "game_state.h"
#include "coord.h"
#include "tile.h"


bool Fruit::update(GameState& state) const
{
    bool eff = effect(state);
    // ha tovább megy a játék
    if (eff)
        state.score();
    return eff;
}

bool Fruit::effect(GameState& state) const
{
    return true;
}

TileType Fruit::getType() const
{
    return TileType::fruit0;
}

bool Fruit1::effect(GameState& state) const
{
    // kisebb frameTime - gyorsít
    state.frameTime *= 0.8;
    return true;
}
TileType Fruit1::getType() const
{
    return TileType::fruit1;
}

bool Fruit2::effect(GameState& state) const
{
    // nagyobb frameTime - lassít
    state.frameTime *= 1.2;
    return true;
}
TileType Fruit2::getType() const
{
    return TileType::fruit2;
}

bool Fruit3::effect(GameState& state) const
{
    return false;
}
TileType Fruit3::getType() const
{
    return TileType::fruit3;
}