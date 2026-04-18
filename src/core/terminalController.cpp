#include "terminalController.hpp"

namespace c4game{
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
            case Keys::key_Backspace:
                return true;
        }
        return false;
    }
    static int pressedKey(){
        int ch;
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
            return "[" + c4string(static_cast<char>(key)) + "]";
        if(key == Keys::key_Enter)
            return "[Enter]";
        if(key == Keys::key_Esc)
            return "[Esc]";
        if(key == Keys::key_Space)
            return "[Space]";
        if(key == Keys::key_Backspace)
            return "[Backspace]";
        return "";
    }
    void outputKeysWithLabel (const KeysArray<Keys>& keys, const c4string& label, c4string &keysText) {
        keysText.clear();
        for(size_t j = 0; j < keys.amount; j++)
            keysText += getKeyString(keys.ptr[j]) + ", ";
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
        Keys getKey(const KeysArray<Keys>* acceptedKeys, const c4string* message, bool clear){
            if(clear)
                clearTerminal();
            if(message)
                output::print(*message);
            if(acceptedKeys){
                c4string keysText;
                
                for(size_t i = 0; i < acceptedKeys->amount; i++)
                    keysText += getKeyString(acceptedKeys->ptr[i]) + ", ";
                if(!keysText.empty())
                    keysText.erase(keysText.length() - 2, 2);
                output::print(keysText);
            }
            Keys keyClicked;
            while(true) {
                keyClicked = static_cast<Keys>(pressedKey());
                if(!acceptedKeys){
                    if (isKeyDefine(keyClicked))
                        return keyClicked;
                }else{
                    for(size_t i = 0; i < acceptedKeys->amount; i++){
                        if(acceptedKeys->ptr[i] == keyClicked)
                            return keyClicked;
                    }
                }
            }
        }
        Keys getKey(const KeysArray<Keys>* acceptedKeys, const c4string& message, bool clear){
            return getKey(acceptedKeys, &message, clear);
        }
        Keys getKey(const KeysArray<Keys>& acceptedKeys, const c4string* message, bool clear){
            return getKey(&acceptedKeys, message, clear);
        }
        Keys getKey(const KeysArray<Keys>& acceptedKeys, const c4string& message, bool clear){
            return getKey(&acceptedKeys, &message, clear);
        }
        Keys getKeyOption(const KeysArray<KeysOption>& keysOptions, const c4string* message, bool clear){
            if(clear)
                clearTerminal();
            if(message)
                output::print(*message);
            c4string keysText;
            for(size_t i = 0; i < keysOptions.amount; i++)
                outputKeysWithLabel(keysOptions.ptr[i].keys, keysOptions.ptr[i].message, keysText);
            Keys keyClicked;
            while(true) {
                keyClicked = static_cast<Keys>(pressedKey());
                for(size_t i = 0; i < keysOptions.amount; i++){
                    for(size_t j = 0; j < keysOptions.ptr[i].keys.amount; j++)
                        if(keysOptions.ptr[i].keys.ptr[j] == keyClicked)
                            return keysOptions.ptr[i].keys.ptr[j];
                }
            }
        }
        Keys getKeyOption(const KeysArray<KeysOption>& keysOptions, const c4string& message, bool clear){
            return getKeyOption(keysOptions, &message, clear);
        }
        Keys getKeyOptionWithCondition(const KeysArray<KeysOptionWithCondition>& keysOptions, const c4string* message, bool clear){
            if(clear)
                clearTerminal();
            if(message)
                output::print(*message);
            c4string keysText;
            for(size_t i = 0; i < keysOptions.amount; i++)
                outputKeysWithLabel(keysOptions.ptr[i].keys, keysOptions.ptr[i].message, keysText);
            Keys keyClicked;
            bool isMessage = false;
            while(true) {
                keyClicked = static_cast<Keys>(pressedKey());
                for(size_t i = 0; i < keysOptions.amount; i++){
                    for(size_t j = 0; j < keysOptions.ptr[i].keys.amount; j++){
                        if(keysOptions.ptr[i].keys.ptr[j] == keyClicked){
                            if(!keysOptions.ptr[i].checkConditionFunction)
                                return keysOptions.ptr[i].keys.ptr[j];
                            if(keysOptions.ptr[i].checkConditionFunction(keyClicked))
                                return keysOptions.ptr[i].keys.ptr[j];
                            if(!isMessage){
                                output::print(*keysOptions.ptr[i].falseConditionMessage);
                                isMessage = true;
                            }
                        }
                    }
                }
            }
        }
        Keys getKeyOptionWithCondition(const KeysArray<KeysOptionWithCondition>& keysOptions, const c4string& message, bool clear){
            return getKeyOptionWithCondition(keysOptions, &message, clear);
        }
        c4string getUnsignedNumberString(const c4string* message, bool clear){
            if(clear)
                clearTerminal();
            if(message)
                output::print(*message);
            const KeysArray<Keys> acceptedKeys = KeysArray<Keys>({Keys::key_0, Keys::key_1, Keys::key_2, Keys::key_3, Keys::key_4, Keys::key_5, Keys::key_6, Keys::key_7, Keys::key_8, Keys::key_9, Keys::key_Enter, Keys::key_Esc, Keys::key_Backspace});
            c4string value{};
            Keys keyClicked;
            bool isWrongKey;
            while(true) {
                keyClicked = static_cast<Keys>(pressedKey());
                isWrongKey = true;
                for(size_t i = 0; i < acceptedKeys.amount; i++){
                    if(acceptedKeys.ptr[i] == keyClicked) isWrongKey = false;
                }
                if(isWrongKey) continue;
                switch (keyClicked){
                case Keys::key_Esc:
                    return {"q"};
                case Keys::key_Enter:
                    return value;
                case Keys::key_Backspace:
                    if(value.empty()) continue;
                    value.pop_back();
                    output::removeChar();
                    break;
                default:
                    char character = static_cast<char>(keyClicked);
                    value.push_back(character);
                    output::putChar(character);
                    break;
                }
            }
            return value;
        }
        c4string getUnsignedNumberString(const c4string& message, bool clear){
            return getUnsignedNumberString(&message, clear);
        }
    }
    namespace output{
        void print(c4string message, bool clear){
            if(clear)
                clearTerminal();
            message += '\0';
            std::cout << message.data() <<std::endl;
        }
        void putChar(const char character, bool clear){
            if(clear)
                clearTerminal();
            std::cout.put(character);
        }
        void removeChar(){
            std::cout << "\b \b";
        }
    }
}//namespace c4game