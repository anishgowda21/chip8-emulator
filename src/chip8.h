#pragma once
#include <array>

enum class Mode { Chip8, SuperChip };

class Chip8 {
  public:
    static constexpr int COLS = 64;
    static constexpr int ROWS = 32;
    static constexpr int MAX_COLS = 128;
    static constexpr int MAX_ROWS = 64;
    using Display = std::array<bool, MAX_COLS * MAX_ROWS>;

    explicit Chip8(Mode mode);

    int width() const { return highres ? MAX_COLS : COLS; }

    int height() const { return highres ? MAX_ROWS : ROWS; }
    void loadRom(const std::string &path);
    void step();       // runs one instruction
    void tickTimers(); // call 60 times a second
    void setKey(int key, bool down);
    const Display &display() const { return pixels; }
    bool soundActive() const { return soundTimer > 0; }
    bool hasExited() const { return exited; }

  private:
    bool setPixel(int x, int y);
    void scrollDown(int lines);
    void scrollRight();
    void scrollLeft();

    Mode mode;
    bool highres = false;
    bool drewThisFrame = false;
    Display pixels{};
    int waitingKey = -1;
    bool exited = false;

    std::array<std::uint8_t, 4096> memory{}; // 4KB Memory
    std::array<std::uint8_t, 16> v{};        // general-purpose variable registers
    std::array<std::uint8_t, 16> flags{};
    std::array<std::uint16_t, 16> stack{};
    std::array<bool, 16> keys{};
    std::uint16_t i = 0;      // 16-bit index register
    std::uint16_t pc = 0x200; // Program counter
    std::uint8_t sp = 0;      // stack pointer
    std::uint8_t delayTimer = 0;
    std::uint8_t soundTimer = 0;
};
