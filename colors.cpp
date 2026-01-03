#include "colors.hpp"
#include "c4string.hpp"

namespace c4game{
    namespace colors{        
        BGColors currentBGColor = BGColors::none;
        TextColors currentTextColor = TextColors::none;
        c4string setBGColor(BGColors color){
            currentBGColor = color;
            return ("\x1B[" + to_string(static_cast<int>(color)) + "m");
        }        
        c4string setTextColor(TextColors color){
            currentTextColor = color;
            return ("\x1B[" + to_string(static_cast<int>(color)) + "m");
        }
        c4string resetTerminalColors(){
            currentBGColor = BGColors::none;
            currentTextColor = TextColors::none;
            return ("\x1B[0m");
        }
        c4string getColorName(TextColors color){
            switch (color){
                case TextColors::none:
                    return "None";
                case TextColors::black:
                    return "Black";
                case TextColors::red:
                    return "Red";
                case TextColors::green:
                    return "Green";
                case TextColors::yellow:
                    return "Yellow";
                case TextColors::blue:
                    return "Blue";
                case TextColors::magenta:
                    return "Magenta";
                case TextColors::cyan:
                    return "Cyan";
                case TextColors::white:
                    return "White";
                case TextColors::bright_black:
                    return "Bright Black";
                case TextColors::bright_red:
                    return "Bright Red";
                case TextColors::bright_green:
                    return "Bright Green";
                case TextColors::bright_yellow:
                    return "Bright Yellow";
                case TextColors::bright_blue:
                    return "Bright Blue";
                case TextColors::bright_magenta:
                    return "Bright Magenta";
                case TextColors::bright_cyan:
                    return "Bright Cyan";
                case TextColors::bright_white:
                    return "Bright White";
                default:
                    return "";
            }
        }
    c4string getColorName(BGColors color){
            switch (color){
                case BGColors::none:
                    return "None";
                case BGColors::black:
                    return "Black";
                case BGColors::red:
                    return "Red";
                case BGColors::green:
                    return "Green";
                case BGColors::yellow:
                    return "Yellow";
                case BGColors::blue:
                    return "Blue";
                case BGColors::magenta:
                    return "Magenta";
                case BGColors::cyan:
                    return "Cyan";
                case BGColors::white:
                    return "White";
                case BGColors::bright_black:
                    return "Bright Black";
                case BGColors::bright_red:
                    return "Bright Red";
                case BGColors::bright_green:
                    return "Bright Green";
                case BGColors::bright_yellow:
                    return "Bright Yellow";
                case BGColors::bright_blue:
                    return "Bright Blue";
                case BGColors::bright_magenta:
                    return "Bright Magenta";
                case BGColors::bright_cyan:
                    return "Bright Cyan";
                case BGColors::bright_white:
                    return "Bright White";
                default:
                    return "";
            }
        }
    }
}