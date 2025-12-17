#pragma once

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
    class InputController{
        public:
            InputController() = delete;
            static Keys getKey(const std::vector<Keys>* acceptedKeys, const std::string* message, bool clearConsole);
            static Keys getKeyOption(const std::vector<KeysOption>& keysOptions, const std::string* message, bool clearConsole);
            template<typename Func, typename... Args> 
            requires std::same_as<std::invoke_result_t<Func, Keys, Args...>, bool>
            static Keys getKeyOptionWithCondition(const std::vector<KeysOption>& keysOptions, const std::string* message, bool clearConsole, const std::string* falseConditionMessage, Func&& condition, Args&&... args){
                if (clearConsole)
                    system("cls");
                if(message)
                    std::cout << *message << std::endl;
                std::string keysText;
                for(size_t i = 0; i < keysOptions.size(); i++){
                    keysText.clear();
                    for(size_t j = 0; j < keysOptions.at(i).keys.size(); j++)
                        keysText += getKeyString(keysOptions.at(i).keys.at(j)) + ", ";
                    if(!keysText.empty())
                        keysText.erase(keysText.size() - 2, 2);
                    std::cout << keysText << " " << keysOptions.at(i).message << std::endl;
                }
                Keys keyClicked;
                bool isMessage = false;
                while(true) {
                    keyClicked = static_cast<Keys>(getch());
                    for(size_t i = 0; i < keysOptions.size(); i++){
                        for(size_t j = 0; j < keysOptions.at(i).keys.size(); j++)
                            if(keysOptions.at(i).keys.at(j) == keyClicked){
                                if(std::forward<Func>(condition)(keyClicked, std::forward<Args>(args)...))
                                    return keysOptions.at(i).keys.at(j);
                                if(!isMessage){
                                    std::cout << *falseConditionMessage << std::endl;
                                    isMessage = true;
                                }
                            }

                            
                    }
                }
            }
        private:
            static bool isKeyDefine(Keys key);
            static std::string getKeyString(Keys key);
    };
}//namespace c4game