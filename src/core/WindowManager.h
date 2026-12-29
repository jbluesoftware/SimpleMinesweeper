#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <cstdio>
#include <string>
#include <format>

#pragma region Definitions

typedef float pixels_t;


#pragma endregion

class WindowManager
{
    private:
        bool isInit_;

    public:
        pixels_t appWidth_, appHeight_;
        std::string appName_;
    
        SDL_Window* window_;
        SDL_Renderer* renderer_;
        TTF_TextEngine* textEngine_;

        TTF_Font* activeFont_;
        SDL_Color activeFontColour_;

        int init ();

        void setFont (TTF_Font* newFont);
        void setFontColour (SDL_Color newColour);
        bool drawText (std::string text, pixels_t x, pixels_t y, pixels_t size);


        WindowManager(pixels_t w, pixels_t h, std::string n);
        ~WindowManager();
};



