#pragma once
#include <SDL2/SDL.h>
#include "constants.h"
#include <array>

class Display {
    public:
        Display();
        ~Display();
        void draw(std::array<uint32_t, WIDTH * HEIGHT>);

    private:
        SDL_Window* window = nullptr;
        SDL_Renderer* renderer = nullptr;
        SDL_Texture* texture = nullptr;

};
