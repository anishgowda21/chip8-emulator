#pragma once

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <array>

class Renderer {
  public:
    static constexpr int COLS = 64;
    static constexpr int ROWS = 32;

    explicit Renderer(int scale); // Disable implicit type conversion
    ~Renderer();
    Renderer(const Renderer &) =
        delete; // To specifically disallow cpp to create copy constructor.
                // Renderer r1(2); or Renderer r2 = r1;
    Renderer &
    operator=(const Renderer &) = delete; // disallow copy assignment operator,
                                          //  Renderer r1(2);
                                          // Rendererr2(3); r2 = r1;

    bool isReady() const;        // const means wont modify obj state
    bool setPixel(int x, int y); // true if a pixel was erased
    void clear();
    void render();

  private:
    int scale;
    SDL_Window *window = nullptr;
    SDL_Renderer *sdlRenderer = nullptr;
    std::array<bool, COLS * ROWS> display{};
};
