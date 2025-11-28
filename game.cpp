#include <chrono>
#include <thread>
#include <stdexcept>
#include <iostream>

#include "game.h"

#include "renderer.h"
#include "user_input.h"
#include "game_state.h"


Game::Game(int x, int y, int frameTime, int seed, std::ostream& os) : gameState (GameState(x, y, frameTime, seed)), renderer (Renderer(os))
{
    //minimum páyaméret
    if (x < 6 || y < 6)
        throw std::out_of_range("min size: 6x6");
    userInput = UserInput();
    paused = false;
}

void Game::run()
{
    gameState.active = true;

    int cycleCounter = 0;

    while(gameState.active)
    {
        renderer.render(gameState);
        if (!paused)
        {
            // frissítés
            gameState.update( userInput.read() );
            cycleCounter++;
            // periodikusan újra teszi a gyümölcsöt
            if (cycleCounter % (gameState.size().x + gameState.size().y) == 0)
                gameState.spawnFruit();
        }
        // vár x ms-t
        std::this_thread::sleep_for(std::chrono::milliseconds(gameState.frameTime));
    }
    renderer.render(gameState);

    #ifndef TESTRUN
        getc(stdin);
    #endif
}

void Game::pause()
{
    paused = false;
}
