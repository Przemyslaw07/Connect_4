#pragma once

#include <string>
#include <iostream>
#include <cassert>

namespace c4game{
    enum Checkers{
        none = 0,
        Player1Checker = 1, //red
        Player2Checker = 2 //yellow
    };
    enum BoardInfo{
        gameOn = 0,
        gameOver_Win = 1,
        gameOver_Draw = 2,
        gameOver_Quit = 3
    };
    enum CheckDirection{
        check_Up = 0,
        check_Down = 1,
        check_Right = 2,
        check_Left = 3,
        check_UpRight = 4,
        check_UpLeft = 5,
        check_DownRight = 6,
        check_DownLeft = 7
    };
    class Board{
        public:
            static constexpr int WIDTH = 7;
            static constexpr int HEIGHT = 6;

            Board();
            BoardInfo dropChecker(int x, Checkers checker);
            void display(bool clearConsole);
            void clear();
            BoardInfo getStatus() const { return status; }
            Checkers getChecker(int x, int y) const;
            Checkers tryGetChecker(int x, int y) const; // try get checker if failed return Checker::none
            Checkers getChecker(int x, int y, CheckDirection direction, int offset) const;
            Checkers tryGetChecker(int x, int y, CheckDirection direction, int offset) const;
            int countCheckersInLine(int x, int y, Checkers checker, CheckDirection direction, bool countOrigin = true) const;
            int getNextEmpty(int x) const; // if full or wrong coordinates: -1
            bool isBoardFull() const;

            Board(const Board&) = delete;
            Board& operator=(const Board&) = delete;
        private:
			Checkers board[WIDTH][HEIGHT]; // spots form 0 to WIDTH/HEIGHT - 1
			int columnEmptySpot[WIDTH]; // next spot in column that have none checker (if column full value: -1)
            BoardInfo status;

            BoardInfo checkBoard(Checkers checker, int x, int y);
            void changeCoordinates(int& x, int& y, CheckDirection direction, int offset) const;
    };
}//namespace c4game