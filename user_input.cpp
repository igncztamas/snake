#include <cctype>


#include "user_input.h"

#include "coord.h"


#ifndef CPORTA
#include <conio.h>

// felhasználói bemenet (Windows)
Dir UserInput::read() const
{
    if (kbhit())
    {
        switch (tolower(getch()))
        {
            case 'a':
                return Dir::left;
            break;
            case 'd':
                return Dir::right;
            break;
            case 'w':
                return Dir::up;
            break;
            case 's':
                return Dir::down;
            break;
        }
    }
    return Dir::forward;
}

#endif

#ifdef CPORTA

Dir UserInput::read() const
{
    return Dir::forward;
}

#endif