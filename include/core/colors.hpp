#pragma once

#include <cstddef>

namespace c4game{
    //declarations
    enum struct Colors{
        none,
        black,
        red,
        green,
        yellow,
        blue,
        magenta,
        cyan,
        white,
        bright_black,
        bright_red,
        bright_green,
        bright_yellow,
        bright_blue,
        bright_magenta,
        bright_cyan,
        bright_white
    };
    struct Color{
        const char* name;
        Colors color;
        const char* FontColor;
        const char* BackColor;

        static const Color get(Colors color) noexcept;
        static const char* getDefaultColors() noexcept;
    };
    constexpr Color COLORS_ARRAY[17] = {
        {"None", Colors::none, "\x1B[39m", "\x1B[49m"},
        {"Black", Colors::black, "\x1B[30m", "\x1B[40m"},
        {"Red", Colors::red, "\x1B[31m", "\x1B[41m"},
        {"Green", Colors::green, "\x1B[32m", "\x1B[42m"},
        {"Yellow", Colors::yellow, "\x1B[33m", "\x1B[43m"},
        {"Blue", Colors::blue, "\x1B[34m", "\x1B[44m"},
        {"Magenta", Colors::magenta, "\x1B[35m", "\x1B[45m"},
        {"Cyan", Colors::cyan, "\x1B[36m", "\x1B[46m"},
        {"White", Colors::white, "\x1B[37m", "\x1B[47m"},
        {"Bright Black", Colors::bright_black, "\x1B[90m", "\x1B[100m"},
        {"Bright Red", Colors::bright_red, "\x1B[91m", "\x1B[101m"},
        {"Bright Green", Colors::bright_green, "\x1B[92m", "\x1B[102m"},
        {"Bright Yellow", Colors::bright_yellow, "\x1B[93m", "\x1B[103m"},
        {"Bright Blue", Colors::bright_blue, "\x1B[94m", "\x1B[104m"},
        {"Bright Magenta", Colors::bright_magenta, "\x1B[95m", "\x1B[105m"},
        {"Bright Cyan", Colors::bright_cyan, "\x1B[96m", "\x1B[106m"},
        {"Bright White", Colors::bright_white, "\x1B[97m", "\x1B[107m"}
    };
    const Colors DEFAULT_BOARD_COLOR = Colors::blue;
    const Colors DEFAULT_PLAYERS_COLORS[2] = {Colors::red, Colors::yellow};
}