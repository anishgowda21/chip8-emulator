#include "renderer.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_main.h>
#include <exception>

int main(int argc, char *argv[]) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return 1;
  }

  int status = 0;

  try {
    Renderer renderer(10);
  } catch (const std::exception &e) {
    SDL_Log("%s", e.what());
    status = 1;
  }

  SDL_Quit();
  return status;
}