#include "renderer.h"

#include "game_state.h"

// wall, snake, fruit0, fruit1, fruit2, fruit3, empty, collision, head
const std::string Renderer::symbols = "#o@+-& XO";

Renderer::Renderer(std::ostream& os) : os(os) {}

void Renderer::render(const GameState& state) const
{
    // a teszt futtatásához nem clearel
    #ifndef TESTRUN
     #ifndef CPORTA
        system("cls");
     #endif
    #endif
    os << std::endl;
    for (int y = 0; y < state.size().y; y++)
    {
        for (int x = 0; x < state.size().x; x++)
            os << symbols[static_cast<int>(state.getTile(Coord(x,y))->getType())];
        os << std::endl;
    }
    os << "Score: " << state.currentScore << std::endl;
    if (!state.active)
        os << std::endl << "Game Over" << std::endl;
}
