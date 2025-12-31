#include "colors.hpp"
#include "c4string.hpp"

namespace c4game{
    namespace colors{        
        BGColors currentBGColor = BGColors::none;
        TextColors currentTextColor = TextColors::none;
        c4string setBGColor(BGColors color){
            currentBGColor = color;
            return c4string("\x1B[" + std::to_string(static_cast<int>(color)) + "m");
        }        
        c4string setTextColor(TextColors color){
            currentTextColor = color;
            return c4string("\x1B[" + std::to_string(static_cast<int>(color)) + "m");
        }
        c4string resetTerminalColors(){
            currentBGColor = BGColors::none;
            currentTextColor = TextColors::none;
            return c4string("\x1B[0m");
        }
        c4string getColorName(TextColors color){
            switch (color){
                case TextColors::none:
                    return c4string("None");
                case TextColors::black:
                    return c4string("Black");
                case TextColors::red:
                    return c4string("Red");
                case TextColors::green:
                    return c4string("Green");
                case TextColors::yellow:
                    return c4string("Yellow");
                case TextColors::blue:
                    return c4string("Blue");
                case TextColors::magenta:
                    return c4string("Magenta");
                case TextColors::cyan:
                    return c4string("Cyan");
                case TextColors::white:
                    return c4string("White");
                case TextColors::bright_black:
                    return c4string("Bright Black");
                case TextColors::bright_red:
                    return c4string("Bright Red");
                case TextColors::bright_green:
                    return c4string("Bright Green");
                case TextColors::bright_yellow:
                    return c4string("Bright Yellow");
                case TextColors::bright_blue:
                    return c4string("Bright Blue");
                case TextColors::bright_magenta:
                    return c4string("Bright Magenta");
                case TextColors::bright_cyan:
                    return c4string("Bright Cyan");
                case TextColors::bright_white:
                    return c4string("Bright White");
                default:
                    return c4string("");
            }
        }
        c4string getColorName(BGColors color){
            switch (color){
                case BGColors::none:
                    return c4string("None");
                case BGColors::black:
                    return c4string("Black");
                case BGColors::red:
                    return c4string("Red");
                case BGColors::green:
                    return c4string("Green");
                case BGColors::yellow:
                    return c4string("Yellow");
                case BGColors::blue:
                    return c4string("Blue");
                case BGColors::magenta:
                    return c4string("Magenta");
                case BGColors::cyan:
                    return c4string("Cyan");
                case BGColors::white:
                    return c4string("White");
                case BGColors::bright_black:
                    return c4string("Bright Black");
                case BGColors::bright_red:
                    return c4string("Bright Red");
                case BGColors::bright_green:
                    return c4string("Bright Green");
                case BGColors::bright_yellow:
                    return c4string("Bright Yellow");
                case BGColors::bright_blue:
                    return c4string("Bright Blue");
                case BGColors::bright_magenta:
                    return c4string("Bright Magenta");
                case BGColors::bright_cyan:
                    return c4string("Bright Cyan");
                case BGColors::bright_white:
                    return c4string("Bright White");
                default:
                    return c4string("");
            }
        }
    }
}