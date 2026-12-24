#include "chip8.h"
#include "renderer.h"
#include "speaker.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_timer.h>
#include <exception>
#include <iostream>

constexpr int INSTRUCTIONS_PER_FRAME = 10;
/*
CHIP-8        Keyboard
1 2 3 C       1 2 3 4
4 5 6 D       Q W E R
7 8 9 E       A S D F
A 0 B F       Z X C V
position in the array = CHIP-8 key
*/
constexpr SDL_Scancode KEYMAP[16] = {
    SDL_SCANCODE_X,
    SDL_SCANCODE_1,
    SDL_SCANCODE_2,
    SDL_SCANCODE_3,
    SDL_SCANCODE_Q,
    SDL_SCANCODE_W,
    SDL_SCANCODE_E,
    SDL_SCANCODE_A,
    SDL_SCANCODE_S,
    SDL_SCANCODE_D,
    SDL_SCANCODE_Z,
    SDL_SCANCODE_C,
    SDL_SCANCODE_4,
    SDL_SCANCODE_R,
    SDL_SCANCODE_F,
    SDL_SCANCODE_V,
};

// Nano seconds per frame, so when we need 60FPS that means each frame gets 1'000'000'000 / 60 NS.
constexpr Uint64 FRAME_NS = 1'000'000'000 / 60;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: ./chip8 <Rom path>" << std::endl;
        return 1;
    }

    std::string romPath = argv[1];

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    int status = 0;

    try {
        Renderer renderer(15);
        Speaker speaker;
        Chip8 chip8(Mode::SuperChip);
        chip8.loadRom(romPath);
        bool running = true;
        while (running) {
            Uint64 start = SDL_GetTicksNS();
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    running = false;
                }
                if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) {
                    for (int k = 0; k < 16; k++) {
                        if (event.key.scancode == KEYMAP[k]) {
                            chip8.setKey(k, event.type == SDL_EVENT_KEY_DOWN);
                        }
                    }
                }
            }
            for (int n = 0; n < INSTRUCTIONS_PER_FRAME; n++) {
                chip8.step();
            }
            chip8.tickTimers();
            speaker.update(chip8.soundActive());
            renderer.render(chip8);

            // check how long the whole rendring took, If that's less than FRAME_NS, delay only the difference
            Uint64 elapsed = SDL_GetTicksNS() - start;
            if (elapsed < FRAME_NS) {
                SDL_DelayNS(FRAME_NS - elapsed);
            }
        }
    } catch (const std::exception &e) {
        SDL_Log("%s", e.what());
        status = 1;
    }

    SDL_Quit();
    return status;
}