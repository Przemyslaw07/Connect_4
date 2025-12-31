#include "app.hpp"

namespace c4game{
    AppSettings::~AppSettings(){
        clear();
    }
    void AppSettings::setAppStatus(AppStatus appStatus){
        if(this->appStatus)
            delete this->appStatus;
        this->appStatus = new AppStatus{appStatus};
    }
    void AppSettings::setGameType(GameTypes gameType){
        if(this->gameType)
            delete this->gameType;
        this->gameType = new GameTypes{gameType};
    }
    bool AppSettings::areSettingsSet(){
        if(appStatus && gameType)
            return true;
        return false;
    }
    bool AppSettings::isAppStatus(AppStatus appStatus){
        if(!this->appStatus)
            return false;
        if(*this->appStatus != appStatus)
            return false;
        return true;
    }
    bool AppSettings::isGameTypes(GameTypes gameType){
        if(!this->gameType)
            return false;
        if(*this->gameType != gameType)
            return false;
        return true;
    }
    void AppSettings::clear(){
        if(appStatus){
            delete appStatus;
            appStatus = nullptr;
        }
        if(gameType){
            delete gameType;
            gameType = nullptr;
        }
    }
    c4string getGameTypeName(GameTypes gameType){
        switch(gameType){
            case GameTypes::singlePlayer:
                return c4string("SinglePlayer");
            case GameTypes::multiPlayer:
                return c4string("MultiPlayer");
            case GameTypes::simulation:
                return c4string("Simulation");
            default:
                return c4string("");
        }          
    }
    Connect4App::Connect4App() : appSettings(), currentPlayer{0} {
        players.resize(2);
    }
    void Connect4App::run(){
        appSettings.setAppStatus(AppStatus::open);
        do{
            while((!appSettings.areSettingsSet() || appSettings.isAppStatus(AppStatus::changeSettings)) && !appSettings.isAppStatus(AppStatus::close)){
                setSettings();
            }
            while(board.getStatus() == BoardInfo::gameOn && !appSettings.isAppStatus(AppStatus::close)){
                gameLoop();
            }
            if(!appSettings.isAppStatus(AppStatus::close)){
                board.display(true);
                endGameMessage();
            }
        }while(!appSettings.isAppStatus(AppStatus::close)); 
    }
    void Connect4App::gameLoop(){
        std::vector simulationWaitKeys{terminalController::Keys::key_Space};
        c4string simulationWaitString("Press space to see next move");
        board.display(true);
        board.dropChecker(players.at(currentPlayer)->chooseCol(board), (currentPlayer == 0 ? Checkers::Player1Checker : Checkers::Player2Checker));
        if(appSettings.isGameTypes(GameTypes::simulation))
            terminalController::input::getKey(&simulationWaitKeys, &simulationWaitString, false);
        currentPlayer = (currentPlayer + 1) & 1;
    }
    void Connect4App::endGameMessage(){
        currentPlayer = (currentPlayer + 1) & 1;
        if(board.getStatus() == BoardInfo::gameOver_Win){
            terminalController::output::print("Player " + std::to_string(currentPlayer + 1) + " (" + colors::getColorName(currentPlayer==0 ? colors::BGColors::red : colors::BGColors::yellow) + ") win");
        }else if(board.getStatus() == BoardInfo::gameOver_Draw){
	        terminalController::output::print("Draw");
        }else{
	        terminalController::output::print("Game Quit");
        }

        c4string message = "Do you want to play next game?";
		std::vector<terminalController::KeysOption> option;
		option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Enter}, c4string("Yes")});
		option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Esc}, c4string("No, exit")});

        terminalController::Keys selectedKey = terminalController::input::getKeyOption(option, &message, false);
		if(selectedKey == terminalController::Keys::key_Esc) appSettings.setAppStatus(AppStatus::close);
        if(selectedKey == terminalController::Keys::key_Enter) nextGame();
    }
    void Connect4App::nextGame(){
        board.clear();
        changeSettings();
    }
    void Connect4App::changeSettings(){
        c4string message = "Do you want to change settings?";
		std::vector<terminalController::KeysOption> option;
		option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Enter}, c4string("Yes")});
		option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Esc}, c4string("No")});

        terminalController::Keys selectedKey = terminalController::input::getKeyOption(option, &message, true);
        if(selectedKey == terminalController::Keys::key_Enter) setSettings();
    }
    void Connect4App::setSettings(){
        c4string message;
        std::vector<terminalController::KeysOption> option;
        terminalController::Keys selectedKey;
        //set Game Type
        message = "Do you want to play in single player or multiplayer mode?";
		option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_1}, c4string("Single player")});
		option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_2}, c4string("Multiplayer")});
		option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_3}, c4string("Simulation")});
		option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Esc}, c4string("Exit")});

        selectedKey = terminalController::input::getKeyOption(option, &message, true);
		if(selectedKey == terminalController::Keys::key_Esc){
            appSettings.setAppStatus(AppStatus::close);
            return;
        }
        appSettings.setGameType(static_cast<GameTypes>(static_cast<int>(selectedKey) - 49));
        //set Difficulty
        switch(appSettings.getGameType()){
            case GameTypes::singlePlayer:
                message = "Which level of difficulty do you choose?";
                option.clear();
                option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_1}, c4string("Very Easy")});
                option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_2}, c4string("Easy")});
                option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_3}, c4string("Medium")});

                selectedKey = terminalController::input::getKeyOption(option, &message, true);

                players.at(0) = BasePlayer::createPlayer(DifficultyLevel::player);
                players.at(1) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));
                break;
            case GameTypes::multiPlayer:
                players.at(0) = BasePlayer::createPlayer(DifficultyLevel::player);
                players.at(1) = BasePlayer::createPlayer(DifficultyLevel::player);
                break;
            case GameTypes::simulation:
                option.clear();
                option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_1}, c4string("Very Easy")});
                option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_2}, c4string("Easy")});
                option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_3}, c4string("Medium")});

                
                message = "Select the difficulty level of the red bot";
                selectedKey = terminalController::input::getKeyOption(option, &message, true);
                players.at(0) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));

                message = "Select the difficulty level of the yellow bot";
                selectedKey = terminalController::input::getKeyOption(option, &message, true);
                players.at(1) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));
        }
        //confirm setting
        message = "Mode: " + getGameTypeName(appSettings.getGameType());
        if(appSettings.isGameTypes(GameTypes::singlePlayer)) message += "\nDifficulty: " + players.at(1)->getDifficultyName();
        if(appSettings.isGameTypes(GameTypes::simulation)) message += "\nDifficulty level of the red bot: " + players.at(0)->getDifficultyName() + "\nDifficulty level of the yellow bot: " + players.at(1)->getDifficultyName();
        message += "\nDo you confirm the settings?";
        option.clear();
        option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Enter}, c4string("Yes")});
        option.push_back(terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Esc}, c4string("No, return")});

        selectedKey = terminalController::input::getKeyOption(option, &message, true);
        if(selectedKey == terminalController::Keys::key_Esc){
            appSettings.setAppStatus(AppStatus::changeSettings);
            return;
        }
        appSettings.setAppStatus(AppStatus::open);
    }
}// namespace c4game