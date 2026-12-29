#include "Minesweeper.h"

#include <cassert>

Minesweeper::Minesweeper (int c, int r, int m, WindowManager& winMan, InputManager& inpMan, AssetManager& assMan, RandomManager& rand) 
    : wm_(winMan), inp_(inpMan), am_(assMan), rm_(rand)
{
    assert(m >= 0 && m <= c * r);
    assert(c > 0 && c < 100);
    assert(r > 0 && r < 100);

    cols_ = c;
    rows_ = r;
    mines_ = m;

    configRendering(20, 20, 20, 2);
    configFlags(10, 10, 15);

    resetBoard(-2, -2);
    state_ = GameStates::NotStarted;

}

Minesweeper::~Minesweeper ()
{
}

void Minesweeper::resetBoard (int initCol, int initRow)
{
    std::vector<std::vector<cell_t>> tempBoard(cols_, std::vector<cell_t>(rows_, cell_t(false)));
    std::vector<size_t> cellIndeces;

    // Populate all available indeces
    for (int c = 0; c < cols_; c++)
    {
        for (int r = 0; r < rows_; r++)
        {
            // If a cell is near the init cell, skip, to ensure first click is a 0
            if (abs(c-initCol) <= 1 && abs(r-initRow) <= 1) continue;
            cellIndeces.push_back(c * rows_ + r);
        }
    }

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
        for (auto& [sc, sr] : getSurroundingCells(mc, mr))
        {
            tempBoard[sc][sr].surroundingMines++;
        }
    }

    revealedCells_ = 0;
    flaggedSquares_ = 0;
    board_ = tempBoard;
}

std::vector<std::pair<int, int>> Minesweeper::getSurroundingCells (int c, int r)
{
    std::vector<std::pair<int, int>> surroundingCells;
    surroundingCells.reserve(8);

    for (int dc = -1; dc <= 1; dc++)
    {
        if (c + dc == -1 || c + dc == cols_) continue;
        for (int dr = -1; dr <= 1; dr++)
        {
            if (dc == 0 & dr == 0) continue;
            if (r + dr == -1 || r + dr == rows_) continue;

            surroundingCells.push_back(std::make_pair<int, int>(c + dc, r + dr));
        }
    }

    return surroundingCells;
}


void Minesweeper::recursiveReveal (cell_t& cell, int rc, int rr)
{
    if (cell.isRevealed) return;
    cell.isRevealed = true;

    if (cell.isMine)
    {
        state_ = GameStates::MineHit;
        return;
    }

    revealedCells_++;

    if (cell.surroundingMines == 0 && !cell.isMine)
    {
        for (auto& [sc, sr] : getSurroundingCells(rc, rr))
        {
            recursiveReveal(board_[sc][sr], sc, sr);
        }
    }
}


void Minesweeper::update ()
{
   for (auto& touch : inp_.touches_)
    {
        // Don't allow touches if game is complete
        if (state_ == GameStates::Cleared || state_ == GameStates::MineHit)
        {
            break;
        }
        
        int idxX = (touch.x - xOffset_) / cellSize_;
        int idxY = (touch.y - yOffset_) / cellSize_;

        if (idxX < 0 || idxX >= cols_ || idxY < 0 || idxY >= rows_) continue;

        cell_t& cell = board_[idxX][idxY];

        // Apply flagging
        if (touch.button == SDL_BUTTON_RIGHT)
        {
            if (cell.isRevealed) continue;
            flaggedSquares_ += (cell.isFlagged) ? -1 : 1;
            cell.isFlagged = !cell.isFlagged;
            continue;
        }

        // Otherwise, only allow LEFT MOUSE clicks
        if (!(touch.button == SDL_BUTTON_LEFT))
        {
            continue;
        }

        // If first left click, reset board according to that click
        if (state_ == GameStates::NotStarted)
        {
            resetBoard(idxX, idxY);
            state_ = GameStates::InProgress;
        }

        // Block revealing if flagged
        if (cell.isFlagged) continue;

        printf("[DEBUG]\n\ttouch.x = %f\n\ttouch.y = %f\n\tidxX = %d (%f)\n\tidxY = %d (%f)\n\tbutton = %d\n\n",
            touch.x,
            touch.y,
            idxX, (touch.x - xOffset_) / cellSize_,
            idxY, (touch.y - yOffset_) / cellSize_,
            touch.button
        );

        recursiveReveal(cell, idxX, idxY);

        if (revealedCells_ == cols_ * rows_ - mines_)
        {
            state_ = GameStates::Cleared;
        }

    }

    for (auto& keyPress : inp_.keyPresses_)
    {
        if (keyPress.scancode == SDL_SCANCODE_R)
        {
            resetBoard(-2, -2);
            state_ = GameStates::NotStarted;
        }
    }

}


