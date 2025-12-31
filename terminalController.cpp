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
        std::string getKeyString(Keys key){
            if(key >= Keys::key_0 && key <= Keys::key_9)
                return std::string("[" + std::string(1, static_cast<char>(key)) + "]");
            if(key == Keys::key_Enter)
                return std::string("[Enter]");
            if(key == Keys::key_Esc)
                return std::string("[Esc]");
            if(key == Keys::key_Space)
                return std::string("[Space]");
            return std::string();
        }
        void outputKeysWithLabel (const std::vector<Keys>& keys, const std::string& label, std::string &keysText) {
            keysText.clear();
            for(size_t j = 0; j < keys.size(); j++)
                keysText += getKeyString(keys.at(j)) + ", ";
            if(!keysText.empty())
                keysText.erase(keysText.size() - 2, 2);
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
            Keys getKey(const std::vector<Keys>* acceptedKeys, const std::string* message, bool clearConsole){
                if(clearConsole)
                    clearTerminal();
                if(message)
                    output::print(*message);
                if(acceptedKeys){
                    std::string keysText;
                    for(size_t i = 0; i < acceptedKeys->size(); i++)
                        keysText += getKeyString(acceptedKeys->at(i)) + ", ";
                    if(!keysText.empty())
                        keysText.erase(keysText.size() - 2, 2);
                    output::print(keysText);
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
            Keys getKeyOption(const std::vector<KeysOption>& keysOptions, const std::string* message, bool clearConsole){
                if(clearConsole)
                    clearTerminal();
                if(message)
                    output::print(*message);
                std::string keysText;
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
            Keys getKeyOptionWithCondition(const std::vector<KeysOptionWithCondition>& keysOptions, const std::string* message, bool clearConsole){
                if(clearConsole)
                    clearTerminal();
                if(message)
                    output::print(*message);
                std::string keysText;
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
        }
        namespace output{
            void print(std::string message, bool clear){
                if(clear)
                    clearTerminal();
                std::cout << message <<std::endl;
            }
        }
        namespace colors{
            std::string getColorName(TextColors color){
                switch (color){
                    case TextColors::none:
                        return std::string("None");
                    case TextColors::black:
                        return std::string("Black");
                    case TextColors::red:
                        return std::string("Red");
                    case TextColors::green:
                        return std::string("Green");
                    case TextColors::yellow:
                        return std::string("Yellow");
                    case TextColors::blue:
                        return std::string("Blue");
                    case TextColors::magenta:
                        return std::string("Magenta");
                    case TextColors::cyan:
                        return std::string("Cyan");
                    case TextColors::white:
                        return std::string("White");
                    case TextColors::bright_black:
                        return std::string("Bright Black");
                    case TextColors::bright_red:
                        return std::string("Bright Red");
                    case TextColors::bright_green:
                        return std::string("Bright Green");
                    case TextColors::bright_yellow:
                        return std::string("Bright Yellow");
                    case TextColors::bright_blue:
                        return std::string("Bright Blue");
                    case TextColors::bright_magenta:
                        return std::string("Bright Magenta");
                    case TextColors::bright_cyan:
                        return std::string("Bright Cyan");
                    case TextColors::bright_white:
                        return std::string("Bright White");
                    default:
                        return std::string("");
                }
            }
            std::string getColorName(BGColors color){
                switch (color){
                    case BGColors::none:
                        return std::string("None");
                    case BGColors::black:
                        return std::string("Black");
                    case BGColors::red:
                        return std::string("Red");
                    case BGColors::green:
                        return std::string("Green");
                    case BGColors::yellow:
                        return std::string("Yellow");
                    case BGColors::blue:
                        return std::string("Blue");
                    case BGColors::magenta:
                        return std::string("Magenta");
                    case BGColors::cyan:
                        return std::string("Cyan");
                    case BGColors::white:
                        return std::string("White");
                    case BGColors::bright_black:
                        return std::string("Bright Black");
                    case BGColors::bright_red:
                        return std::string("Bright Red");
                    case BGColors::bright_green:
                        return std::string("Bright Green");
                    case BGColors::bright_yellow:
                        return std::string("Bright Yellow");
                    case BGColors::bright_blue:
                        return std::string("Bright Blue");
                    case BGColors::bright_magenta:
                        return std::string("Bright Magenta");
                    case BGColors::bright_cyan:
                        return std::string("Bright Cyan");
                    case BGColors::bright_white:
                        return std::string("Bright White");
                    default:
                        return std::string("");
                }
            }
        }
    }



    
    
    
}//namespace c4game