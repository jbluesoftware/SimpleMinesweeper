
#pragma once
#include <vector>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "InputManager.h"
#include "RandomManager.h"
#include "AssetManager.h"

#pragma region Definitions

typedef float pixels_t;

struct cell_t {
    bool isRevealed;
    bool isMine;
    bool isFlagged;
    int surroundingMines;
    

    cell_t(bool isM) :
        isRevealed(false), isMine(isM), isFlagged(false), surroundingMines(0) {}
};

#pragma endregion

class Minesweeper
{
    private:
        pixels_t xOffset_, yOffset_;
        pixels_t cellSize_, cellTrim_;
        RandomManager& rm_;
        AssetManager& am_;

    public:

        int cols_, rows_;
        int mines_;
        std::vector<std::vector<cell_t>> board_; 
        bool isBoardSet_;
        
        void resetBoard(int initCol, int initRow);

        std::vector<std::pair<int, int>> getSurroundingCells (int c, int r);
        void recursiveReveal (cell_t& cell, int rc, int rr);

        
        void update(InputManager& inp);

        void configRendering(pixels_t xo, pixels_t yo, pixels_t cs, pixels_t ct);
        void renderBoard(SDL_Renderer*& renderer);
        
        Minesweeper(int c, int r, int m, RandomManager& rand, AssetManager& assMan);
        ~Minesweeper();
};



