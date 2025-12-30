#include "board.hpp"

namespace c4game{
	Coordinates& Coordinates::move(CheckDirection direction, int offset){
		if(direction == check_Up || direction == check_UpLeft || direction == check_UpRight)
			y -= offset;
		if(direction == check_Down || direction == check_DownLeft || direction == check_DownRight)
			y += offset;
		if (direction == check_Left || direction == check_DownLeft || direction == check_UpLeft)
			x -= offset;
		if(direction == check_Right || direction == check_DownRight || direction == check_UpRight)
			x += offset;
		return *this;
	}
	Board::Board(){
		clear();
	}
	void Board::clear(){
		for (int i = 0; i < BOARD_SIZE.x; i++){
			for (int j = 0; j < BOARD_SIZE.y; j++){
				board[i][j] = Checkers::none;
			}
			columnEmptySpot[i] = BOARD_SIZE.y - 1;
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

		return checkBoard(checker, Coordinates{x, y});
	}
    Checkers Board::getChecker(Coordinates coordinates) const { 
		assert((coordinates.x >= 0 && coordinates.y >= 0 && coordinates.x < BOARD_SIZE.x && coordinates.y < BOARD_SIZE.y) && "Coordinates out of scope");
		return board[coordinates.x][coordinates.y]; 
	}
    Checkers Board::tryGetChecker(Coordinates coordinates) const { 
		if(coordinates.x >= 0 && coordinates.y >= 0 && coordinates.x < BOARD_SIZE.x && coordinates.y < BOARD_SIZE.y)
			return board[coordinates.x][coordinates.y]; 
		return Checkers::none;
	}
    Checkers Board::getChecker(Coordinates coordinates, CheckDirection direction, int offset) const{
		coordinates.move(direction, offset);
		return getChecker(coordinates);
	}
    Checkers Board::tryGetChecker(Coordinates coordinates, CheckDirection direction, int offset) const{
		coordinates.move(direction, offset);
		if(coordinates.x >= 0 && coordinates.y >= 0 && coordinates.x < BOARD_SIZE.x && coordinates.y < BOARD_SIZE.y){
			return tryGetChecker(coordinates);
		}
		return Checkers::none;
	}
	int Board::countCheckersInLine(Coordinates coordinates, Checkers checker, CheckDirection direction, bool countOrigin) const{
		int amount = 0;
		while((coordinates.x <= (BOARD_SIZE.x - 1)) && (coordinates.x >= 0) && (coordinates.y <= (BOARD_SIZE.y - 1)) && (coordinates.y >= 0) && (checker == getChecker(coordinates))){
			amount++;
			coordinates.move(direction);
		}
		if(!countOrigin && amount > 0)
			amount--;
		return amount;
	}
	int Board::getNextEmpty(int x) const{
		if(x >= 0 && x < BOARD_SIZE.x)
			return columnEmptySpot[x];
		return -1;
	}
	bool Board::isBoardFull() const{
		for(int i = 0; i < BOARD_SIZE.x; i++){
			if(getNextEmpty(i) != -1)
				return false;
		}
		return true;
	}
    bool Board::isInsideBoard(Coordinates coordinates) const{
		if(coordinates.x >= 0 && coordinates.x < BOARD_SIZE.x && coordinates.y >= 0 && coordinates.y < BOARD_SIZE.y)
			return true;
		return false;
	}
	BoardInfo Board::checkBoard(Checkers checker, Coordinates coordinates){
		if(countCheckersInLine(coordinates, checker, check_Right) + countCheckersInLine(coordinates, checker, check_Left, false) >= 4
		|| countCheckersInLine(coordinates, checker, check_Down) >= 4
		|| countCheckersInLine(coordinates, checker, check_DownLeft) + countCheckersInLine(coordinates, checker, check_UpRight, false) >= 4
		|| countCheckersInLine(coordinates, checker, check_DownRight) + countCheckersInLine(coordinates, checker, check_UpLeft, false) >= 4){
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
}// namespace c4game