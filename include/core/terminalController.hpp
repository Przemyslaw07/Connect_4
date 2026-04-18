#pragma once

#include "c4string.hpp"

#include <iostream>
#include <functional>

#ifdef _WIN32
    #include <conio.h>
    #define ENTERKEY 13
#else
    #include <termios.h>
    #include <unistd.h>
    #define ENTERKEY 10
#endif


#define DEFINE_KEYS_AMOUNT 13

namespace c4game{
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
        key_Space = 32,
        key_Backspace = 8
    };
    template<typename Type>
    struct KeysArray{
        Type* ptr;
        size_t amount;
        KeysArray(Type* ptr, size_t amount) : ptr(ptr), amount(amount) {}
        template<size_t N>
        KeysArray(const Type (&ptr)[N]) : ptr(const_cast<Type*>(ptr)), amount(N) {}
    };
    struct KeysOption{
        KeysArray<Keys> keys;
        c4string message;
    };
    struct KeysOptionWithCondition : public KeysOption{
        std::function<bool(Keys)> checkConditionFunction;
        c4string* falseConditionMessage;
    };
    void clearTerminal();
    namespace input{
        Keys getKey(const KeysArray<Keys>* acceptedKeys, const c4string* message, bool clearTerminal);
        Keys getKey(const KeysArray<Keys>* acceptedKeys, const c4string& message, bool clearTerminal);
        Keys getKey(const KeysArray<Keys>& acceptedKeys, const c4string* message, bool clearTerminal);
        Keys getKey(const KeysArray<Keys>& acceptedKeys, const c4string& message, bool clearTerminal);
        Keys getKeyOption(const KeysArray<KeysOption>& keysOptions, const c4string* message, bool clearTerminal);
        Keys getKeyOption(const KeysArray<KeysOption>& keysOptions, const c4string& message, bool clearTerminal);
        Keys getKeyOptionWithCondition(const KeysArray<KeysOptionWithCondition>& keysOptions, const c4string* message, bool clearTerminal);
        Keys getKeyOptionWithCondition(const KeysArray<KeysOptionWithCondition>& keysOptions, const c4string& message, bool clearTerminal);
        // if quit return "q"
        c4string getUnsignedNumberString(const c4string* message, bool clearTerminal);
        // if quit return "q"
        c4string getUnsignedNumberString(const c4string& message, bool clearTerminal);
    }
    namespace output{
        void print(const c4string message, bool clearTerminal = false);
        void putChar(const char character, bool clearTerminal = false);
        void removeChar();
    }
}//namespace c4game