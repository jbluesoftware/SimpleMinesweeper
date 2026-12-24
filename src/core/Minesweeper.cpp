#include "Minesweeper.h"

#include <cassert>
#include <random>

Minesweeper::Minesweeper (int c, int r, int m, RandomManager& rand, AssetManager& assMan) : rm_(rand), am_(assMan)
{
    assert(m >= 0 && m <= c * r);
    assert(c > 0 && c < 100);
    assert(r > 0 && r < 100);

    cols_ = c;
    rows_ = r;
    mines_ = m;

    configRendering(10, 10, 20, 2);

    resetBoard();

}

Minesweeper::~Minesweeper ()
{
}

void Minesweeper::resetBoard ()
{
    std::vector<std::vector<cell_t>> tempBoard(cols_, std::vector<cell_t>(rows_, cell_t(false)));
    std::vector<size_t> cellIndeces(cols_ * rows_);
    std::iota(cellIndeces.begin(), cellIndeces.end(), 0);


    // To generate m random mines, choose a random index of the cellIndeces
    // Swap the chosen index with the last index and shrink the size of cellIndeces by 1
    // Don't need to actually swap, can just replace chosen index with the last index
    // Don't need to actually shrink, just choose from a reduced size
    size_t lastIndex = cellIndeces.size() - 1;
    for (size_t i = 0; i < mines_; i++)
    {
        // Get a random idx from the reduced indeces list
        size_t idx = rm_.randomInt(lastIndex - i);

        // Take the cellIdx value
        size_t cellIdx = cellIndeces[idx];

        // Move the 'last index' value into the newly available slot
        cellIndeces[idx] = cellIndeces[lastIndex - i];

        // Update chosen cell to be a mine
        size_t mc = cellIdx / rows_;
        size_t mr = cellIdx % rows_;
        tempBoard[mc][mr].isMine = true;

        // Update surrounding cells
        if (mc > 0)     tempBoard[mc - 1][mr].surroundingMines++;
        if (mc < cols_ - 1) tempBoard[mc + 1][mr].surroundingMines++;
        if (mr > 0)     tempBoard[mc][mr - 1].surroundingMines++;
        if (mr < rows_ - 1) tempBoard[mc][mr + 1].surroundingMines++;

    }

    board_ = tempBoard;
}


void Minesweeper::update (InputManager& inp)
{
   for (auto& touch : inp.touches_)
    {
        if (!(touch.button & SDL_BUTTON_LMASK))
        {
            continue;
        }

        int idxX = (touch.x - xOffset_) / cellSize_;
        int idxY = (touch.y - yOffset_) / cellSize_;

        printf("[DEBUG]\n\ttouch.x = %f\n\ttouch.y = %f\n\tidxX = %d (%f)\n\tidxY = %d (%f)\n\n",
            touch.x,
            touch.y,
            idxX, (touch.x - xOffset_) / cellSize_,
            idxY, (touch.y - yOffset_) / cellSize_
        );
        
        if (idxX >= 0 && idxX < cols_ && idxY >= 0 && idxY < rows_)
        {
            board_[idxX][idxY].isRevealed = !board_[idxX][idxY].isRevealed;
        }
    }

    for (auto& keyPress : inp.keyPresses_)
    {
        if (keyPress.scancode == SDL_SCANCODE_R)
        {
            resetBoard();
        }
    }

}

void Minesweeper::configRendering (pixels_t xo, pixels_t yo, pixels_t cs, pixels_t ct)
{
    xOffset_ = xo;
    yOffset_ = yo;
    cellSize_ = cs;
    cellTrim_ = ct;
}

void Minesweeper::renderBoard (SDL_Renderer*& renderer)
{
    SDL_SetRenderDrawColor(renderer, 30, 30, 40, 255);
    SDL_RenderClear(renderer);

    SDL_FRect dst = {0.0f, 0.0f, cellSize_ - 2 * cellTrim_, cellSize_ - 2 * cellTrim_};

    for (int c = 0; c < cols_; c++) {
        for (int r = 0; r < rows_; r++) {
            float x = xOffset_ + c * cellSize_ + cellTrim_;
            float y = yOffset_ + r * cellSize_ + cellTrim_;

            SDL_FRect rect{
                x,
                y,
                cellSize_ - 2 * cellTrim_,
                cellSize_ - 2 * cellTrim_
            };
            if (board_[c][r].isRevealed) 
            {
                if (board_[c][r].isMine) 
                {
                    SDL_SetRenderDrawColor(renderer, 200, 50, 50, 255);
                } 
                else 
                {
                    SDL_SetRenderDrawColor(renderer, 200, 200, 210, 255);
                }
            } 
            else 
            {
                if (board_[c][r].isMine) 
                {
                    SDL_SetRenderDrawColor(renderer, 200, 150, 150, 255);
                } 
                else 
                {
                    SDL_SetRenderDrawColor(renderer, 90, 100, 130, 255);
                }
            }
            SDL_RenderFillRect(renderer, &rect);
            if (board_[c][r].isRevealed)
            {
                dst.x = x;
                dst.y = y;
                SDL_RenderTexture(renderer, am_.numerals_[board_[c][r].surroundingMines], nullptr, &dst);
            }
        }
    }
}








