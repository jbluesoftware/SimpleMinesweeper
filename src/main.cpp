#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "core/InputManager.h"
#include "core/RandomManager.h"
#include "core/AssetManager.h"
#include "core/Minesweeper.h"

#include <cstdio>
#include <vector>

#define APP_NAME "Minesweeper"
#define APP_WIDTH 360
#define APP_HEIGHT 800

int setup(SDL_Window*&, SDL_Renderer*&);
void checkEvents(bool&, InputManager&);
void update(InputManager&, Minesweeper&);
void render(SDL_Renderer*&, Minesweeper&);

int main(int argc, char* argv[]) {

    SDL_Window* window;
    SDL_Renderer* renderer;
    if (setup(window, renderer)) return 1;

    
    InputManager inp;
    RandomManager rand;
    AssetManager assMan(renderer);
    // Minesweeper game(5, 13, 15, rand, assMan);
    // game.configRendering(30, 10, 60, 2.5);
    Minesweeper game(10, 26, 30, rand, assMan);
    game.configRendering(30, 10, 30, 1.25);

    bool running = true;
    while (running && !inp.quitExecuted_)
    {
        if (inp.checkEvents())
        {
            update(inp, game);
            render(renderer, game);
        }

    }

}

/*
Run once at the beginning of the program.
*/
int setup (SDL_Window*& window, SDL_Renderer*& renderer) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow(APP_NAME, APP_WIDTH, APP_HEIGHT, 0);
    if (!window) {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        std::fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    return 0;
} 


void update (InputManager& inp, Minesweeper& game)
{
    game.update(inp);
}

void render(SDL_Renderer*& renderer, Minesweeper& game)
{
    game.renderBoard(renderer);
    SDL_RenderPresent(renderer);
}

