#include "InputManager.h"


InputManager::InputManager(/* args */)
{
}

InputManager::~InputManager()
{
}

bool InputManager::checkEvents ()
{
    touches_.clear();
    keyPresses_.clear();
    SDL_Event event;

    bool anyInput = false;

    while (SDL_PollEvent(&event)) 
    {
        anyInput = true;

        if (event.type == SDL_EVENT_QUIT) 
        {
            quitExecuted_ = true;
        } 
        else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        {   
            touches_.push_back(event.button);
        }
        else if (event.type == SDL_EVENT_KEY_DOWN)
        {
            keyPresses_.push_back(event.key);
        }
    }

    return anyInput;
}


