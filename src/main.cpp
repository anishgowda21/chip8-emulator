#include "chip8.h"
#include "renderer.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_main.h>
#include <exception>
#include <iostream>

constexpr int INSTRUCTIONS_PER_FRAME = 10;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: ./chip8 <Rom path>" << std::endl;
        return 1;
    }

    std::string romPath = argv[1];

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    int status = 0;

    try {
        Renderer renderer(15);
        Chip8 chip8;
        chip8.loadRom(romPath);
        bool running = true;
        while (running) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    running = false;
                }
            }
            for (int n = 0; n < INSTRUCTIONS_PER_FRAME; n++) {
                chip8.step();
            }
            renderer.render(chip8.display());
            SDL_Delay(16);
        }
    } catch (const std::exception &e) {
        SDL_Log("%s", e.what());
        status = 1;
    }

    SDL_Quit();
    return status;
}