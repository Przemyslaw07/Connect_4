#include "board.hpp"

namespace c4game{
	Coordinates& Coordinates::move(CheckDirection direction, int offset) noexcept{
		if(direction == CheckDirection::up || direction == CheckDirection::upLeft || direction == CheckDirection::upLeft)
			y -= offset;
		if(direction == CheckDirection::down || direction == CheckDirection::downLeft || direction == CheckDirection::downRight)
			y += offset;
		if (direction == CheckDirection::left || direction == CheckDirection::downLeft || direction == CheckDirection::upLeft)
			x -= offset;
		if(direction == CheckDirection::right || direction == CheckDirection::downRight || direction == CheckDirection::upRight)
			x += offset;
		return *this;
	}
	/* copy and move constructors (maybe to be added)
	Board::Board(const Board& copiedBoard) noexcept{
		for (int i = 0; i < SIZE.x; i++){
			for (int j = 0; j < SIZE.y; j++){
				board[i][j] = copiedBoard.board[i][j];
			}
			emptySpot[i] = copiedBoard.emptySpot[i];
		}
	}
	Board& Board::operator=(const Board& copiedBoard) noexcept{
		if(this == &copiedBoard) return *this;
		for (int i = 0; i < SIZE.x; i++){
			for (int j = 0; j < SIZE.y; j++){
				board[i][j] = copiedBoard.board[i][j];
			}
			emptySpot[i] = copiedBoard.emptySpot[i];
		}
		return *this;
	}
	Board::Board(Board&& movedBoard) noexcept{
		for (int i = 0; i < SIZE.x; i++){
			for (int j = 0; j < SIZE.y; j++){
				board[i][j] = movedBoard.board[i][j];
			}
			emptySpot[i] = movedBoard.emptySpot[i];
		}
		movedBoard.clear();
	}
	Board& Board::operator=(Board&& movedBoard) noexcept{
		if(this == &movedBoard) return *this;
		for (int i = 0; i < SIZE.x; i++){
			for (int j = 0; j < SIZE.y; j++){
				board[i][j] = movedBoard.board[i][j];
			}
			emptySpot[i] = movedBoard.emptySpot[i];
		}
		movedBoard.clear();
		return *this;
	}
	*/
	bool Board::dropChecker(int x, int player) noexcept{
		assert((x >= 0 || x <= SIZE.x - 1) && "Wrong \"x\" input");
		int y = getNextEmpty(x);
		board[x][y] = player;
		emptySpot[x]--;
		return isGameEnded(player, Coordinates{x, y});
	}
	void Board::clear() noexcept{
		for (int i = 0; i < SIZE.x; i++){
			for (int j = 0; j < SIZE.y; j++){
				board[i][j] = 0;
			}
			emptySpot[i] = SIZE.y - 1;
		}
	}
	void Board::display(bool clearConsole){
		c4string boardString{};
		boardString.setBGColor(colors.getBoardColor());
		for(int i = 0; i < 44; i++)
			boardString.addSpace();
		boardString.addBreakLine().addSpace();
		for(int i = 0; i < 7; i++)
			boardString.addSpace().setBGColor(Colors::bright_white).setTextColor(Colors::black).append("Col" + to_string(i + 1)).addSpace(colors.getBoardColor());
		boardString.addSpace().addBreakLine();
		for(int ty = 0; ty < 6; ty++){
			for(int i2 = 0; i2 < 44; i2++)
				boardString.addSpace();
			boardString.addBreakLine();
			for(int i1 = 0; i1 < 2; i1++){
				boardString.addSpace();
				for(int tx = 0; tx < 7; tx++){
				boardString.addSpace();
					if(board[tx][ty] == 1)
						for(int i2 = 0; i2 < 4; i2++)
							boardString.addSpace(colors.getPlayerColor(1));
					else if(board[tx][ty] == 2)
						for(int i2 = 0; i2 < 4; i2++)
							boardString.addSpace(colors.getPlayerColor(2));
					else
						for(int i2 = 0; i2 < 4; i2++)
							boardString.addSpace(Colors::none);
					boardString.addSpace(colors.getBoardColor());
				}
				boardString.addSpace().addBreakLine();
			}
		}
		for(int i2 = 0; i2 < 44; i2++)
			boardString.addSpace();
		boardString.resetColors().addBreakLine();
		output::print(boardString, clearConsole);
	}
	int Board::countCheckersInLine(Coordinates coordinates, int player, CheckDirection direction, bool countOrigin) const noexcept{
		int amount = 0;
		while(isInsideBoard(coordinates) && player == getChecker(coordinates)){
			amount++;
			coordinates.move(direction);
		}
		if(!countOrigin && amount > 0)
			amount--;
		return amount;
	}
	int Board::getChecker(Coordinates coordinates) const noexcept{
		if(isInsideBoard(coordinates))
			return board[coordinates.x][coordinates.y]; 
		return -1;
	}
    int Board::getChecker(Coordinates coordinates, CheckDirection direction, int offset) const noexcept{
		coordinates.move(direction, offset);
		return getChecker(coordinates);
	}
	bool Board::isGameEnded(int player, Coordinates coordinates) const noexcept{
		if(countCheckersInLine(coordinates, player, CheckDirection::right) + countCheckersInLine(coordinates, player, CheckDirection::left, false) >= 4
		|| countCheckersInLine(coordinates, player, CheckDirection::down) >= 4
		|| countCheckersInLine(coordinates, player, CheckDirection::downLeft) + countCheckersInLine(coordinates, player, CheckDirection::upRight, false) >= 4
		|| countCheckersInLine(coordinates, player, CheckDirection::downRight) + countCheckersInLine(coordinates, player, CheckDirection::upLeft, false) >= 4
		|| isBoardFull())
			return true;
		return false;
	}
}// namespace c4game