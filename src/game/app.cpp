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
    bool AppSettings::areSettingsSet() const noexcept{
        if(appStatus && gameType)
            return true;
        return false;
    }
    bool AppSettings::isAppStatus(AppStatus appStatus) const noexcept{
        if(!this->appStatus)
            return false;
        if(*this->appStatus != appStatus)
            return false;
        return true;
    }
    bool AppSettings::isGameTypes(GameTypes gameType) const noexcept{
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
    c4string getGameTypeName(GameTypes gameType) noexcept{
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
        board.dropChecker(players[currentPlayer]->chooseCol(board), (currentPlayer == 0 ? Checkers::Player1Checker : Checkers::Player2Checker));
        if(appSettings.isGameTypes(GameTypes::simulation))
            input::getKey(KeysArray<Keys>(
                {Keys::key_Space}), "Press space to see next move", false);
        currentPlayer = (currentPlayer + 1) & 1;
    }
    void Connect4App::endGameMessage(){
        currentPlayer = (currentPlayer + 1) & 1;
        if(board.getStatus() == BoardState::gameOver_Win){
            output::print("Player " + to_string(currentPlayer + 1) + " (" + colors::getColorName(currentPlayer==0 ? colors::BGColors::red : colors::BGColors::yellow) + ") win");
        }else if(board.getStatus() == BoardState::gameOver_Draw){
	        output::print("Draw");
        }else{
	        output::print("Game Quit");
        }
        Keys selectedKey = input::getKeyOption(KeysArray<KeysOption>({
            {KeysArray<Keys>({Keys::key_Enter}), "Yes"},
            {KeysArray<Keys>({Keys::key_Esc}), "No, exit"}}),
            "Do you want to play next game?", false);

		if(selectedKey == Keys::key_Esc) appSettings.setAppStatus(AppStatus::close);
        if(selectedKey == Keys::key_Enter) nextGame();
    }
    void Connect4App::nextGame(){
        board.clear();
        changeSettings();
        board.startGame();
    }
    void Connect4App::changeSettings(){
        Keys selectedKey = input::getKeyOption(KeysArray<KeysOption>({
            {KeysArray<Keys>({Keys::key_Enter}), "Yes"},
            {KeysArray<Keys>({Keys::key_Esc}), "No"}}),
            "Do you want to change settings?", true);

        if(selectedKey == Keys::key_Enter) setSettings();
    }
    void Connect4App::setSettings(){
        Keys selectedKey;
        //set Game Type
        selectedKey = input::getKeyOption(KeysArray<KeysOption>({
            {KeysArray<Keys>({Keys::key_1}), "Single player"},
            {KeysArray<Keys>({Keys::key_2}), "Multiplayer"},
            {KeysArray<Keys>({Keys::key_3}), "Simulation"},
            {KeysArray<Keys>({Keys::key_Esc}), "Exit"}}), 
            "Do you want to play in single player or multiplayer mode?", true);

		if(selectedKey == Keys::key_Esc){
            appSettings.setAppStatus(AppStatus::close);
            return;
        }
        appSettings.setGameType(static_cast<GameTypes>(static_cast<int>(selectedKey) - 49));
        //set Difficulty
        switch(appSettings.getGameType()){
            case GameTypes::singlePlayer:
                selectedKey = input::getKeyOption(KeysArray<KeysOption>({
                    {KeysArray<Keys>({Keys::key_1}), "Very Easy"},
                    {KeysArray<Keys>({Keys::key_2}), "Easy"},
                    {KeysArray<Keys>({Keys::key_3}), "Medium"}}), 
                    "Which level of difficulty do you choose?", true);

                players[0] = BasePlayer::createPlayer(DifficultyLevel::player);
                players[1] = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));
                break;
            case GameTypes::multiPlayer:
                players[0] = BasePlayer::createPlayer(DifficultyLevel::player);
                players[1] = BasePlayer::createPlayer(DifficultyLevel::player);
                break;
            case GameTypes::simulation:
                selectedKey = input::getKeyOption(KeysArray<KeysOption>({
                    {KeysArray<Keys>({Keys::key_1}), "Very Easy"},
                    {KeysArray<Keys>({Keys::key_2}), "Easy"},
                    {KeysArray<Keys>({Keys::key_3}), "Medium"}}), 
                    "Select the difficulty level of the red bot", true);
                players[0] = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));

                selectedKey = input::getKeyOption(KeysArray<KeysOption>({
                    {KeysArray<Keys>({Keys::key_1}), "Very Easy"},
                    {KeysArray<Keys>({Keys::key_2}), "Easy"},
                    {KeysArray<Keys>({Keys::key_3}), "Medium"}}), 
                    "Select the difficulty level of the yellow bot", true);
                players[1] = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));
        }
        //confirm setting
        c4string message = "Mode: " + getGameTypeName(appSettings.getGameType());
        if(appSettings.isGameTypes(GameTypes::singlePlayer)) message += "\nDifficulty: " + players[1]->getDifficultyName();
        if(appSettings.isGameTypes(GameTypes::simulation)) message += "\nDifficulty level of the red bot: " + players[0]->getDifficultyName() + "\nDifficulty level of the yellow bot: " + players[1]->getDifficultyName();
        message += "\nDo you confirm the settings?";

        selectedKey = input::getKeyOption(KeysArray<KeysOption>({
            {KeysArray<Keys>({Keys::key_Enter}), "Yes"},
            {KeysArray<Keys>({Keys::key_Esc}), "No, return"}}),
            &message, true);
            
        if(selectedKey == Keys::key_Esc){
            appSettings.setAppStatus(AppStatus::changeSettings);
            return;
        }
        appSettings.setAppStatus(AppStatus::open);
    }
}// namespace c4game