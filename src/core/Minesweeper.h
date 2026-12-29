
#pragma once
#include <vector>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "WindowManager.h"
#include "InputManager.h"
#include "RandomManager.h"
#include "AssetManager.h"

#pragma region Definitions

typedef float pixels_t;

enum GameStates {
    NotStarted,
    InProgress,
    Cleared,
    MineHit
};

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
        WindowManager& wm_;

        InputManager& inp_;
        AssetManager& am_;
        RandomManager& rm_;

        pixels_t xOffset_, yOffset_;
        pixels_t cellSize_, cellTrim_;
        pixels_t xOffsetFlags_, yOffsetFlags_;
        pixels_t flagsSize_;

        // Game counts
        int revealedCells_, flaggedSquares_;

    public:

        int cols_, rows_;
        int mines_;
        std::vector<std::vector<cell_t>> board_; 
        GameStates state_;

        
        void resetBoard(int initCol, int initRow);

        std::vector<std::pair<int, int>> getSurroundingCells (int c, int r);
        void recursiveReveal (cell_t& cell, int rc, int rr);

        
        void update();

        void configFlags(pixels_t xo, pixels_t yo, pixels_t fs);
        void renderFlags();
        void configRendering(pixels_t xo, pixels_t yo, pixels_t cs, pixels_t ct);
        void renderBoard();
        
        Minesweeper(int c, int r, int m, WindowManager& winMan, InputManager& inpMan, AssetManager& assMan, RandomManager& rand);
        ~Minesweeper();
};



