# CHIP-8 Emulator

A small CHIP-8/SuperCHIP emulator written in C++17 with SDL3 for graphics and sound.

It passes the [Timendus CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite).

## Build

The Makefile expects SDL3 at `~/playground/ThirdParty/SDL3`. Update `SDL_DIR` in the Makefile if your SDL3 installation is elsewhere.

```sh
make
```

## Run

```sh
./build/chip8 <rom-path>
./build/chip8 <rom-path> --schip
```

For example:

```sh
./build/chip8 roms/game.ch8
```

The optional `--schip` flag enables SuperCHIP mode. CHIP-8 mode is used by default.

## Controls

The CHIP-8 keypad is mapped to the following keyboard keys:

```text
CHIP-8: 1 2 3 C    Keyboard: 1 2 3 4
        4 5 6 D               Q W E R
        7 8 9 E               A S D F
        A 0 B F               Z X C V
```
