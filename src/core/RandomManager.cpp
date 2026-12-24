#include "RandomManager.h"


RandomManager::RandomManager() : gen_(rd_()) 
{
}
RandomManager::~RandomManager() 
{
}

int RandomManager::randomInt (int max)
{
    std::uniform_int_distribution<int> dist(0, max);
    return dist(gen_);
}


int RandomManager::randomInt (int min, int max)
{
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen_);
}

