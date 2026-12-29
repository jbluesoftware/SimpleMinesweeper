#include "WindowManager.h"


WindowManager::WindowManager (pixels_t w, pixels_t h, std::string n)
    : appWidth_(w), appHeight_(h), appName_(n), isInit_(false)
{
}

WindowManager::~WindowManager ()
{
}

int WindowManager::init ()
{
    if (isInit_)
    {
        std::printf("App already initialised.");
        return 1;
    }

    if (!SDL_Init(SDL_INIT_VIDEO)) 
    {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    window_ = SDL_CreateWindow(appName_.c_str(), appWidth_, appHeight_, 0);
    if (!window_) 
    {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    renderer_ = SDL_CreateRenderer(window_, nullptr);
    if (!renderer_) 
    {
        std::fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window_);
        SDL_Quit();
        return 1;
    }

    TTF_Init();
    textEngine_ = TTF_CreateRendererTextEngine(renderer_);
    if (!textEngine_)
    {
        std::fprintf(stderr, "TTF_TextEngine failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window_);
        SDL_Quit();
        return 1;
    }

    isInit_ = true;
    return 0;
}

void WindowManager::setFont (TTF_Font* newFont)
{
    activeFont_ = newFont;
}

void WindowManager::setFontColour (SDL_Color newColour)
{
    activeFontColour_ = newColour;
}

bool WindowManager::drawText (std::string text, pixels_t x, pixels_t y, pixels_t size)
{
    TTF_Text* ttfText = TTF_CreateText(
            textEngine_, 
            activeFont_,
            text.c_str(),
            text.length()
    );
    
    SDL_Surface* surface = TTF_RenderText_Blended(
        activeFont_,
        text.c_str(),
        text.length(),
        activeFontColour_    
    );

    SDL_Texture* texture = SDL_CreateTextureFromSurface(
        renderer_,
        surface
    );

    const SDL_FRect dst {
        x,
        y,
        static_cast<float>(surface->w),
        static_cast<float>(surface->h)
    };

    SDL_DestroySurface(surface);

    if (!texture) {
        SDL_Log("SDL_CreateTextureFromSurface failed: %s", SDL_GetError());
        return false;
    }

    const bool ok = SDL_RenderTexture(renderer_, texture, nullptr, &dst);
    SDL_DestroyTexture(texture);
    return ok;

}



