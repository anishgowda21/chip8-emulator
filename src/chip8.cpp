#include "chip8.h"
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <ios>
#include <random>
#include <stdexcept>

std::mt19937 rng{std::random_device{}()};
std::uniform_int_distribution<int> dist{0, 255};

namespace {
/*
    sprites where each byte is one row of 8 pixels.
    so 1 bit is a pixel drawn and a 0 bit is left blank
    Only the left 4 bits are used, which is why every byte ends in 0.
    each character is 5 bytes so 8×5 bits are stored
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
constexpr int BIG_FONT_START = FONT.size();

// 0–9 (10) chars and each of size 8×10 (we use both high and low end here)
// Insted of 5 rows per 0-F we will take 10 rows for 0-9
// Each digit is 10 bytes and uses the full 8×10
constexpr std::array<std::uint8_t, 100> BIG_FONT = {
    0xFF, 0xFF, 0xC3, 0xC3, 0xC3, 0xC3, 0xC3, 0xC3, 0xFF, 0xFF, // 0
    0x18, 0x78, 0x78, 0x18, 0x18, 0x18, 0x18, 0x18, 0xFF, 0xFF, // 1
    0xFF, 0xFF, 0x03, 0x03, 0xFF, 0xFF, 0xC0, 0xC0, 0xFF, 0xFF, // 2
    0xFF, 0xFF, 0x03, 0x03, 0xFF, 0xFF, 0x03, 0x03, 0xFF, 0xFF, // 3
    0xC3, 0xC3, 0xC3, 0xC3, 0xFF, 0xFF, 0x03, 0x03, 0x03, 0x03, // 4
    0xFF, 0xFF, 0xC0, 0xC0, 0xFF, 0xFF, 0x03, 0x03, 0xFF, 0xFF, // 5
    0xFF, 0xFF, 0xC0, 0xC0, 0xFF, 0xFF, 0xC3, 0xC3, 0xFF, 0xFF, // 6
    0xFF, 0xFF, 0x03, 0x03, 0x06, 0x0C, 0x18, 0x18, 0x18, 0x18, // 7
    0xFF, 0xFF, 0xC3, 0xC3, 0xFF, 0xFF, 0xC3, 0xC3, 0xFF, 0xFF, // 8
    0xFF, 0xFF, 0xC3, 0xC3, 0xFF, 0xFF, 0x03, 0x03, 0xFF, 0xFF, // 9
};

[[noreturn]] void unknownOpcode(std::uint16_t opcode, int address) {
    char msg[64];
    std::snprintf(msg, sizeof(msg), "Unknown opcode %04X at %03X", opcode, address);
    throw std::runtime_error(msg);
}
} // namespace

Chip8::Chip8(Mode mode) : mode(mode) {
    std::copy(FONT.begin(), FONT.end(), memory.begin());
    std::copy(BIG_FONT.begin(), BIG_FONT.end(), memory.begin() + BIG_FONT_START);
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
    In C++, char is also allowed to access the bytes of any object, so this cast
    is safe.
    */
    if (!file.read(reinterpret_cast<char *>(memory.data() + 0x200), size)) {
        throw std::runtime_error("Failed to read ROM: " + path);
    }
}

