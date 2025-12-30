#include "board.hpp"

namespace c4game{
	std::string getColorName(TextColors color){
		switch (color){
			case TextColors::none:
				return std::string("None");
			case TextColors::black:
				return std::string("Black");
			case TextColors::red:
				return std::string("Red");
			case TextColors::green:
				return std::string("Green");
			case TextColors::yellow:
				return std::string("Yellow");
			case TextColors::blue:
				return std::string("Blue");
			case TextColors::magenta:
				return std::string("Magenta");
			case TextColors::cyan:
				return std::string("Cyan");
			case TextColors::white:
				return std::string("White");
			case TextColors::bright_black:
				return std::string("Bright Black");
			case TextColors::bright_red:
				return std::string("Bright Red");
			case TextColors::bright_green:
				return std::string("Bright Green");
			case TextColors::bright_yellow:
				return std::string("Bright Yellow");
			case TextColors::bright_blue:
				return std::string("Bright Blue");
			case TextColors::bright_magenta:
				return std::string("Bright Magenta");
			case TextColors::bright_cyan:
				return std::string("Bright Cyan");
			case TextColors::bright_white:
				return std::string("Bright White");
			default:
				return std::string("");
		}
    }
	std::string getColorName(BGColors color){
		switch (color){
			case BGColors::none:
				return std::string("None");
			case BGColors::black:
				return std::string("Black");
			case BGColors::red:
				return std::string("Red");
			case BGColors::green:
				return std::string("Green");
			case BGColors::yellow:
				return std::string("Yellow");
			case BGColors::blue:
				return std::string("Blue");
			case BGColors::magenta:
				return std::string("Magenta");
			case BGColors::cyan:
				return std::string("Cyan");
			case BGColors::white:
				return std::string("White");
			case BGColors::bright_black:
				return std::string("Bright Black");
			case BGColors::bright_red:
				return std::string("Bright Red");
			case BGColors::bright_green:
				return std::string("Bright Green");
			case BGColors::bright_yellow:
				return std::string("Bright Yellow");
			case BGColors::bright_blue:
				return std::string("Bright Blue");
			case BGColors::bright_magenta:
				return std::string("Bright Magenta");
			case BGColors::bright_cyan:
				return std::string("Bright Cyan");
			case BGColors::bright_white:
				return std::string("Bright White");
			default:
				return std::string("");
		}
    }
	Coordinates& Coordinates::move(CheckDirection direction, int offset){
		if(direction == CheckDirection::check_Up || direction == CheckDirection::check_UpLeft || direction == CheckDirection::check_UpRight)
			y -= offset;
		if(direction == CheckDirection::check_Down || direction == CheckDirection::check_DownLeft || direction == CheckDirection::check_DownRight)
			y += offset;
		if (direction == CheckDirection::check_Left || direction == CheckDirection::check_DownLeft || direction == CheckDirection::check_UpLeft)
			x -= offset;
		if(direction == CheckDirection::check_Right || direction == CheckDirection::check_DownRight || direction == CheckDirection::check_UpRight)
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
		status = BoardInfo::gameOn;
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
			boardString += setBGColor(BOARD_BGCOLOR) + " ";
		boardString += "\n ";
		for(int i = 0; i < 7; i++)
			boardString += " " + setBGColor(BGColors::bright_white) + setTextColor(TextColors::black) + "Col" + std::to_string(i + 1) + setBGColor(BOARD_BGCOLOR) + " ";
		boardString += " \n";
		for(int ty = 0; ty < 6; ty++){
			for(int i2 = 0; i2 < 44; i2++)
				boardString += " ";
			boardString += "\n";
			for(int i1 = 0; i1 < 2; i1++){
				boardString += " ";
				for(int tx = 0; tx < 7; tx++){
					boardString += " ";
					if(board[tx][ty] == Checkers::Player1Checker)
						for(int i2 = 0; i2 < 4; i2++)
							boardString += setBGColor(BGColors::red) + " ";
					else if(board[tx][ty] == Checkers::Player2Checker)
						for(int i2 = 0; i2 < 4; i2++)
							boardString += setBGColor(BGColors::yellow) + " ";
					else
						for(int i2 = 0; i2 < 4; i2++)
							boardString += setBGColor(BGColors::none) + " ";
					boardString += setBGColor(BOARD_BGCOLOR) + " ";
				}
				boardString += " \n";
			}
		}
		for(int i2 = 0; i2 < 44; i2++)
			boardString += " ";
		boardString += resetTerminalColors() + "\n\n";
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
		if(countCheckersInLine(coordinates, checker, CheckDirection::check_Right) + countCheckersInLine(coordinates, checker, CheckDirection::check_Left, false) >= 4
		|| countCheckersInLine(coordinates, checker, CheckDirection::check_Down) >= 4
		|| countCheckersInLine(coordinates, checker, CheckDirection::check_DownLeft) + countCheckersInLine(coordinates, checker, CheckDirection::check_UpRight, false) >= 4
		|| countCheckersInLine(coordinates, checker, CheckDirection::check_DownRight) + countCheckersInLine(coordinates, checker, CheckDirection::check_UpLeft, false) >= 4){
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