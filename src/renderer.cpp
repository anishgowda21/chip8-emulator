#include "renderer.h"
#include "chip8.h"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <stdexcept>
#include <string>

Renderer::Renderer(int scale) : scale(scale) {
    if (!SDL_CreateWindowAndRenderer("CHIP-8", Chip8::COLS * scale, Chip8::ROWS * scale, 0,
                                     &window, &sdlRenderer)) {
        throw std::runtime_error(std::string("Window failed: ") + SDL_GetError());
    }
}

void Renderer::render(const Chip8::Display &display) {
    SDL_SetRenderDrawColor(sdlRenderer, 255, 255, 255, 255);
    SDL_RenderClear(sdlRenderer);
    SDL_SetRenderDrawColor(sdlRenderer, 0, 0, 0, 255);
    for (int i = 0; i < Chip8::COLS * Chip8::ROWS; i++) {
        if (!display[i]) {
            continue;
        }
        int x = i % Chip8::COLS;
        int y = i / Chip8::COLS;

        SDL_FRect rect{static_cast<float>(x * scale), static_cast<float>(y * scale),
                       static_cast<float>(scale), static_cast<float>(scale)};

        SDL_RenderFillRect(sdlRenderer, &rect);
    }

    SDL_RenderPresent(sdlRenderer);
}

Renderer::~Renderer() {
    SDL_DestroyRenderer(sdlRenderer);
    SDL_DestroyWindow(window);
}