void Chip8::step() {
    if (pc + 1u >= memory.size()) {
        throw std::runtime_error("PC out of range");
    }

    /*
    Each instruction is 2 bytes for example 00E0,1NNN....
    but our array only holds info of 1 byte per index
    eg: memory[0x200] = 0x00, memory[0x201] = 0xE0 (00E0)
    thats why the leftshifting of current pc and or with next one
    */
    std::uint16_t opcode = (memory[pc] << 8) | memory[pc + 1];
    pc += 2;

    /*
    Label the four hex digits of the opcode, using D125 as an example:
    opcode      D  1  2  5
                │  │  │  └─ N
                │  │  └──── Y
                │  └─────── X
                └────────── instruction type
    The bits are the same; the instruction decides how to group them. either as
    X,Y,N or KK or NNN
    */

    int x = (opcode & 0x0F00) >> 8;
    int y = (opcode & 0x00F0) >> 4;
    int n = opcode & 0x000F;
    int nn = opcode & 0x00FF;
    int nnn = opcode & 0x0FFF;

    switch (opcode & 0xF000) {
    case 0x0000:
        if (opcode == 0x00E0) {
            pixels.fill(false);
        } else if (opcode == 0x00EE) {
            if (sp == 0) {
                throw std::runtime_error("Stack underflow");
            }
            pc = stack[--sp];
        } else if (mode == Mode::SuperChip) {
            if ((opcode & 0xFFF0) == 0x00C0) {
                scrollDown(n);
            } else if (opcode == 0x00FB) {
                scrollRight();
            } else if (opcode == 0x00FC) {
                scrollLeft();
            } else if (opcode == 0x00FD) {
                exited = true;
                pc -= 2; // stay here if step() is called again
            } else if (opcode == 0x00FE || opcode == 0x00FF) {
                highres = opcode == 0x00FF;
                pixels.fill(false);
            } else {
                unknownOpcode(opcode, pc - 2);
            }
        } else {
            unknownOpcode(opcode, pc - 2);
        }
        break;
    case 0x1000:
        pc = nnn;
        break;
    case 0x2000:
        if (sp >= stack.size()) {
            throw std::runtime_error("Stack overflow");
        }
        stack[sp++] = pc;
        pc = nnn;
        break;
    case 0x3000:
        if (v[x] == nn) {
            pc += 2;
        }
        break;
    case 0x4000:
        if (v[x] != nn) {
            pc += 2;
        }
        break;
    case 0x5000:
        if (n != 0) {
            unknownOpcode(opcode, pc - 2);
        }
        if (v[x] == v[y]) {
            pc += 2;
        }
        break;
    case 0x6000:
        v[x] = nn;
        break;
    case 0x7000:
        v[x] += nn;
        break;
    case 0x8000: {
        switch (n) {
        case 0x0:
            v[x] = v[y];
            break;
        case 0x1:
            v[x] = v[x] | v[y];
            if (mode == Mode::Chip8)
                v[0xF] = 0;
            break;
        case 0x2:
            v[x] = v[x] & v[y];
            if (mode == Mode::Chip8)
                v[0xF] = 0;
            break;
        case 0x3:
            v[x] = v[x] ^ v[y];
            if (mode == Mode::Chip8)
                v[0xF] = 0;
            break;
        case 0x4: {
            int sum = v[x] + v[y];
            v[x] = sum & 0xFF;
            v[0xF] = sum > 0xFF;
            break;
        }
        case 0x5: {
            int flag = v[x] >= v[y];
            v[x] = v[x] - v[y];
            v[0xF] = flag;
            break;
        }
        case 0x6: {
            if (mode == Mode::Chip8)
                v[x] = v[y];
            int flag = v[x] & 1;
            v[x] = v[x] >> 1;
            v[0xF] = flag;
            break;
        }
        case 0x7: {
            int flag = v[y] >= v[x];
            v[x] = v[y] - v[x];
            v[0xF] = flag;
            break;
        }
        case 0xE: {
            if (mode == Mode::Chip8)
                v[x] = v[y];
            int flag = v[x] >> 7;
            v[x] = v[x] << 1;
            v[0xF] = flag;
            break;
        }
        default:
            unknownOpcode(opcode, pc - 2);
        }
        break;
    }
    case 0x9000:
        if (n != 0) {
            unknownOpcode(opcode, pc - 2);
        }
        if (v[x] != v[y]) {
            pc += 2;
        }
        break;
    case 0xA000:
        i = nnn;
        break;
    case 0xB000:
        pc = nnn + (mode == Mode::SuperChip ? v[x] : v[0]);
        break;
    case 0xC000:
        v[x] = dist(rng) & nn;
        break;
    case 0xD000: {
        // Chip8 can draw only one sprite per frame
        if (mode == Mode::Chip8) {
            if (drewThisFrame) {
                pc -= 2; // try again next frame
                break;
            }
            drewThisFrame = true;
        }

        /*
        So in normal chip8 drawing instruction will carry x,y and n where n is
        the height of the sprite being drawn in pixels and width will be always
        8 pixels, but superchip will include the above with one more special
        instruction where if n is 0 draw a 16x16 sprite at given x y
        */
        bool big = mode == Mode::SuperChip && n == 0;
        int rows = big ? 16 : n;
        int cols = big ? 16 : 8;

        int startX = v[x] & (width() - 1);
        int startY = v[y] & (height() - 1);
        /*
        collision flag:
        Basically it turns on if any lit pixel gets off, games use it to detect
        hits, such as a bullet touching an enemy.
        */
        v[0xF] = 0;

        for (int row = 0; row < rows && startY + row < height(); row++) {
            /*
            Big sprites have 2 bytes per row, hence 2 * row: row 0 uses bytes 0
            and 1, row 1 uses bytes 2 and 3, and so on

            we use left shift here cause we are string things in a 16 bit int
            now so we have 2 8 bit space at hands so inital byte will land in
            far right so we shift it to left and then and with another byte to
            make a 16 bit no

            but for normal mode just take one ans shift it to left

            bits = [ slots for pixels 0-7 ] [ slots for pixels 8-15 ]
            byte 0xF0, no shift:   00000000 11110000
            byte 0xF0, << 8:       11110000 00000000

            first << 8     0xAB00
            second         0x00CD
            combined       0xABCD
            */
            std::uint16_t bits = big ? (memory.at(i + 2 * row) << 8) | memory.at(i + 2 * row + 1)
                                     : memory.at(i + row) << 8;

            for (int col = 0; col < cols && startX + col < width(); col++) {
                // This is just moving a bit from left to right checking if that
                // col position need to be filled
                if ((bits & (0x8000 >> col)) && setPixel(startX + col, startY + row)) {
                    v[0xF] = 1;
                }
            }
        }
        break;
    }
    case 0xE000: {
        if (nn == 0x9E) {
            if (keys[v[x] & 0xF]) {
                pc += 2;
            }
        } else if (nn == 0xA1) {
            if (!keys[v[x] & 0xF]) {
                pc += 2;
            }
        } else {
            unknownOpcode(opcode, pc - 2);
        }
        break;
    }
    case 0xF000: {
        switch (nn) {
        case 0x07:
            v[x] = delayTimer;
            break;
        case 0x0A: {
            if (waitingKey < 0) {
                for (int k = 0; k < 16; k++) {
                    if (keys[k]) {
                        waitingKey = k;
                        break;
                    }
                }
                pc -= 2;
            } else if (keys[waitingKey]) {
                pc -= 2;
            } else {
                v[x] = waitingKey;
                waitingKey = -1;
            }
            break;
        }
        case 0x15:
            delayTimer = v[x];
            break;
        case 0x18:
            soundTimer = v[x];
            break;
        case 0x1E:
            i += v[x];
            break;
        case 0x29:
            // VX will have what to draw ans we just get its address
            i = (v[x] & 0x0F) * 5;
            break;
        case 0x30: {
            // Point I at the big font sprite for the digit in VX.
            if (mode != Mode::SuperChip)
                unknownOpcode(opcode, pc - 2);
            int digit = v[x] & 0xF;
            if (digit <= 9) {
                i = BIG_FONT_START + digit * 10;
            }
            break;
        }
        case 0x33:
            memory.at(i) = v[x] / 100;
            memory.at(i + 1) = (v[x] / 10) % 10;
            memory.at(i + 2) = v[x] % 10;
            break;
        case 0x55:
            for (int k = 0; k <= x; k++) {
                memory.at(i + k) = v[k];
            }
            if (mode == Mode::Chip8)
                i += x + 1;
            break;
        case 0x65:
            for (int k = 0; k <= x; k++) {
                v[k] = memory.at(i + k);
            }
            if (mode == Mode::Chip8)
                i += x + 1;
            break;
        case 0x75:
            if (mode != Mode::SuperChip) {
                unknownOpcode(opcode, pc - 2);
            }
            std::copy(v.begin(), v.begin() + x + 1, flags.begin());
            break;
        case 0x85:
            if (mode != Mode::SuperChip) {
                unknownOpcode(opcode, pc - 2);
            }
            std::copy(flags.begin(), flags.begin() + x + 1, v.begin());
            break;
        default:
            unknownOpcode(opcode, pc - 2);
        }
        break;
    }
    default:
        unknownOpcode(opcode, pc - 2);
    }
}

