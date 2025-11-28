#include <cmath>


#include "random.h"


Random::Random(int seed) : n(seed) {}

//"random" int 10000-ig
int Random::rand()
{
    n = std::abs(n * 123456 + 987654);
    n = n >> 5;
    return n % 10000;
}