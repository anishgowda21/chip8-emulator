#include "renderer.h"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <stdexcept>
#include <string>

Renderer::Renderer(int scale) : scale(scale) {
    if (!SDL_CreateWindowAndRenderer("CHIP-8", COLS * scale, ROWS * scale, 0,
                                     &window, &sdlRenderer)) {
        throw std::runtime_error(std::string("Window failed: ") + SDL_GetError());
    }
}

bool Renderer::setPixel(int x, int y) {
    // cpp % can be negetive so this also this is faster then using %
    // And doing this handle overflow and underflow of x and y
    x &= COLS - 1;
    y &= ROWS - 1;

    // row maj order so each row is stored completw one after another
    // so the y * COLS skips that many rows and x moves along the current row.
    int index = x + y * COLS;
    display[index] = !display[index];
    return !display[index];
}

void Renderer::clear() {
    display.fill(false);
}

void Renderer::render() {
    SDL_SetRenderDrawColor(sdlRenderer, 255, 255, 255, 255);
    SDL_RenderClear(sdlRenderer);
    SDL_SetRenderDrawColor(sdlRenderer, 0, 0, 0, 255);
    for (int i = 0; i < COLS * ROWS; i++) {
        if (!display[i]) {
            continue;
        }
        int x = i % COLS;
        int y = i / COLS;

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
