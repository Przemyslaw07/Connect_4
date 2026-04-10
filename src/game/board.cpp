#include "board.hpp"

namespace c4game{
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
	Board::Board::Board(){
		clear();
	}
	Board::Board(const Board& copiedBoard) : status(copiedBoard.status){
		for (int i = 0; i < BOARD_SIZE.x; i++){
			for (int j = 0; j < BOARD_SIZE.y; j++){
				board[i][j] = copiedBoard.board[i][j];
			}
			columnEmptySpot[i] = copiedBoard.columnEmptySpot[i];
		}
	}
	Board& Board::operator=(const Board& copiedBoard){
		if(this == &copiedBoard) return *this;
		for (int i = 0; i < BOARD_SIZE.x; i++){
			for (int j = 0; j < BOARD_SIZE.y; j++){
				board[i][j] = copiedBoard.board[i][j];
			}
			columnEmptySpot[i] = copiedBoard.columnEmptySpot[i];
		}
		status = copiedBoard.status;
		return *this;
	}
	Board::Board(Board&& movedBoard) noexcept : status(movedBoard.status){
		for (int i = 0; i < BOARD_SIZE.x; i++){
			for (int j = 0; j < BOARD_SIZE.y; j++){
				board[i][j] = movedBoard.board[i][j];
			}
			columnEmptySpot[i] = movedBoard.columnEmptySpot[i];
		}
		status = movedBoard.status;
		movedBoard.clear();
	}
	Board& Board::operator=(Board&& movedBoard) noexcept{
		if(this == &movedBoard) return *this;
		for (int i = 0; i < BOARD_SIZE.x; i++){
			for (int j = 0; j < BOARD_SIZE.y; j++){
				board[i][j] = movedBoard.board[i][j];
			}
			columnEmptySpot[i] = movedBoard.columnEmptySpot[i];
		}
		status = movedBoard.status;
		movedBoard.clear();
		return *this;
	}
	void Board::clear(){
		for (int i = 0; i < BOARD_SIZE.x; i++){
			for (int j = 0; j < BOARD_SIZE.y; j++){
				board[i][j] = Checkers::none;
			}
			columnEmptySpot[i] = BOARD_SIZE.y - 1;
		}
		status = BoardState::gameReady;
	}
	void Board::startGame() noexcept{
		if(status == BoardState::gameReady)
			status = BoardState::gameOn;
	}
	void Board::display(bool clear){
		c4string boardString{};
		boardString.setBGColor(colors::BOARD_BGCOLOR);
		for(int i = 0; i < 44; i++)
			boardString.addSpace();
		boardString.addBreakLine().addSpace();
		for(int i = 0; i < 7; i++)
			boardString.addSpace().setBGColor(colors::BGColors::bright_white).setTextColor(colors::TextColors::black).append("Col" + to_string(i + 1)).addSpace(colors::BOARD_BGCOLOR);
		boardString.addSpace().addBreakLine();
		for(int ty = 0; ty < 6; ty++){
			for(int i2 = 0; i2 < 44; i2++)
				boardString.addSpace();
			boardString.addBreakLine();
			for(int i1 = 0; i1 < 2; i1++){
				boardString.addSpace();
				for(int tx = 0; tx < 7; tx++){
				boardString.addSpace();
					if(board[tx][ty] == Checkers::Player1Checker)
						for(int i2 = 0; i2 < 4; i2++)
							boardString.addSpace(colors::BGColors::red);
					else if(board[tx][ty] == Checkers::Player2Checker)
						for(int i2 = 0; i2 < 4; i2++)
							boardString.addSpace(colors::BGColors::yellow);
					else
						for(int i2 = 0; i2 < 4; i2++)
							boardString.addSpace(colors::BGColors::none);
					boardString.addSpace(colors::BOARD_BGCOLOR);
				}
				boardString.addSpace().addBreakLine();
			}
		}
		for(int i2 = 0; i2 < 44; i2++)
			boardString.addSpace();
		boardString.resetColors().addBreakLine();
		terminalController::output::print(boardString, clear);
	}
	BoardState Board::dropChecker(int x, Checkers checker){
		if(x == 8){
			status = BoardState::gameOver_Quit;
			return BoardState::gameOver_Quit;
		}
		int y = getNextEmpty(x);
		board[x][y] = checker;
		columnEmptySpot[x]--;

		return checkBoardInfo(checker, Coordinates{x, y});
	}
    Checkers Board::getChecker(Coordinates coordinates) const { 
		if(!(coordinates.x >= 0 && coordinates.y >= 0 && coordinates.x < BOARD_SIZE.x && coordinates.y < BOARD_SIZE.y))
			throw std::out_of_range("getChecker: Coordinates out of scope");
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
	BoardState Board::checkBoardInfo(Checkers checker, Coordinates coordinates){
		if(countCheckersInLine(coordinates, checker, CheckDirection::check_Right) + countCheckersInLine(coordinates, checker, CheckDirection::check_Left, false) >= 4
		|| countCheckersInLine(coordinates, checker, CheckDirection::check_Down) >= 4
		|| countCheckersInLine(coordinates, checker, CheckDirection::check_DownLeft) + countCheckersInLine(coordinates, checker, CheckDirection::check_UpRight, false) >= 4
		|| countCheckersInLine(coordinates, checker, CheckDirection::check_DownRight) + countCheckersInLine(coordinates, checker, CheckDirection::check_UpLeft, false) >= 4){
			status = BoardState::gameOver_Win;
			return BoardState::gameOver_Win;
		}
		if(isBoardFull()){
			status = BoardState::gameOver_Draw;
			return BoardState::gameOver_Draw;
		}
		status = BoardState::gameOn;
		return BoardState::gameOn;
	}
}// namespace c4game