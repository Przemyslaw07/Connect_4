#pragma once

#include <string>
#include <iostream>
#include <cassert>

namespace c4game{
    enum struct Checkers{
        none = 0,
        Player1Checker = 1, //red
        Player2Checker = 2 //yellow
    };
    enum struct BoardInfo{
        gameOn = 0,
        gameOver_Win = 1,
        gameOver_Draw = 2,
        gameOver_Quit = 3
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
    enum struct TextColors : int{
        none = 39,
        black = 30,
        red = 31,
        green = 32,
        yellow = 33,
        blue = 34,
        magenta = 35,
        cyan = 36,
        white = 37,
        bright_black = 90,
        bright_red = 91,
        bright_green = 92,
        bright_yellow = 93,
        bright_blue = 94,
        bright_magenta = 95,
        bright_cyan = 96,
        bright_white = 97
    };
    std::string getColorName(TextColors color);
    inline std::string setTextColor(TextColors color){
        return std::string("\x1B[" + std::to_string(static_cast<int>(color)) + "m");
    }
    enum struct BGColors : int{
        none = 49,
        black = 40,
        red = 41,
        green = 42,
        yellow = 43,
        blue = 44,
        magenta = 45,
        cyan = 46,
        white = 47,
        bright_black = 100,
        bright_red = 101,
        bright_green = 102,
        bright_yellow = 103,
        bright_blue = 104,
        bright_magenta = 105,
        bright_cyan = 106,
        bright_white = 107
    };
    std::string getColorName(BGColors color);
    inline std::string setBGColor(BGColors color){
        return std::string("\x1B[" + std::to_string(static_cast<int>(color)) + "m");
    }
    inline std::string resetTerminalColors(){
        return std::string("\x1B[0m");
    }
    constexpr BGColors BOARD_BGCOLOR = BGColors::blue; 
    constexpr BGColors PLAYERS_BGCOLORS[]{
        BGColors::red, BGColors::green, BGColors::yellow, BGColors::magenta, BGColors::cyan, 
        BGColors::bright_red, BGColors::bright_green, BGColors::bright_yellow, BGColors::bright_magenta, BGColors::bright_cyan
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
            BoardInfo dropChecker(int x, Checkers checker);
            void display(bool clearConsole);
            void clear();
            BoardInfo getStatus() const { return status; }
            Checkers getChecker(Coordinates coordinates) const;
            Checkers tryGetChecker(Coordinates coordinates) const; // try get checker if failed return Checker::none
            Checkers getChecker(Coordinates coordinates, CheckDirection direction, int offset) const;
            Checkers tryGetChecker(Coordinates coordinates, CheckDirection direction, int offset) const;
            int countCheckersInLine(Coordinates coordinates, Checkers checker, CheckDirection direction, bool countOrigin = true) const;
            int getNextEmpty(int x) const; // if full or wrong coordinates: -1
            bool isBoardFull() const;
            bool isInsideBoard(Coordinates coordinates) const;

            Board(const Board&) = delete;
            Board& operator=(const Board&) = delete;
        private:
			Checkers board[BOARD_SIZE.x][BOARD_SIZE.y]; // spots form 0 to WIDTH/HEIGHT - 1
			int columnEmptySpot[BOARD_SIZE.x]; // next spot in column that have none checker (if column full value: -1)
            BoardInfo status;

            BoardInfo checkBoard(Checkers checker, Coordinates coordinates);
    };
}//namespace c4game