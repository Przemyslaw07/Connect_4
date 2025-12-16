#include "app.hpp"

namespace c4game{
    Connect4App::Connect4App() : appStatus{AppStatus::open}, currentPlayer{0} {
        players.resize(2);
    }
    void Connect4App::run(){
        setSettings();
        while (appStatus == AppStatus::open){
            board.display();
            board.dropChecker(players.at(currentPlayer)->chooseCol(board), (currentPlayer == 0 ? Checkers::Player1Checker : Checkers::Player2Checker));
            if(board.getStatus() != BoardInfo::gameOn){
                board.display();
                endGameMessage();
                continue;
            }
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
                printf("\nPlayer 1 (Red) win");
            else
                printf("\nPlayer 2 (Yellow) win");
        }else if(board.getStatus() == BoardInfo::gameOver_Draw){
	        printf("\nDraw");
        }else{
            printf("\nGame Quit");
        }
	    printf("\nDo you want to play next game?\n[Enter] Yes\n[Esc] No, exit");
        int enter;
        do{
            enter = getch();
        }while((enter != 13) && (enter != 27));
        if(enter == 13) nextGame();
        else appStatus = AppStatus::close;
    }
    void Connect4App::nextGame(){
        board.clear();
        changeSettings();
    }
    void Connect4App::changeSettings(){
        system("cls");
        printf("Do you want to change settings?\n[Enter] Yes\n[Esc] No");
        int enter;
        do{
            enter = getch();
        }while((enter != 13) && (enter != 27));
        if(enter == 13) setSettings();
    }
    void Connect4App::setSettings(){
        //set Game Type
        system("cls");
        printf("Do you want to play in single player or multiplayer mode?\n[1] Single player\n[2] Multiplayer\n[3] Simulation\n[Esc] Exit");
        int answermode;
        do{
            answermode = getch();
        }while((answermode != 49) && (answermode != 50) && (answermode != 51) && (answermode != 27));
        if(answermode == 27){
            appStatus = AppStatus::close;
            return;
        }
        gameType = static_cast<GameTypes>(answermode - 49);
        //set Difficulty
        int answerDifficulty;
        switch(gameType){
            case GameTypes::singlePlayer:
                players.at(0) = BasePlayer::createPlayer(DifficultyLevel::player);
                system("cls");
                printf("Which level of difficulty do you choose?\n[1] Very Easy\n[2] Easy\n[3] Medium\n[4] Hard\n[5] Impossible");
                do{
                    answerDifficulty = getch();
                }while((answerDifficulty != 49) && (answerDifficulty != 50) && (answerDifficulty != 51) && (answerDifficulty != 52) && (answerDifficulty != 53));
                players.at(1) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(answerDifficulty - 48));
                break;
            case GameTypes::multiPlayer:
                players.at(0) = BasePlayer::createPlayer(DifficultyLevel::player);
                players.at(1) = BasePlayer::createPlayer(DifficultyLevel::player);
                break;
            case GameTypes::simulation:
                system("cls");
                printf("Select the difficulty level of the yellow bot\n[1] Very Easy\n[2] Easy\n[3] Medium\n[4] Hard\n[5] Impossible");
                do{
                    answerDifficulty = getch();
                }while((answerDifficulty != 49) && (answerDifficulty != 50) && (answerDifficulty != 51) && (answerDifficulty != 52) && (answerDifficulty != 53));
                players.at(0) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(answerDifficulty - 48));
                system("cls");
                printf("Select the difficulty level of the red bot\n[1] Very Easy\n[2] Easy\n[3] Medium\n[4] Hard\n[5] Impossible");
                do{
                    answerDifficulty = getch();
                }while((answerDifficulty != 49) && (answerDifficulty != 50) && (answerDifficulty != 51) && (answerDifficulty != 52) && (answerDifficulty != 53));
                players.at(1) = BasePlayer::createPlayer(static_cast<DifficultyLevel>(answerDifficulty - 48));
        }
        //confirm setting
        system("cls");
        std::cout<<"Mode: "<<getGameTypeName()<<std::endl;
        if(gameType == GameTypes::singlePlayer) std::cout<<"Difficulty: "<<players.at(1)->getDifficultyName()<<std::endl;
        if(gameType == GameTypes::simulation) std::cout<<"Difficulty level of the red bot: "<<players.at(0)->getDifficultyName()<<std::endl<<"Difficulty level of the yellow bot: "<<players.at(1)->getDifficultyName()<<std::endl;
        printf("Do you confirm the settings?\n[Enter] Yes\n[Esc] No, return");
        int answerconf;
        do{
            answerconf = getch();
        }while((answerconf != 13) && (answerconf != 27));
        if(answerconf != 13){
            setSettings();
        }
    }
}// namespace c4game