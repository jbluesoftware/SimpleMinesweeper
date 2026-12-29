#include "AssetManager.h"


AssetManager::AssetManager (SDL_Renderer*& rend) : renderer_(rend)
{
    int f = loadNumerals();
    printf("Loaded numerals with %d failures.\n", f);

    f = loadSymbols();
    printf("Loaded symbols with %d failures.\n", f);

    f = loadPalettes();
    printf("Loaded %d colour paletters.\n", f);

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

int AssetManager::loadSymbols ()
{
    symbols_.clear();
    symbols_.reserve(3);
    int failedLoads = 0;

    std::vector<std::pair<SymbolNames, std::string>> symbolPaths = {
        {SymbolNames::Flag,         "assets/images/flag.png"},
        {SymbolNames::Mine,         "assets/images/mine.png"},
        {SymbolNames::MineExploded, "assets/images/mine-exploded.png"},
    };


    for (auto& [symName, symPath] : symbolPaths)
    {
        SDL_Texture* texture = IMG_LoadTexture(renderer_, symPath.c_str());
        if (texture) 
        {
            symbols_[symName] = texture;
        }
        else
        {
            SDL_Log("Failed to load image: %s", SDL_GetError());
            failedLoads++;
        }
    }


}

int AssetManager::loadPalettes ()
{
    palettes_.clear();

    ColourPalette pal(
        {37, 38, 39, 255},
        
        {255, 249, 251, 255},
        {201, 197, 198, 255},
        {146, 144, 145, 255},
        
        {155, 216, 151, 255},
        {132, 172, 206, 255},
        {130, 48, 56, 255}
    );

    palettes_.push_back(pal);
    activePalette_ = 0;

    return palettes_.size();
}

ColourPalette AssetManager::getColourPalette ()
{
    return palettes_[activePalette_];
}