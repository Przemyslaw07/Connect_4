#include "terminalController.hpp"

namespace c4game{
    namespace terminalController{
        bool isKeyDefine(Keys key){
            switch (key){
                case Keys::key_0:
                case Keys::key_1:
                case Keys::key_2:
                case Keys::key_3:
                case Keys::key_4:
                case Keys::key_5:
                case Keys::key_6:
                case Keys::key_7:
                case Keys::key_8:
                case Keys::key_9:
                case Keys::key_Enter:
                case Keys::key_Esc:
                case Keys::key_Space:
                    return true;
            }
            return false;
        }
        static char pressedKey(){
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
        c4string getKeyString(Keys key){
            if(key >= Keys::key_0 && key <= Keys::key_9)
                return c4string("[" + c4string(static_cast<char>(key)) + "]");
            if(key == Keys::key_Enter)
                return c4string("[Enter]");
            if(key == Keys::key_Esc)
                return c4string("[Esc]");
            if(key == Keys::key_Space)
                return c4string("[Space]");
            return c4string();
        }
        void outputKeysWithLabel (const std::vector<Keys>& keys, const c4string& label, c4string &keysText) {
            keysText.clear();
            for(size_t j = 0; j < keys.size(); j++)
                keysText += getKeyString(keys.at(j)) + ", ";
            if(!keysText.empty())
                keysText.erase(keysText.length() - 2, 2);
            output::print(keysText + " " + label);
        }
        void clearTerminal(){
            #ifdef _WIN32
                    system("cls");
            #else
                    system("clear");
            #endif
        }
        namespace input{
            Keys getKey(const std::vector<Keys>* acceptedKeys, const c4string* message, bool clear){
                if(clear)
                    clearTerminal();
                if(message)
                    output::print(*message);
                if(acceptedKeys){
                    c4string keysText;
                    
                    for(size_t i = 0; i < acceptedKeys->size(); i++)
                        keysText += getKeyString(acceptedKeys->at(i)) + ", ";
                    if(!keysText.empty())
                        keysText.erase(keysText.length() - 2, 2);
                    output::print(keysText);
                    
                    //outputKeysWithLabel(*acceptedKeys, nullptr, keysText);
                }
                Keys keyClicked;
                while(true) {
                    keyClicked = static_cast<Keys>(pressedKey());
                    if(!acceptedKeys){
                        if (isKeyDefine(keyClicked))
                            return keyClicked;
                    }else{
                        for(size_t i = 0; i < acceptedKeys->size(); i++){
                            if(acceptedKeys->at(i) == keyClicked)
                                return keyClicked;
                        }
                    }
                }
            }
            Keys getKey(const std::vector<Keys>* acceptedKeys, const c4string message, bool clear){
                return getKey(acceptedKeys, &message, clear);
            }
            Keys getKey(const std::vector<Keys> acceptedKeys, const c4string* message, bool clear){
                return getKey(&acceptedKeys, message, clear);
            }
            Keys getKey(const std::vector<Keys> acceptedKeys, const c4string message, bool clear){
                return getKey(&acceptedKeys, &message, clear);
            }
            Keys getKeyOption(const std::vector<KeysOption>& keysOptions, const c4string* message, bool clear){
                if(clear)
                    clearTerminal();
                if(message)
                    output::print(*message);
                c4string keysText;
                for(size_t i = 0; i < keysOptions.size(); i++)
                    outputKeysWithLabel(keysOptions.at(i).keys, keysOptions.at(i).message, keysText);
                Keys keyClicked;
                while(true) {
                    keyClicked = static_cast<Keys>(pressedKey());
                    for(size_t i = 0; i < keysOptions.size(); i++){
                        for(size_t j = 0; j < keysOptions.at(i).keys.size(); j++)
                            if(keysOptions.at(i).keys.at(j) == keyClicked)
                                return keysOptions.at(i).keys.at(j);
                    }
                }
            }
            Keys getKeyOption(const std::vector<KeysOption>& keysOptions, const c4string message, bool clear){
                return getKeyOption(keysOptions, &message, clear);
            }
            Keys getKeyOptionWithCondition(const std::vector<KeysOptionWithCondition>& keysOptions, const c4string* message, bool clear){
                if(clear)
                    clearTerminal();
                if(message)
                    output::print(*message);
                c4string keysText;
                for(size_t i = 0; i < keysOptions.size(); i++)
                    outputKeysWithLabel(keysOptions.at(i).keys, keysOptions.at(i).message, keysText);
                Keys keyClicked;
                bool isMessage = false;
                while(true) {
                    keyClicked = static_cast<Keys>(pressedKey());
                    for(size_t i = 0; i < keysOptions.size(); i++){
                        for(size_t j = 0; j < keysOptions.at(i).keys.size(); j++){
                            if(keysOptions.at(i).keys.at(j) == keyClicked){
                                if(!keysOptions.at(i).checkConditionFunction)
                                    return keysOptions.at(i).keys.at(j);
                                if(keysOptions.at(i).checkConditionFunction(keyClicked))
                                    return keysOptions.at(i).keys.at(j);
                                if(!isMessage){
                                    output::print(*keysOptions.at(i).falseConditionMessage);
                                    isMessage = true;
                                }
                            }
                        }
                    }
                }
            }
            Keys getKeyOptionWithCondition(const std::vector<KeysOptionWithCondition>& keysOptions, const c4string message, bool clear){
                return getKeyOptionWithCondition(keysOptions, &message, clear);
            }
        }
        namespace output{
            void print(c4string message, bool clear){
                if(clear)
                    clearTerminal();
                std::cout << message <<std::endl;
            }
        }
    }
}//namespace c4game