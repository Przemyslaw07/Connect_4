#include "app.hpp"

namespace c4game{
    Connect4App::Connect4App() : appStatus{AppStatus::open}, currentPlayer{0} {
        players.resize(2);
    }
    void Connect4App::run(){
        std::vector simulationWaitKeys{key_Space};
        std::string simulationWaitString("Press space to see next move");
        setSettings();
        while (appStatus == AppStatus::open){
            board.display(true);
            board.dropChecker(players.at(currentPlayer)->chooseCol(board), (currentPlayer == 0 ? Checkers::Player1Checker : Checkers::Player2Checker));
            if(board.getStatus() != BoardInfo::gameOn){
                board.display(true);
                endGameMessage();
                continue;
            }
            if(gameType == simulation)
                InputController::getKey(&simulationWaitKeys, &simulationWaitString, false);
            currentPlayer = (currentPlayer + 1) & 1;
        }
    }
    std::string Connect4App::getGameTypeName(){
        if(gameType == GameTypes::singlePlayer)
            return std::string("SinglePlayer");
        if(gameType == GameTypes::multiPlayer)
            return std::string("MultiPlayer");
        if(gameType == GameTypes::simulation)
            return std::string("Simulation");
        return std::string("");
    }
    void Connect4App::endGameMessage(){
        if(board.getStatus() == BoardInfo::gameOver_Win){
            if(currentPlayer == 0)
                std::cout << "Player 1 (Red) win" << std::endl;
            else
                std::cout << "Player 2 (Yellow) win" << std::endl;
        }else if(board.getStatus() == BoardInfo::gameOver_Draw){
	        std::cout << "Draw" << std::endl;
        }else{
            std::cout << "Game Quit" << std::endl;
        }

        std::string message = "Do you want to play next game?";
		std::vector<KeysOption> option;
		option.push_back(KeysOption{std::vector<Keys>{key_Enter}, std::string("Yes")});
		option.push_back(KeysOption{std::vector<Keys>{key_Esc}, std::string("No, exit")});

        Keys selectedKey = InputController::getKeyOption(option, &message, false);
		if(selectedKey == key_Esc) appStatus = AppStatus::close;
        if(selectedKey == key_Enter) nextGame();
    }
    void Connect4App::nextGame(){
        board.clear();
        changeSettings();
    }
    void Connect4App::changeSettings(){
        std::string message = "Do you want to change settings?";
		std::vector<KeysOption> option;
		option.push_back(KeysOption{std::vector<Keys>{key_Enter}, std::string("Yes")});
		option.push_back(KeysOption{std::vector<Keys>{key_Esc}, std::string("No")});

        Keys selectedKey = InputController::getKeyOption(option, &message, true);
        if(selectedKey == key_Enter) setSettings();
    }
    void Connect4App::setSettings(){
        std::string message;
        std::vector<KeysOption> option;
        Keys selectedKey;
        //set Game Type
        message = "Do you want to play in single player or multiplayer mode?";
		option.push_back(KeysOption{std::vector<Keys>{key_1}, std::string("Single player")});
		option.push_back(KeysOption{std::vector<Keys>{key_2}, std::string("Multiplayer")});
		option.push_back(KeysOption{std::vector<Keys>{key_3}, std::string("Simulation")});
		option.push_back(KeysOption{std::vector<Keys>{key_Esc}, std::string("Exit")});

        selectedKey = InputController::getKeyOption(option, &message, true);
		if(selectedKey == key_Esc){
            appStatus = AppStatus::close;
            return;
        }
        gameType = static_cast<GameTypes>(static_cast<int>(selectedKey) - 49);
        //set Difficulty
        switch(gameType){
            case GameTypes::singlePlayer:
                message = "Which level of difficulty do you choose?";
                option.clear();
                option.push_back(KeysOption{std::vector<Keys>{key_1}, std::string("Very Easy")});
                option.push_back(KeysOption{std::vector<Keys>{key_2}, std::string("Easy")});
                option.push_back(KeysOption{std::vector<Keys>{key_3}, std::string("Medium")});
                option.push_back(KeysOption{std::vector<Keys>{key_4}, std::string("Hard")});

                selectedKey = InputController::getKeyOption(option, &message, true);

                players.at(0) = BasePlayer::createPlayer(DifficultyLevel::player);
                players.at(1) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));
                break;
            case GameTypes::multiPlayer:
                players.at(0) = BasePlayer::createPlayer(DifficultyLevel::player);
                players.at(1) = BasePlayer::createPlayer(DifficultyLevel::player);
                break;
            case GameTypes::simulation:
                option.clear();
                option.push_back(KeysOption{std::vector<Keys>{key_1}, std::string("Very Easy")});
                option.push_back(KeysOption{std::vector<Keys>{key_2}, std::string("Easy")});
                option.push_back(KeysOption{std::vector<Keys>{key_3}, std::string("Medium")});
                option.push_back(KeysOption{std::vector<Keys>{key_4}, std::string("Hard")});

                
                message = "Select the difficulty level of the red bot";
                selectedKey = InputController::getKeyOption(option, &message, true);
                players.at(0) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));

                message = "Select the difficulty level of the yellow bot";
                selectedKey = InputController::getKeyOption(option, &message, true);
                players.at(1) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 48));
        }
        //confirm setting
        message = "Mode: " + getGameTypeName();
        if(gameType == GameTypes::singlePlayer) message += "\nDifficulty: " + players.at(1)->getDifficultyName();
        if(gameType == GameTypes::simulation) message += "\nDifficulty level of the red bot: " + players.at(0)->getDifficultyName() + "\nDifficulty level of the yellow bot: " + players.at(1)->getDifficultyName();
        message += "\nDo you confirm the settings?";
        option.clear();
        option.push_back(KeysOption{std::vector<Keys>{key_Enter}, std::string("Yes")});
        option.push_back(KeysOption{std::vector<Keys>{key_Esc}, std::string("No, return")});

        selectedKey = InputController::getKeyOption(option, &message, true);
        if(selectedKey == key_Esc)
            setSettings();
    }
}// namespace c4game