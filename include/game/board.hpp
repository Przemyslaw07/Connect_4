#pragma once

#include <terminalController.hpp>
#include <colors.hpp>
#include <c4string.hpp>
#include "player.hpp"

namespace c4game{
    enum struct Checkers{
        none = 0,
        Player1Checker = 1, //red
        Player2Checker = 2 //yellow
    };
    enum struct BoardState{
        gameReady = 0,
        gameOn = 1,
        gameOver_Win = 2,
        gameOver_Draw = 3,
        gameOver_Quit = 4
    };
    enum struct CheckDirection{
        check_Up = 0,
        check_Down = 1,
        check_Right = 2,
        check_Left = 3,
        check_UpRight = 4,
        check_UpLeft = 5,
        check_DownRight = 6,
        check_DownLeft = 7
    };
    constexpr CheckDirection CHECK_AXES[3][2]{
        {CheckDirection::check_Right, CheckDirection::check_Left}, 
        {CheckDirection::check_DownLeft, CheckDirection::check_UpRight}, 
        {CheckDirection::check_DownRight, CheckDirection::check_UpLeft}
    };
    struct Coordinates{
        int x;
        int y;
        Coordinates& move(CheckDirection direction, int offset = 1);
    };
    class Board{
        public:
            static constexpr Coordinates BOARD_SIZE{7, 6};

            Board();
            Board(const Board&);
            Board& operator=(const Board&);
            Board(Board&&) noexcept;
            Board& operator=(Board&&) noexcept;

            BoardState dropChecker(int x, Checkers checker);
            void display(bool clearConsole);
            void clear();
            void startGame() noexcept;
            BoardState getStatus() const { return status; }
            Checkers getChecker(Coordinates coordinates) const;
            Checkers tryGetChecker(Coordinates coordinates) const; // try get checker if failed return Checker::none
            Checkers getChecker(Coordinates coordinates, CheckDirection direction, int offset) const;
            Checkers tryGetChecker(Coordinates coordinates, CheckDirection direction, int offset) const;
            int countCheckersInLine(Coordinates coordinates, Checkers checker, CheckDirection direction, bool countOrigin = true) const;
            int getNextEmpty(int x) const; // if full or wrong coordinates: -1
            bool isBoardFull() const;
            bool isInsideBoard(Coordinates coordinates) const;

            inline Colors& getPlayerColor(Players player){ return playerColor[(player == Players::player1 ? 0 : 1)]; }
            inline Colors& getBoardColor(){ return boardColor; }
        private:
			Checkers board[BOARD_SIZE.x][BOARD_SIZE.y]; // spots form 0 to WIDTH/HEIGHT - 1
			int columnEmptySpot[BOARD_SIZE.x]; // next spot in column that have none checker (if column full value: -1)
            BoardState status;
            Colors playerColor[2]{Colors::red, Colors::yellow};
            Colors boardColor{Colors::blue};

            BoardState checkBoardInfo(Checkers checker, Coordinates coordinates);
    };
}//namespace c4game