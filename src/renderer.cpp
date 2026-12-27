#include "renderer.h"
#include "chip8.h"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <stdexcept>
#include <string>

Renderer::Renderer(int scale) : scale(scale) {
    if (!SDL_CreateWindowAndRenderer("CHIP-8", Chip8::COLS * scale,
                                     Chip8::ROWS * scale, 0, &window,
                                     &sdlRenderer)) {
        throw std::runtime_error(std::string("Window failed: ") +
                                 SDL_GetError());
    }
}

void Renderer::render(const Chip8 &chip8) {
    float cell = static_cast<float>(Chip8::COLS * scale) / chip8.width();

    SDL_SetRenderDrawColor(sdlRenderer, 0, 0, 0, 255);
    SDL_RenderClear(sdlRenderer);
    SDL_SetRenderDrawColor(sdlRenderer, 0, 255, 100, 255);
    for (int i = 0; i < chip8.width() * chip8.height(); i++) {
        if (!chip8.display()[i]) {
            continue;
        }
        // reverse of  index = row * width + col;
        int col = i % chip8.width(); // which column (position within the row)
        int row =
            i / chip8.width();   // which row (number of full rows before it)
        float left = col * cell; // where the square starts on screen
        float top = row * cell;

        SDL_FRect rect{left, top, cell, cell};

        SDL_RenderFillRect(sdlRenderer, &rect);
    }

    SDL_RenderPresent(sdlRenderer);
}

Renderer::~Renderer() {
    SDL_DestroyRenderer(sdlRenderer);
    SDL_DestroyWindow(window);
}
