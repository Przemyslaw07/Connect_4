#include "inputController.hpp"

namespace c4game{
    Keys InputController::getKey(const std::vector<Keys>* acceptedKeys, const std::string* message, bool clearConsole){
		if(clearConsole){
			#ifdef _WIN32
        		system("cls");
			#else
        		system("clear");
			#endif
		}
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
		if(clearConsole){
			#ifdef _WIN32
        		system("cls");
			#else
        		system("clear");
			#endif
		}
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
		if(clearConsole){
			#ifdef _WIN32
        		system("cls");
			#else
        		system("clear");
			#endif
		}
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
        keyClicked = static_cast<Keys>(getKey());
        for(size_t i = 0; i < keysOptions.size(); i++){
            for(size_t j = 0; j < keysOptions.at(i).keys.size(); j++)
                if(keysOptions.at(i).keys.at(j) == keyClicked){
                    if(keysOptions.at(i).condition){
                        if(!keysOptions.at(i).condition(keyClicked, keysOptions.at(i).board)){
                            if(!isMessage){
                                std::cout << *keysOptions.at(i).falseConditionMessage << std::endl;
                                isMessage = true;
                            }
                        }else{
                            return keysOptions.at(i).keys.at(j);
                        }
                    }else{
                        return keysOptions.at(i).keys.at(j);
                    }
                }

                
        }
    }
}
    bool InputController::isKeyDefine(Keys key){
        switch (key){
            case key_0:
            case key_1:
            case key_2:
            case key_3:
            case key_4:
            case key_5:
            case key_6:
            case key_7:
            case key_8:
            case key_9:
            case key_Enter:
            case key_Esc:
            case key_Space:
                return true;
        }
        return false;
    }
    std::string InputController::getKeyString(Keys key){
        if(key >= key_0 && key <= key_9)
            return std::string("[" + std::string(1, static_cast<char>(key)) + "]");
        if(key == key_Enter)
            return std::string("[Enter]");
        if(key == key_Esc)
            return std::string("[Esc]");
        if(key == key_Space)
            return std::string("[Space]");
        return std::string();
    }
}//namespace c4game