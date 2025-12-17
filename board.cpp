#include "board.hpp"

namespace c4game{
	Board::Board(){
		clear();
	}
	void Board::clear(){
		for (int i = 0; i < WIDHT; i++){
			for (int j = 0; j < HEIGHT; j++){
				board[i][j] = Checkers::none;
			}
		}
	}
	void Board::display(bool clearConsole){
		std::string boardString{""};
		if(clearConsole)
        	system("cls");
		for(int i = 0; i < 44; i++)
			boardString += "\x1B[44m "; //blue
		boardString += "\n\x1B[44m ";
		for(int i = 0; i < 7; i++)
			boardString += "\x1B[44m \x1B[47;30mCol" + std::string(1, static_cast<char>(i + 49)) + "\x1B[44m ";
		boardString += "\x1B[44m \n";
		for(int ty = 0; ty < 6; ty++){
			for(int i2 = 0; i2 < 44; i2++)
				boardString += "\x1B[44m "; //blue
			boardString += "\n";
			for(int i1 = 0; i1 < 2; i1++){
				boardString += "\x1B[44m "; //blue
				for(int tx = 0; tx < 7; tx++){
					boardString += "\x1B[44m "; //blue
					if(board[tx][ty] == Checkers::Player1Checker)
						for(int i2 = 0; i2 < 4; i2++)
							boardString += "\x1B[41m "; //red
					else if(board[tx][ty] == Checkers::Player2Checker)
						for(int i2 = 0; i2 < 4; i2++)
							boardString += "\x1B[43m "; //yellow
					else
						for(int i2 = 0; i2 < 4; i2++)
							boardString += "\x1B[0m ";
					boardString += "\x1B[44m "; //blue
				}
				boardString += "\x1B[44m \n"; //blue
			}
		}
		for(int i2 = 0; i2 < 44; i2++)
			boardString += "\x1B[44m "; //blue
		boardString += "\x1B[0m\n\n";
		system("color");
		std::cout << boardString;
	}
	BoardInfo Board::dropChecker(int x, Checkers checker){
		if(x == 8){
			status = BoardInfo::gameOver_Quit;
			return BoardInfo::gameOver_Quit;
		}
		int y = 0;
		while((board[x][y] == Checkers::none) && (y <= 5)){
			y++;
		};
		board[x][y-1] = checker;

		return checkBoard(checker, x, y-1);
	}
	BoardInfo Board::checkBoard(Checkers checker, int x, int y){
		bool winbool = false;
		int amount, tc;
		char value;
		// x
		amount = 1;
		tc = 1;
		value = board[x+tc][y];
		while((x+tc <= 6) && (x+tc >= 0) && (value == checker)){
			amount++;
			tc++;
			value = board[x+tc][y];
		}
		tc = 1;
		value = board[x-tc][y];
		while((x-tc <= 6) && (x-tc >= 0) && (value == checker)){
			amount++;
			tc++;
			value = board[x-tc][y];
		}
		if(amount >= 4) winbool = true;
		// y
		amount = 1;
		tc = 1;
		value = board[x][y+tc];
		while((y+tc <= 5) && (y+tc >= 0) && (value == checker)){
			amount++;
			tc++;
			value = board[x][y+tc];
		}
		if(amount >= 4) winbool = true;
		// xy+-
		amount = 1;
		tc = 1;
		value = board[x+tc][y-tc];
		while((x+tc <= 6) && (x+tc >= 0) && (y-tc <= 5) && (y-tc >= 0) && (value == checker)){
			amount++;
			tc++;
			value = board[x+tc][y-tc];
		}
		tc = 1;
		value = board[x-tc][y+tc];
		while((x-tc <= 6) && (x-tc >= 0) && (y+tc <= 5) && (y+tc >= 0) && (value == checker)){
			amount++;
			tc++;
			value = board[x-tc][y+tc];
		}
		if(amount >= 4) winbool = true;
		// xy++
		amount = 1;
		tc = 1;
		value = board[x+tc][y+tc];
		while((x+tc <= 6) && (x+tc >= 0) && (y+tc <= 5) && (y+tc >= 0) && (value == checker)){
			amount++;
			tc++;
			value = board[x+tc][y+tc];
		}
		tc = 1;
		value = board[x-tc][y-tc];
		while((x-tc <= 6) && (x-tc >= 0) && (y-tc <= 5) && (y-tc >= 0) && (value == checker)){
			amount++;
			tc++;
			value = board[x-tc][y-tc];
		}
		if(amount >= 4) winbool = true;
		amount = 1;
		tc = 1;
		//win check
		if(winbool == true){
			status = BoardInfo::gameOver_Win;
			return BoardInfo::gameOver_Win;
		}else{
			Checkers valuecheck;
			bool draw = true;
			for(int i = 0; i < 7; i++){
				valuecheck = board[i][0];
				if(valuecheck == Checkers::none){
					draw = false;
					break;
				}
			}
			if(draw == true){
				status = BoardInfo::gameOver_Draw;
				return BoardInfo::gameOver_Draw;
			}
			status = BoardInfo::gameOn;
			return BoardInfo::gameOn;
		}
	}
}// namespace c4game