#include "AssetManager.h"


AssetManager::AssetManager (SDL_Renderer*& rend) : renderer_(rend)
{
    int x = loadNumerals();
    printf("Loaded numerals with %d failures.\n", x);
}

AssetManager::~AssetManager () 
{
}


int AssetManager::loadNumerals ()
{
    numerals_.clear();
    numerals_.resize(10);
    int failedLoads = 0;

    for (int i = 0; i < 10; i++)
    {
        SDL_Texture* texture = IMG_LoadTexture(renderer_, std::format("assets/images/numerals/num{}.png", i).c_str());
        if (texture) 
        {
            numerals_[i] = texture;
        }
        else
        {
            SDL_Log("Failed to load image: %s", SDL_GetError());
            failedLoads++;
        }
    }

    return failedLoads;
}
