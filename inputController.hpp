#pragma once

#include "board.hpp"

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
        key_Enter = ENTERKEY,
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
            static void outputKeysWithLabel (const std::vector<Keys>& keys, const std::string& message, std::string &keysText);
            static bool isKeyDefine(Keys key);
            static std::string getKeyString(Keys key);
            static char getKey(){
                char ch;
                #ifdef _WIN32
                    ch = getch();
                #else
                    termios oldt, newt;

                    tcgetattr(STDIN_FILENO, &oldt);
                    newt = oldt;
                    newt.c_lflag &= ~(ICANON | ECHO);
                    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

                    read(STDIN_FILENO, &ch, 1);

                    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
                #endif
                return ch;
            }
    };
}//namespace c4game