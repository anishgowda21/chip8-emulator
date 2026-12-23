#include "renderer.h"
#include "SDL3/SDL_error.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include <stdexcept>
#include <string>

Renderer::Renderer(int scale) : scale(scale) {
  if (!SDL_CreateWindowAndRenderer("CHIP-*", COLS * scale, ROWS * scale, 0,
                                   &window, &sdlRenderer)) {
    throw std::runtime_error(std::string("Window failed: ") + SDL_GetError());
  }
}

Renderer::~Renderer() {
  SDL_DestroyRenderer(sdlRenderer);
  SDL_DestroyWindow(window);
}