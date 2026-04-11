#include "colors.hpp"

namespace c4game{
    const Color Color::get(Colors color) noexcept{
        for(size_t i = 0; i < 17; i++)
            if(COLORS_ARRAY[i].color == color) return COLORS_ARRAY[i];            
        return COLORS_ARRAY[0];
    }
    const char* Color::getDefaultColors() noexcept{
        return "\x1B[0m";
    }
}