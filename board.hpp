#pragma once

#include <cstdlib>
#include <stdio.h>
#include <conio.h>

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
    class Board{
        public:
            Board();
            BoardInfo dropChecker(int x, Checkers checker);
            void display();
            void clear();
            BoardInfo getStatus() const { return status; }
            Checkers getData(int x, int y) const { return board[x][y]; }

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