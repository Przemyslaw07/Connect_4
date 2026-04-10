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
                return "SinglePlayer";
            case GameTypes::multiPlayer:
                return "MultiPlayer";
            case GameTypes::simulation:
                return "Simulation";
            default:
                return "";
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
            board.startGame();
            while(board.getStatus() == BoardState::gameOn && !appSettings.isAppStatus(AppStatus::close)){
                gameLoop();
            }
            if(!appSettings.isAppStatus(AppStatus::close)){
                board.display(true);
                endGameMessage();
            }
        }while(!appSettings.isAppStatus(AppStatus::close)); 
    }
    void Connect4App::gameLoop(){
        board.display(true);
        board.dropChecker(players.at(currentPlayer)->chooseCol(board), (currentPlayer == 0 ? Checkers::Player1Checker : Checkers::Player2Checker));
        if(appSettings.isGameTypes(GameTypes::simulation))
            terminalController::input::getKey({terminalController::Keys::key_Space}, "Press space to see next move", false);
        currentPlayer = (currentPlayer + 1) & 1;
    }
    void Connect4App::endGameMessage(){
        currentPlayer = (currentPlayer + 1) & 1;
        if(board.getStatus() == BoardState::gameOver_Win){
            terminalController::output::print("Player " + to_string(currentPlayer + 1) + " (" + colors::getColorName(currentPlayer==0 ? colors::BGColors::red : colors::BGColors::yellow) + ") win");
        }else if(board.getStatus() == BoardState::gameOver_Draw){
	        terminalController::output::print("Draw");
        }else{
	        terminalController::output::print("Game Quit");
        }
        terminalController::Keys selectedKey = terminalController::input::getKeyOption(
            {terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Enter}, "Yes"}, 
            terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Esc}, "No, exit"}}, 
            "Do you want to play next game?", false);

		if(selectedKey == terminalController::Keys::key_Esc) appSettings.setAppStatus(AppStatus::close);
        if(selectedKey == terminalController::Keys::key_Enter) nextGame();
    }
    void Connect4App::nextGame(){
        board.clear();
        changeSettings();
        board.startGame();
    }
    void Connect4App::changeSettings(){
        terminalController::Keys selectedKey = terminalController::input::getKeyOption(
            {terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Enter}, "Yes"},
            terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Esc}, "No"}}, 
            "Do you want to change settings?", true);

        if(selectedKey == terminalController::Keys::key_Enter) setSettings();
    }
    void Connect4App::setSettings(){
        terminalController::Keys selectedKey;
        //set Game Type
        selectedKey = terminalController::input::getKeyOption(
            {terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_1}, "Single player"},
            terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_2}, "Multiplayer"},
            terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_3}, "Simulation"},
            terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Esc}, "Exit"}}, 
            "Do you want to play in single player or multiplayer mode?", true);

		if(selectedKey == terminalController::Keys::key_Esc){
            appSettings.setAppStatus(AppStatus::close);
            return;
        }
        appSettings.setGameType(static_cast<GameTypes>(static_cast<int>(selectedKey) - 49));
        //set Difficulty
        switch(appSettings.getGameType()){
            case GameTypes::singlePlayer:
                selectedKey = terminalController::input::getKeyOption(
                    {terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_1}, "Very Easy"},
                    terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_2}, "Easy"},
                    terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_3}, "Medium"}}, 
                    "Which level of difficulty do you choose?", true);

                players.at(0) = BasePlayer::createPlayer(DifficultyLevel::player);
                players.at(1) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));
                break;
            case GameTypes::multiPlayer:
                players.at(0) = BasePlayer::createPlayer(DifficultyLevel::player);
                players.at(1) = BasePlayer::createPlayer(DifficultyLevel::player);
                break;
            case GameTypes::simulation:
                selectedKey = terminalController::input::getKeyOption(
                    {terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_1}, "Very Easy"},
                    terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_2}, "Easy"},
                    terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_3}, "Medium"}}, 
                    "Select the difficulty level of the red bot", true);
                players.at(0) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));

                selectedKey = terminalController::input::getKeyOption(
                    {terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_1}, "Very Easy"},
                    terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_2}, "Easy"},
                    terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_3}, "Medium"}}, 
                    "Select the difficulty level of the yellow bot", true);
                players.at(1) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));
        }
        //confirm setting
        c4string message = "Mode: " + getGameTypeName(appSettings.getGameType());
        if(appSettings.isGameTypes(GameTypes::singlePlayer)) message += "\nDifficulty: " + players.at(1)->getDifficultyName();
        if(appSettings.isGameTypes(GameTypes::simulation)) message += "\nDifficulty level of the red bot: " + players.at(0)->getDifficultyName() + "\nDifficulty level of the yellow bot: " + players.at(1)->getDifficultyName();
        message += "\nDo you confirm the settings?";

        selectedKey = terminalController::input::getKeyOption(
            {terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Enter}, "Yes"},
            terminalController::KeysOption{std::vector<terminalController::Keys>{terminalController::Keys::key_Esc}, "No, return"}}, 
            &message, true);
            
        if(selectedKey == terminalController::Keys::key_Esc){
            appSettings.setAppStatus(AppStatus::changeSettings);
            return;
        }
        appSettings.setAppStatus(AppStatus::open);
    }
}// namespace c4game