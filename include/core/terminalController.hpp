#pragma once

#include "c4string.hpp"

#include <vector>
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
            c4string message;
        };
        struct KeysOptionWithCondition : public KeysOption{
            std::function<bool(Keys)> checkConditionFunction;
            c4string* falseConditionMessage;
        };
        void clearTerminal();
        namespace input{
            Keys getKey(const std::vector<Keys>* acceptedKeys, const c4string* message, bool clearConsole);
            Keys getKey(const std::vector<Keys>* acceptedKeys, const c4string message, bool clearConsole);
            Keys getKey(const std::vector<Keys> acceptedKeys, const c4string* message, bool clearConsole);
            Keys getKey(const std::vector<Keys> acceptedKeys, const c4string message, bool clearConsole);
            Keys getKeyOption(const std::vector<KeysOption>& keysOptions, const c4string* message, bool clearConsole);
            Keys getKeyOption(const std::vector<KeysOption>& keysOptions, const c4string message, bool clearConsole);
            Keys getKeyOptionWithCondition(const std::vector<KeysOptionWithCondition>& keysOptions, const c4string* message, bool clearConsole);
            Keys getKeyOptionWithCondition(const std::vector<KeysOptionWithCondition>& keysOptions, const c4string message, bool clearConsole);
        }
        namespace output{
            void print(const c4string message, bool clearTerminal = false);
        }
    }
}//namespace c4game