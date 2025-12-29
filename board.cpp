#include "board.hpp"

namespace c4game{
	Board::Board(){
		clear();
	}
	void Board::clear(){
		for (int i = 0; i < WIDTH; i++){
			for (int j = 0; j < HEIGHT; j++){
				board[i][j] = Checkers::none;
			}
			columnEmptySpot[i] = HEIGHT - 1;
		}
	}
	void Board::display(bool clearConsole){
		std::string boardString{""};
		if(clearConsole){
			#ifdef _WIN32
        		system("cls");
			#else
        		system("clear");
			#endif
		}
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
		#ifdef _WIN32
			system("color");
		#endif
		std::cout << boardString;
	}
	BoardInfo Board::dropChecker(int x, Checkers checker){
		if(x == 8){
			status = BoardInfo::gameOver_Quit;
			return BoardInfo::gameOver_Quit;
		}
		int y = getNextEmpty(x);
		board[x][y] = checker;
		columnEmptySpot[x]--;

		return checkBoard(checker, x, y);
	}
    Checkers Board::getChecker(int x, int y) const { 
		assert((x >= 0 && y >= 0 && x < WIDTH && y < HEIGHT) && "Coordinates out of scope");
		return board[x][y]; 
	}
    Checkers Board::tryGetChecker(int x, int y) const { 
		if(x >= 0 && y >= 0 && x < WIDTH && y < HEIGHT)
			return board[x][y]; 
		return Checkers::none;
	}
    Checkers Board::getChecker(int x, int y, CheckDirection direction, int offset) const{
		changeCoordinates(x, y, direction, offset);
		return getChecker(x, y);
	}
    Checkers Board::tryGetChecker(int x, int y, CheckDirection direction, int offset) const{
		changeCoordinates(x, y, direction, offset);
		if(x >= 0 && y >= 0 && x < WIDTH && y < HEIGHT){
			return tryGetChecker(x, y);
		}
		return Checkers::none;
	}
	int Board::countCheckersInLine(int x, int y, Checkers checker, CheckDirection direction, bool countOrigin) const{
		int amount = 0;
		while((x <= (WIDTH - 1)) && (x >= 0) && (y <= (HEIGHT - 1)) && (y >= 0) && (checker == getChecker(x, y))){
			amount++;
			changeCoordinates(x, y, direction, 1);
		}
		if(!countOrigin && amount > 0)
			amount--;
		return amount;
	}
	int Board::getNextEmpty(int x) const{
		if(x >= 0 && x < WIDTH)
			return columnEmptySpot[x];
		return -1;
	}
	bool Board::isBoardFull() const{
		for(int i = 0; i < WIDTH; i++){
			if(getNextEmpty(i) != -1)
				return false;
		}
		return true;
	}
	BoardInfo Board::checkBoard(Checkers checker, int x, int y){
		if(countCheckersInLine(x, y, checker, check_Right) + countCheckersInLine(x, y, checker, check_Left, false) >= 4
		|| countCheckersInLine(x, y, checker, check_Down) >= 4
		|| countCheckersInLine(x, y, checker, check_DownLeft) + countCheckersInLine(x, y, checker, check_UpRight, false) >= 4
		|| countCheckersInLine(x, y, checker, check_DownRight) + countCheckersInLine(x, y, checker, check_UpLeft, false) >= 4){
			status = BoardInfo::gameOver_Win;
			return BoardInfo::gameOver_Win;
		}
		if(isBoardFull()){
			status = BoardInfo::gameOver_Draw;
			return BoardInfo::gameOver_Draw;
		}
		status = BoardInfo::gameOn;
		return BoardInfo::gameOn;
	}
	void Board::changeCoordinates(int& x, int& y, CheckDirection direction, int offset) const{
		if(direction == check_Up || direction == check_UpLeft || direction == check_UpRight)
			y -= offset;
		if(direction == check_Down || direction == check_DownLeft || direction == check_DownRight)
			y += offset;
		if (direction == check_Left || direction == check_DownLeft || direction == check_UpLeft)
			x -= offset;
		if(direction == check_Right || direction == check_DownRight || direction == check_UpRight)
			x += offset;
	}
}// namespace c4game