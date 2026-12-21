#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>   // Lets SDL provide the platform-correct main()
#include <cstdio>
#include <vector>

#define APP_NAME "Minesweeper"
#define APP_WIDTH 360
#define APP_HEIGHT 800

struct game_t {
    int cols, rows;
    float cellSize, padding;
    float offsetX, offsetY;

    std::vector<std::vector<int>> state;

    game_t(int c, int r, float cs, float p, float ox, float oy) :
        cols(c), rows(r), cellSize(cs), padding(p), offsetX(ox), offsetY(oy)
    {
        state.clear();
        state.reserve(c);
        for (int i = 0; i < c; i++)
        {
            std::vector<int> tempCol(r);
            for (int j = 0; j < r; j++)
            {
                tempCol.push_back(0);
            }
            state.push_back(tempCol);
        }
    }
};

struct click_t {
    enum class ClickType {
        LEFT,
        RIGHT,
        OTHER
    };
    double posX, posY;
    ClickType clickType;

    click_t(double x, double y, ClickType ct) :
        posX(x), posY(y), clickType(ct) {}

};

struct inputs_t {
    std::vector<click_t> touches;
};

int setup(SDL_Window*&, SDL_Renderer*&);
void checkEvents(bool&, inputs_t&);
void update(inputs_t&, game_t&);
void render(SDL_Renderer*&, game_t&);

int main(int argc, char* argv[]) {

    SDL_Window* window;
    SDL_Renderer* renderer;
    if (setup(window, renderer)) return 1;

    game_t game = game_t(5, 10, 40.0, 2.5, 20.0, 20.0);
    inputs_t inp = inputs_t();

    bool running = true;
    while (running)
    {
        checkEvents(running, inp);
        update(inp, game);
        render(renderer, game);
    }

}

/*
Run once at the beginning of the program.
*/
int setup(SDL_Window*& window, SDL_Renderer*& renderer) {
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

/*
Runs continuously after setup
*/
void checkEvents (bool& running, inputs_t& inp)
{
    inp.touches.clear();
    SDL_Event event;

    while (SDL_PollEvent(&event)) 
    {
        if (event.type == SDL_EVENT_QUIT) 
        {
            running = false;
        } 
        else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        {
            click_t click = click_t(
                event.button.x,
                event.button.y,
                event.button.button == SDL_BUTTON_LEFT ? click_t::ClickType::LEFT 
                : event.button.button == SDL_BUTTON_RIGHT ? click_t::ClickType::RIGHT
                : click_t::ClickType::OTHER
            );
            
            inp.touches.push_back(click);
        }
            // float mx = event.button.x;
            // float my = event.button.y;
            // int col = static_cast<int>((mx - OFFSET_X) / CELL);
            // int row = static_cast<int>((my - OFFSET_Y) / CELL);
            // if (col >= 0 && col < COLS && row >= 0 && row < ROWS) {
            //     auto idx = row * COLS + col;
            //     revealed[idx] = !revealed[idx];
    }
}

void update(inputs_t& inp, game_t& game)
{
    for (auto& [posX, posY, clickType] : inp.touches)
    {
        int idxX = (posX - game.offsetX) / (game.cellSize + 2 * game.padding);
        int idxY = (posY - game.offsetY) / (game.cellSize + 2 * game.padding);

        printf("[DEBUG]\n\tposX = %f\n\tposY = %f\n\tidxX = %d (%f)\n\tidxY = %d (%f)\n\n",
            posX,
            posY,
            idxX, (posX - game.offsetX) / (game.cellSize + 2 * game.padding),
            idxY, (posY - game.offsetY) / (game.cellSize + 2 * game.padding)
        );
        
        
        // if (posX > game.offsetX && posX < game.offsetX + game.cols * (game.cellSize + game.padding) - game.padding
        // && posY > game.offsetY && posY < game.offsetY + game.rows * (game.cellSize + game.padding) - game.padding)
        if (idxX >= 0 && idxX < game.cols && idxY >= 0 && idxY < game.rows)
        {
            game.state[idxX][idxY] = 1 - game.state[idxX][idxY];
        }
    }
}

void render(SDL_Renderer*& renderer, game_t& game)
{

    SDL_SetRenderDrawColor(renderer, 30, 30, 40, 255);
    SDL_RenderClear(renderer);

    for (int r = 0; r < game.rows; r++) {
        for (int c = 0; c < game.cols; c++) {
            SDL_FRect rect{
                game.offsetX + c * (game.cellSize + 2 * game.padding) + game.padding,
                game.offsetY + r * (game.cellSize + 2 * game.padding) + game.padding,
                game.cellSize,
                game.cellSize
            };
            if (game.state[c][r]) {
                SDL_SetRenderDrawColor(renderer, 200, 200, 210, 255);
            } else {
                SDL_SetRenderDrawColor(renderer, 90, 100, 130, 255);
            }
            SDL_RenderFillRect(renderer, &rect);
        }
    }

    SDL_RenderPresent(renderer);
    
}

