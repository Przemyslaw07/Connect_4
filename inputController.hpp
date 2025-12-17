#pragma once

#include "board.hpp"

#include <string>
#include <vector>
#include <iostream>
#include <iostream>
#include <conio.h>
#include <concepts>
#include <type_traits>
#include <utility>

#define DEFINE_KEYS_AMOUNT 13

namespace c4game{
    enum Keys{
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
        key_Enter = 13,
        key_Esc = 27, 
        key_Space = 32
    };
    struct KeysOption{
        std::vector<Keys> keys;
        std::string message;
    };
    struct KeysOptionWithCondition{
        std::vector<Keys> keys;
        std::string message;
        Board& board;
        bool (*condition)(Keys key, const Board& board);
        std::string* falseConditionMessage;
    };
    class InputController{
        public:
            InputController() = delete;
            static Keys getKey(const std::vector<Keys>* acceptedKeys, const std::string* message, bool clearConsole);
            static Keys getKeyOption(const std::vector<KeysOption>& keysOptions, const std::string* message, bool clearConsole);
            static Keys getKeyOptionWithCondition(const std::vector<KeysOptionWithCondition>& keysOptions, const std::string* message, bool clearConsole);
        private:
            static bool isKeyDefine(Keys key);
            static std::string getKeyString(Keys key);
    };
}//namespace c4game