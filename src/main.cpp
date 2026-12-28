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
CHIP-8 keypad layout:

CHIP-8: 1 2 3 C
        4 5 6 D
        7 8 9 E
        A 0 B F

Keyboard:
        1 2 3 4
        Q W E R
        A S D F
        Z X C V

The key map used in this program is:
CHIP-8  0 1 2 3 4 5 6 7 8 9 A B C D E F
Key     X 1 2 3 Q W E A S D Z C 4 R F V
*/
constexpr SDL_Scancode KEYMAP[16] = {
    SDL_SCANCODE_X, SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3, SDL_SCANCODE_Q, SDL_SCANCODE_W,
    SDL_SCANCODE_E, SDL_SCANCODE_A, SDL_SCANCODE_S, SDL_SCANCODE_D, SDL_SCANCODE_Z, SDL_SCANCODE_C,
    SDL_SCANCODE_4, SDL_SCANCODE_R, SDL_SCANCODE_F, SDL_SCANCODE_V,
};

// Nanoseconds per frame: 60 FPS means 1,000,000,000 / 60 NS per frame.
constexpr Uint64 FRAME_NS = 1'000'000'000 / 60;

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 3 || (argc == 3 && std::string(argv[2]) != "--schip")) {
        std::cerr << "Usage: ./chip8 <rom> [--schip]" << std::endl;
        return 1;
    }

    std::string romPath = argv[1];
    Mode mode = argc == 3 ? Mode::SuperChip : Mode::Chip8;
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    int status = 0;

    try {
        Renderer renderer(15);
        Speaker speaker;
        Chip8 chip8(mode);
        chip8.loadRom(romPath);
        bool running = true;
        while (running) {
            Uint64 start = SDL_GetTicksNS();
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT || (event.type == SDL_EVENT_KEY_DOWN &&
                                                     event.key.scancode == SDL_SCANCODE_ESCAPE)) {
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
            for (int n = 0; n < INSTRUCTIONS_PER_FRAME && !chip8.hasExited(); n++) {
                chip8.step();
            }

            if (chip8.hasExited()) {
                running = false;
            }
            chip8.tickTimers();
            speaker.update(chip8.soundActive());
            renderer.render(chip8);

            // check how long the whole rendring took, If that's less than
            // FRAME_NS, delay only the difference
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