#ifndef rendererh
#define rendererh


#include <iostream>

#include "game_state.h"


class Renderer
{
    // Tile - kiírt karakter asszociáció
    static const std::string symbols;
    // output stream
    std::ostream& os;

 public:
    Renderer(std::ostream& os = std::cout);
    void render(const GameState& state) const;
};


#endif