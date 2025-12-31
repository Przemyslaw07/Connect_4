#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <iostream>

#ifdef _WIN32
    #include <conio.h>
    #define ENTERKEY 13
#else
    #include <termios.h>
    #include <unistd.h>
    #define ENTERKEY 10
#endif

#include <concepts>
#include <type_traits>
#include <utility>
#include <functional>

#define DEFINE_KEYS_AMOUNT 13

namespace c4game{
    namespace terminalController{
        enum struct Keys{
            key_0 = 48,
            key_1 = 49, 
            key_2 = 50,
            key_3 = 51, 
            key_4 = 52,
            key_5 = 53, 
            key_6 = 54,
            key_7 = 55, 
            key_8 = 56,
            key_9 = 57, 
            key_Enter = ENTERKEY,
            key_Esc = 27, 
            key_Space = 32
        };
        struct KeysOption{
            std::vector<Keys> keys;
            std::string message;
        };
        struct KeysOptionWithCondition : public KeysOption{
            std::function<bool(Keys)> checkConditionFunction;
            std::string* falseConditionMessage;
        };
        void clearTerminal();
        namespace input{
            Keys getKey(const std::vector<Keys>* acceptedKeys, const std::string* message, bool clearConsole);
            Keys getKeyOption(const std::vector<KeysOption>& keysOptions, const std::string* message, bool clearConsole);
            Keys getKeyOptionWithCondition(const std::vector<KeysOptionWithCondition>& keysOptions, const std::string* message, bool clearConsole);
        }
        namespace output{
            void print(std::string message, bool clearTerminal = false);
        }
        namespace colors{
            enum struct TextColors : int{
                none = 39,
                black = 30,
                red = 31,
                green = 32,
                yellow = 33,
                blue = 34,
                magenta = 35,
                cyan = 36,
                white = 37,
                bright_black = 90,
                bright_red = 91,
                bright_green = 92,
                bright_yellow = 93,
                bright_blue = 94,
                bright_magenta = 95,
                bright_cyan = 96,
                bright_white = 97
            };
            enum struct BGColors : int{
                none = 49,
                black = 40,
                red = 41,
                green = 42,
                yellow = 43,
                blue = 44,
                magenta = 45,
                cyan = 46,
                white = 47,
                bright_black = 100,
                bright_red = 101,
                bright_green = 102,
                bright_yellow = 103,
                bright_blue = 104,
                bright_magenta = 105,
                bright_cyan = 106,
                bright_white = 107
            };
            constexpr BGColors BOARD_BGCOLOR = BGColors::blue; 
            constexpr BGColors PLAYERS_BGCOLORS[]{
                BGColors::red, BGColors::green, BGColors::yellow, BGColors::magenta, BGColors::cyan, 
                BGColors::bright_red, BGColors::bright_green, BGColors::bright_yellow, BGColors::bright_magenta, BGColors::bright_cyan
            };
            inline std::string setBGColor(BGColors color){
                return std::string("\x1B[" + std::to_string(static_cast<int>(color)) + "m");
            }
            inline std::string setTextColor(TextColors color){
                return std::string("\x1B[" + std::to_string(static_cast<int>(color)) + "m");
            }
            inline std::string resetTerminalColors(){
                return std::string("\x1B[0m");
            }
            std::string getColorName(TextColors color);
            std::string getColorName(BGColors color);
        }
    }
}//namespace c4game