void Chip8::scrollDown(int lines) {
    int w = width();
    for (int y = height() - 1; y >= 0; y--) {
        for (int x = 0; x < w; x++) {
            // from whole down to top left to right take each pixel

            //  ( y >= lines) if we have not moved down certain lines that means
            //  the whole row will be off

            // pixels[x + (y - lines) * w] if we scroll down suffient lines then
            // move whatever that much line top to bottom as same

            pixels[x + y * w] = y >= lines && pixels[x + (y - lines) * w];
        }
    }
}

void Chip8::scrollRight() {
    int w = width();

    for (int y = 0; y < height(); y++) {
        for (int x = w - 1; x >= 0; x--) {
            // Super chip basically says it left right scroll is alwayas 4
            // pixels
            pixels[x + y * w] = x >= 4 && pixels[x - 4 + y * w];
        }
    }
}

void Chip8::scrollLeft() {
    int w = width();

    for (int y = 0; y < height(); y++) {
        for (int x = 0; x < w; x++) {
            // Super chip basically says it left right scroll is alwayas 4
            // pixels
            pixels[x + y * w] = x + 4 < w && pixels[x + 4 + y * w];
        }
    }
}

void Chip8::setKey(int key, bool down) {
    keys.at(key) = down;
}

void Chip8::tickTimers() {
    if (delayTimer > 0)
        delayTimer--;
    if (soundTimer > 0)
        soundTimer--;
    drewThisFrame = false;
}

bool Chip8::setPixel(int x, int y) {
    // row maj order so each row is stored completw one after another
    // so the y * width() skips that many rows and x moves along the current
    // row.
    int index = x + y * width();
    pixels[index] = !pixels[index];
    return !pixels[index];
}