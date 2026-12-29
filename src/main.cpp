#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "core/WindowManager.h"
#include "core/InputManager.h"
#include "core/RandomManager.h"
#include "core/AssetManager.h"
#include "core/Minesweeper.h"

#include <cstdio>
#include <vector>

#define APP_NAME "Minesweeper"
#define APP_WIDTH 360
#define APP_HEIGHT 800

int setup(SDL_Window*&, SDL_Renderer*&, TTF_TextEngine*&);
void update(InputManager&, Minesweeper&);
void render(WindowManager&, Minesweeper&);

int main(int argc, char* argv[]) 
{

    WindowManager windowManager(APP_WIDTH, APP_HEIGHT, APP_NAME);
    if (windowManager.init()) return 1;

    
    InputManager inp;
    RandomManager rand;
    AssetManager assMan(windowManager);
    windowManager.setFont(assMan.mainFont_);
    windowManager.setFontColour({255, 255, 255, 255});

    // Minesweeper game(5, 12, 10, windowManager, inp, assMan, rand);
    // game.configRendering(30, 70, 60, 2.5);
    Minesweeper game(10, 24, 100, windowManager, inp, assMan, rand);
    game.configRendering(30, 45, 30, 1.25);

    game.configFlags(10, 10, 30);


    bool running = true;
    while (running && !inp.quitExecuted_)
    {
        if (inp.checkEvents())
        {
            update(inp, game);
            render(windowManager, game);
        }

    }

}

/*
Run once at the beginning of the program.
*/
int setup (SDL_Window*& window, SDL_Renderer*& renderer, TTF_TextEngine*& textEngine) 
{
    if (!SDL_Init(SDL_INIT_VIDEO)) 
    {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow(APP_NAME, APP_WIDTH, APP_HEIGHT, 0);
    if (!window) 
    {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) 
    {
        std::fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    textEngine = TTF_CreateRendererTextEngine(renderer);
    if (!textEngine)
    {
        std::fprintf(stderr, "TTF_TextEngine failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    return 0;
} 


void update (InputManager& inp, Minesweeper& game)
{
    game.update();
}

void render(WindowManager& windowManager, Minesweeper& game)
{
    game.renderBoard();
    game.renderFlags();
    SDL_RenderPresent(windowManager.renderer_);
}

