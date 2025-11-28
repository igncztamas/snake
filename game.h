#ifndef gameh
#define gameh

#include <ctime>
#include <iostream>

#include "renderer.h"
#include "user_input.h"
#include "game_state.h"


class Game
{
    GameState gameState;
    Renderer renderer;
    UserInput userInput;
    bool paused;

 public:
    // x,y: x és y méret; frameTime: ms idő az állapot frissítések között; seed: random seed
    Game(int x, int y, int frameTime = 150, int seed = time(0), std::ostream& os = std::cout);
    void run();
    void pause();
};


#endif