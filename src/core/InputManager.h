
#pragma once
#include <vector>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#pragma region Definitions

struct touch_t {
    double posX, posY;
    Uint8 clickType;

    touch_t(double x, double y, Uint8 ct) :
        posX(x), posY(y), clickType(ct) {}
};

#pragma endregion

class InputManager
{
    private:
    
    public:
    
        std::vector<SDL_MouseButtonEvent> touches_;
        std::vector<SDL_KeyboardEvent> keyPresses_;
        bool quitExecuted_ = false;
    
        bool checkEvents();
        
        InputManager(/* args */);
        ~InputManager();
};



