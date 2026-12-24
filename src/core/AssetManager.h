#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <vector>
#include <format>

#pragma region Definitions

#pragma endregion

class AssetManager
{
    private:
        SDL_Renderer*& renderer_;
    
    public:

        std::vector<SDL_Texture*> numerals_;


        int loadNumerals();

        AssetManager(SDL_Renderer*& rend);
        ~AssetManager();
};



