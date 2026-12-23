#include "chip8.h"
#include <algorithm>
#include <fstream>
#include <ios>
#include <stdexcept>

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

void Chip8::loadRom(const std::string &path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Cannot open ROM: " + path);
    }

    std::streamsize size = file.tellg();

    if (size < 0 || static_cast<std::size_t>(size) > (memory.size() - 0x200)) {
        throw std::runtime_error("ROM too large");
    }

    file.seekg(0);

    /*
    File streams were designed around text, so std::ifstream works in char.
    In C++, char is also allowed to access the bytes of any object, so this cast is safe.
    */
    if (!file.read(reinterpret_cast<char *>(memory.data() + 0x200), size)) {
        throw std::runtime_error("Failed to read ROM: " + path);
    }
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