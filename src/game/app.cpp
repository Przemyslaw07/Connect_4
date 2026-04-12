#include "app.hpp"

namespace c4game{
    void Connect4App::run(){
        while(AppStatus::shouldClose != appStatus){
            switch (appStatus){
            case AppStatus::preparingGame:
                prepareGame();
                break;
            case AppStatus::inGame:
                gameLoop();
                break;
            case AppStatus::gameEnded:
                gameEnded();
                break;
            default:
                break;
            }
        }
    }
    void Connect4App::toggleCurrentPlayer(){
        if(currentPlayer == Players::player1)
            currentPlayer = Players::player2;
        else
            currentPlayer = Players::player1;
    }
    void Connect4App::setPlayerDifficulty(Players player){
        if(player == Players::none) return;
        Keys selectedKey = input::getKeyOption(KeysArray<KeysOption>({
            {KeysArray<Keys>({Keys::key_1}), "Player"},
            {KeysArray<Keys>({Keys::key_2}), "Very Easy"},
            {KeysArray<Keys>({Keys::key_3}), "Easy"},
            {KeysArray<Keys>({Keys::key_4}), "Medium"},
            {KeysArray<Keys>({Keys::key_Esc}), "Return"}}), 
            "Select type of player " + to_string(player == Players::player1 ? "1" : "2"), true);
        if(selectedKey == Keys::key_Esc) return;
        playersDifficulty[(player == Players::player1 ? 0 : 1)] = BasePlayer::createPlayer(static_cast<DifficultyLevel>(static_cast<int>(selectedKey) - 49));
    }
    void Connect4App::setPlayerColor(Players player){
        if(player == Players::none) return;
        c4string message = "Select color of player " + to_string(player == Players::player1 ? "1" : "2") + "\n";
        for(int i = 1; i < 17; i++)
            message += "[" + to_string(i < 10 ? "0" : "") + to_string(i) + "] " + to_string(COLORS_ARRAY[i].BackColor) + "  " + to_string(Color::getDefaultColors()) + " " + to_string(COLORS_ARRAY[i].name) + "\n";
        c4string stringValue;
        int value;
        do{
            stringValue = input::getUnsignedNumberString(message, true);
            if(stringValue == "q") return;
            value = stringValue.convert<int>();
        }while(value < 1 || value > 16);
        board.getPlayerColor(player) = COLORS_ARRAY[value].color;
    }
    void Connect4App::setStartingPlayer(){
        Keys selectedKey = input::getKeyOption(KeysArray<KeysOption>({
            {KeysArray<Keys>({Keys::key_1}), "Player 1"},
            {KeysArray<Keys>({Keys::key_2}), "Player 2"},
            {KeysArray<Keys>({Keys::key_Esc}), "Return"}}), 
            "Select starting player", true);
        if(selectedKey == Keys::key_Esc) return;
        currentPlayer = static_cast<Players>(static_cast<int>(selectedKey) - 48);
    }
    void Connect4App::setBoardColor(){
        c4string message = "Select color of the board\n";
        for(int i = 1; i < 17; i++)
            message += "[" + to_string(i < 10 ? "0"  : "") + to_string(i) + "] " + to_string(COLORS_ARRAY[i].BackColor) + "  " + to_string(Color::getDefaultColors()) + " " + to_string(COLORS_ARRAY[i].name) + "\n";
        c4string stringValue;
        int value;
        do{
            stringValue = input::getUnsignedNumberString(message, true);
            if(stringValue == "q") return;
            value = stringValue.convert<int>();
        }while(value < 1 || value > 16);
        board.getBoardColor() = COLORS_ARRAY[value].color;
    }
    void Connect4App::prepareGame(){
        c4string errorMessage = "Set all values before starting the game";
        std::function<bool(Keys)> condition = [this](Keys key) -> bool { return ((playersDifficulty[0] != nullptr && playersDifficulty[1] != nullptr && currentPlayer != Players::none) ? true : false); };

        Keys selectedKey = input::getKeyOptionWithCondition(KeysArray<KeysOptionWithCondition>({
            {KeysArray<Keys>({Keys::key_1}), "Type of player 1: " + (playersDifficulty[0] != nullptr ? playersDifficulty[0]->getDifficultyName() : "None"), nullptr, nullptr},
            {KeysArray<Keys>({Keys::key_2}), "Type of player 2: " + (playersDifficulty[1] != nullptr ? playersDifficulty[1]->getDifficultyName() : "None"), nullptr, nullptr},
            {KeysArray<Keys>({Keys::key_3}), "Color of player 1: " + to_string(Color::get(board.getPlayerColor(Players::player1)).name) + " " + to_string(Color::get(board.getPlayerColor(Players::player1)).BackColor) + "  " + to_string(Color::getDefaultColors()), nullptr, nullptr},
            {KeysArray<Keys>({Keys::key_4}), "Color of player 2: " + to_string(Color::get(board.getPlayerColor(Players::player2)).name) + " " + to_string(Color::get(board.getPlayerColor(Players::player2)).BackColor) + "  " + to_string(Color::getDefaultColors()), nullptr, nullptr},
            {KeysArray<Keys>({Keys::key_5}), "Color of the board: " + to_string(Color::get(board.getBoardColor()).name) + " " + to_string(Color::get(board.getBoardColor()).BackColor) + "  " + to_string(Color::getDefaultColors()), nullptr, nullptr},
            {KeysArray<Keys>({Keys::key_6}), "Starting player: " + to_string(currentPlayer == Players::none ? "None" : (currentPlayer == Players::player1 ? "Player 1" : "Player 2")), nullptr, nullptr},
            {KeysArray<Keys>({Keys::key_Enter}), "Start Game", condition, &errorMessage},
            {KeysArray<Keys>({Keys::key_Esc}), "Exit", nullptr, nullptr}}), 
            "Game Settings", true);
        switch(selectedKey){
            case Keys::key_1:
                setPlayerDifficulty(Players::player1);
                break;
            case Keys::key_2:
                setPlayerDifficulty(Players::player2);
                break;
            case Keys::key_3:
                setPlayerColor(Players::player1);
                break;
            case Keys::key_4:
                setPlayerColor(Players::player2);
                break;
            case Keys::key_5:
                setBoardColor();
                break;
            case Keys::key_6:
                setStartingPlayer();
                break;
            case Keys::key_Enter:
                appStatus = AppStatus::inGame;
                board.startGame();
                break;
            case Keys::key_Esc:
                appStatus = AppStatus::shouldClose;
                break;
            default:
                break;
        }
    }
    void Connect4App::gameLoop(){
        board.display(true);
        board.dropChecker(playersDifficulty[static_cast<int>(currentPlayer) - 1]->chooseCol(board), (currentPlayer == Players::player1 ? Checkers::Player1Checker : Checkers::Player2Checker));
        if(board.getStatus() == BoardState::gameOver_Quit){
            toggleCurrentPlayer();
            board.clear();
            appStatus = AppStatus::preparingGame;
        }else if(board.getStatus() != BoardState::gameOn){
            appStatus = AppStatus::gameEnded;
            winner = currentPlayer;
            return;
        }
        if(playersDifficulty[0]->getDifficultyName() != "Player" && playersDifficulty[1]->getDifficultyName() != "Player")
            input::getKey(KeysArray<Keys>({Keys::key_Space}), "Press space to see next move", false);
        toggleCurrentPlayer();
    }
    void Connect4App::gameEnded(){
        board.display(true);
        switch (winner){
        case Players::player1:
            output::print("Winner: Player 1 (" + to_string(Color::get(board.getPlayerColor(Players::player1)).name) + ")");
            break;
        case Players::player2:
            output::print("Winner: Player 2 (" + to_string(Color::get(board.getPlayerColor(Players::player2)).name) + ")");
            break;
        case Players::none:
            output::print("Game ended with draw");
            break;
        default:
            output::print("Game ended with error");
            break;
        }
        Keys selectedKey = input::getKeyOption(KeysArray<KeysOption>({
            {KeysArray<Keys>({Keys::key_Enter}), "Yes"},
            {KeysArray<Keys>({Keys::key_Esc}), "No, exit"}}),
            "Do you want to play next game?", false);
            
		if(selectedKey == Keys::key_Esc) appStatus = AppStatus::shouldClose;
        if(selectedKey == Keys::key_Enter){
            toggleCurrentPlayer();
            board.clear();
            appStatus = AppStatus::preparingGame;
        }
    }
}// namespace c4game