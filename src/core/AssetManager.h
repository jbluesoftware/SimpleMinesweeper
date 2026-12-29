#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>
#include <format>
#include "WindowManager.h"

#pragma region Definitions

#define RGBA(c) c.r, c.g, c.b, c.a

enum SymbolNames {
    Flag,
    Mine,
    MineExploded
};

struct ColourPalette {
    SDL_Color 
        background,
        
        primary,
        secondary,
        tertiary,
        
        positive,
        neutral,
        negative
        ;


    ColourPalette (SDL_Color b, SDL_Color p, SDL_Color s, SDL_Color t, SDL_Color pos, SDL_Color neu, SDL_Color neg) :
        background(b),
        primary(p), secondary(s), tertiary(t),
        positive(pos), neutral(neu), negative(neg)
    {}

};

#pragma endregion

class AssetManager
{
    private:
        WindowManager& wm_;
    
    public:

        std::vector<SDL_Texture*> numerals_;
        std::unordered_map<SymbolNames, SDL_Texture*> symbols_;

        int activePalette_;
        std::vector<ColourPalette> palettes_;

        TTF_Font* mainFont_;


        int loadNumerals();
        int loadSymbols();
        int loadPalettes();

        int loadFonts();

        ColourPalette getColourPalette ();

        AssetManager(WindowManager& winMan);
        ~AssetManager();
};



