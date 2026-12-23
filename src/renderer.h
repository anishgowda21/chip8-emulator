#pragma once
#include "chip8.h"
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <array>

class Renderer {
  public:
    explicit Renderer(int scale); // Disable implicit type conversion
    ~Renderer();
    Renderer(const Renderer &) = delete; // To specifically disallow cpp to create copy constructor.
                                         // Renderer r1(2); or Renderer r2 = r1;

    Renderer &operator=(const Renderer &) = delete; // disallow copy assignment operator,
                                                    //  Renderer r1(2);
                                                    // Rendererr2(3); r2 = r1;

    bool isReady() const; // const means wont modify obj state
    void render(const Chip8::Display &display);

  private:
    int scale;
    SDL_Window *window = nullptr;
    SDL_Renderer *sdlRenderer = nullptr;
};