void Minesweeper::configFlags (pixels_t xo, pixels_t yo, pixels_t fs)
{
    xOffsetFlags_ = xo;
    yOffsetFlags_ = yo;
    flagsSize_ = fs;
}

void Minesweeper::renderFlags ()
{
    SDL_FRect dst = {xOffsetFlags_, yOffsetFlags_, flagsSize_, flagsSize_};
    SDL_RenderTexture(wm_.renderer_, am_.symbols_[SymbolNames::Flag], nullptr, &dst);

    std::string flagsString = std::format("{} / {}", flaggedSquares_, mines_);

    wm_.drawText(flagsString, xOffsetFlags_ + flagsSize_ * 1.5, yOffsetFlags_, flagsSize_);
}

void Minesweeper::configRendering (pixels_t xo, pixels_t yo, pixels_t cs, pixels_t ct)
{
    xOffset_ = xo;
    yOffset_ = yo;
    cellSize_ = cs;
    cellTrim_ = ct;
}


void Minesweeper::renderBoard ()
{
    // SDL_SetRenderDrawColor(renderer, 30, 30, 40, 255);
    SDL_SetRenderDrawColor(wm_.renderer_, RGBA(am_.getColourPalette().background));
    SDL_RenderClear(wm_.renderer_);

    SDL_FRect dst = {0.0f, 0.0f, cellSize_ - 2 * cellTrim_, cellSize_ - 2 * cellTrim_};

    for (int c = 0; c < cols_; c++) {
        for (int r = 0; r < rows_; r++) {
            cell_t& cell = board_[c][r];
            float x = xOffset_ + c * cellSize_ + cellTrim_;
            float y = yOffset_ + r * cellSize_ + cellTrim_;

            SDL_Color rectCol;
            SDL_FRect rect{
                x,
                y,
                cellSize_ - 2 * cellTrim_,
                cellSize_ - 2 * cellTrim_
            };

            dst.x = x;
            dst.y = y;
            SDL_Texture* img;


            rectCol = 
                (cell.isRevealed && cell.isMine) ? am_.getColourPalette().negative     // Revealed mine = red
                : (cell.isRevealed && state_ == GameStates::Cleared) ? rectCol = am_.getColourPalette().positive          // Revealed square + win = green
                : (cell.isRevealed) ? rectCol = am_.getColourPalette().primary          // Revealed square = light
                : rectCol = am_.getColourPalette().secondary;                           // Unrevealed square = dark

            
            img =
                cell.isFlagged ? am_.symbols_[SymbolNames::Flag]
                : (cell.isRevealed && cell.isMine) ? am_.symbols_[SymbolNames::MineExploded]
                : (cell.isRevealed && cell.surroundingMines > 0) ? am_.numerals_[cell.surroundingMines]
                : (state_ == GameStates::MineHit && cell.isMine) ? am_.symbols_[SymbolNames::Mine]
                : nullptr;


            SDL_SetRenderDrawColor(wm_.renderer_, RGBA(rectCol));
            SDL_RenderFillRect(wm_.renderer_, &rect);
            if (img != nullptr)
            {
                SDL_RenderTexture(wm_.renderer_, img, nullptr, &dst);
            }
        }
    }
}








