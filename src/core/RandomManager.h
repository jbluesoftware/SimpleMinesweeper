
#pragma once
#include <random>

#pragma region Definitions

#pragma endregion

class RandomManager
{
    private:
        std::random_device rd_;
        std::mt19937 gen_;
    
    public:

        int randomInt(int max);
        int randomInt(int min, int max);

        RandomManager();
        ~RandomManager();
};



