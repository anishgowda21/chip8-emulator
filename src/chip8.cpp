#include "chip8.h"
#include <algorithm>

namespace {
/*
    sprites where each byte is one row of 8 pixels.
    so 1 bit is a pixel drawn and a 0 bit is left blank
    Only the left 4 bits are used, which is why every byte ends in 0.

    so
    1 array element = 1 byte = one row of 8 pixels
    5 elements = one sprite, such as the digit 0

    ex: 0
    0xF0    1111 0000    ████
    0x90    1001 0000    █  █
    0x90    1001 0000    █  █
    0x90    1001 0000    █  █
    0xF0    1111 0000    ████

    0x20    0010 0000      █
    0x60    0110 0000     ██
    0x20    0010 0000      █
    0x20    0010 0000      █
    0x70    0111 0000     ███

*/
constexpr std::array<std::uint8_t, 80> FONT = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};
} // namespace

Chip8::Chip8() {
    std::copy(FONT.begin(), FONT.end(), memory.begin());
}

bool Chip8::setPixel(int x, int y) {
    // cpp % can be negetive so this also this is faster then using %
    // And doing this handle overflow and underflow of x and y
    x &= COLS - 1;
    y &= ROWS - 1;

    // row maj order so each row is stored completw one after another
    // so the y * COLS skips that many rows and x moves along the current row.
    int index = x + y * COLS;
    pixels[index] = !pixels[index];
    return !pixels[index];
}