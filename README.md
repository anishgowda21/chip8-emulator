# CHIP-8 Emulator

A small CHIP-8 emulator written in C++ with SDL3 for graphics and sound.

## Build

The Makefile expects SDL3 at `~/playground/ThirdParty/SDL3`. Update `SDL_DIR` in the Makefile if your SDL3 installation is elsewhere.

```sh
make
```

## Run

```sh
./build/chip8 <rom-path>
```

For example:

```sh
./build/chip8 roms/game.ch8
```

## Controls

The CHIP-8 keypad is mapped to the following keyboard keys:

```text
CHIP-8: 1 2 3 C    Keyboard: 1 2 3 4
        4 5 6 D               Q W E R
        7 8 9 E               A S D F
        A 0 B F               Z X C V
```
