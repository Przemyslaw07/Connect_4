#pragma once

#include <string>
#include <iostream>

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
            Board();
            BoardInfo dropChecker(int x, Checkers checker);
            void display(bool clearConsole);
            void clear();
            BoardInfo getStatus() const { return status; }
            Checkers getChecker(int x, int y) const { return board[x][y]; }
            int countCheckersInLine(int x, int y, Checkers checker, CheckDirection direction, bool countOrigin = true) const;
            bool isBoardFull();

            Board(const Board&) = delete;
            Board& operator=(const Board&) = delete;
        private:
            static constexpr int WIDHT = 7;
            static constexpr int HEIGHT = 6;

			Checkers board[WIDHT][HEIGHT];
            BoardInfo status;

            BoardInfo checkBoard(Checkers checker, int x, int y);
    };
}//namespace c4game