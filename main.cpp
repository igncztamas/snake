
#include <iostream>
#include <sstream>


#include "game.h"

using namespace std;

#ifdef CPORTA
#define TESTRUN
#endif


int main()
{
    //run
        Game g = Game(32,16, 150);
        g.run();

    return 0;
}
