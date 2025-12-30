#include "inputController.hpp"

namespace c4game{
    void clearTerminal () {
        #ifdef _WIN32
        		system("cls");
		#else
        		system("clear");
		#endif
    }
    void InputController::outputKeysWithLabel (const std::vector<Keys>& keys, const std::string& label, std::string &keysText) {
        keysText.clear();
        for(size_t j = 0; j < keys.size(); j++)
            keysText += getKeyString(keys.at(j)) + ", ";
        if(!keysText.empty())
            keysText.erase(keysText.size() - 2, 2);
        std::cout << keysText << " " << label << std::endl;
    }
    Keys InputController::getKey(const std::vector<Keys>* acceptedKeys, const std::string* message, bool clearConsole){
		if(clearConsole)
            clearTerminal();
        if(message)
            std::cout << *message << std::endl;
        if(acceptedKeys){
            std::string keysText;
            for(size_t i = 0; i < acceptedKeys->size(); i++)
                keysText += getKeyString(acceptedKeys->at(i)) + ", ";
            if(!keysText.empty())
                keysText.erase(keysText.size() - 2, 2);
            std::cout << keysText << std::endl;
        }
        Keys keyClicked;
        while(true) {
            keyClicked = static_cast<Keys>(getKey());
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
    Keys InputController::getKeyOption(const std::vector<KeysOption>& keysOptions, const std::string* message, bool clearConsole){
		if(clearConsole)
            clearTerminal();
        if(message)
            std::cout << *message << std::endl;
        std::string keysText;
        for(size_t i = 0; i < keysOptions.size(); i++)
            outputKeysWithLabel(keysOptions.at(i).keys, keysOptions.at(i).message, keysText);
        Keys keyClicked;
        while(true) {
            keyClicked = static_cast<Keys>(getKey());
            for(size_t i = 0; i < keysOptions.size(); i++){
                for(size_t j = 0; j < keysOptions.at(i).keys.size(); j++)
                    if(keysOptions.at(i).keys.at(j) == keyClicked)
                        return keysOptions.at(i).keys.at(j);
            }
        }
    }
    Keys InputController::getKeyOptionWithCondition(const std::vector<KeysOptionWithCondition>& keysOptions, const std::string* message, bool clearConsole){
		if(clearConsole)
            clearTerminal();
        if(message)
            std::cout << *message << std::endl;
        std::string keysText;
        for(size_t i = 0; i < keysOptions.size(); i++)
            outputKeysWithLabel(keysOptions.at(i).keys, keysOptions.at(i).message, keysText);
        Keys keyClicked;
        bool isMessage = false;
        while(true) {
            keyClicked = static_cast<Keys>(getKey());
            for(size_t i = 0; i < keysOptions.size(); i++){
                for(size_t j = 0; j < keysOptions.at(i).keys.size(); j++){
                    if(keysOptions.at(i).keys.at(j) == keyClicked){
                        if(!keysOptions.at(i).checkConditionFunction)
                            return keysOptions.at(i).keys.at(j);
                        if(keysOptions.at(i).checkConditionFunction(keyClicked))
                            return keysOptions.at(i).keys.at(j);
                        if(!isMessage){
                            std::cout << *keysOptions.at(i).falseConditionMessage << std::endl;
                            isMessage = true;
                        }
                    }
                }
            }
        }
    }
    bool InputController::isKeyDefine(Keys key){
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
    std::string InputController::getKeyString(Keys key){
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
}//namespace c4game