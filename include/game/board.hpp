#pragma once

#include <terminalController.hpp>
#include <colors.hpp>
#include <c4string.hpp>
#include "player.hpp"

#include <cassert>

namespace c4game{
    enum struct CheckDirection{
        up = 0,
        down = 1,
        right = 2,
        left = 3,
        upRight = 4,
        upLeft = 5,
        downRight = 6,
        downLeft = 7
    };
    struct Coordinates{
        int x;
        int y;
        Coordinates& move(CheckDirection direction, int offset = 1) noexcept;
    };
    class Board{
        public:
            static constexpr Coordinates SIZE{7, 6};
            class{
                Colors playerColor[2]{Colors::red, Colors::yellow};
                Colors boardColor{Colors::blue};
                public:
                    inline Colors& getPlayerColor(int index) noexcept{ assert((index >= 1 || index <= 2) && "Wrong player index"); return playerColor[index - 1]; };
                    inline Colors& getBoardColor() noexcept{ return boardColor; }
            } colors;

	        /* copy and move constructors (maybe to be added)
            Board(const Board&);
            Board& operator=(const Board&);
            Board(Board&&) noexcept;
            Board& operator=(Board&&) noexcept;
            */
            Board(){ clear(); }
            Board(const Board&) = delete;
            Board& operator=(const Board&) = delete;
            Board(Board&&) = delete;
            Board& operator=(Board&&) = delete;

            // returns true if game ended
            bool dropChecker(int x, int player) noexcept;
            inline bool isBoardFull() const noexcept{ for(int i = 0; i < SIZE.x; i++) if(getNextEmpty(i) != -1) return false; return true; }
            // clears board data
            void clear() noexcept;
            // if full or wrong coordinates: -1
            inline int getNextEmpty(int x) const noexcept{ if(x >= 0 && x < SIZE.x) return emptySpot[x]; return -1; }
            // displays the board
            void display(bool clearConsole);
            // counts checkers in line from coordinates in direction
            int countCheckersInLine(Coordinates coordinates, int player, CheckDirection direction, bool countOrigin = true) const noexcept;
            // checks checker at coordinates; returns -1 if off of the board
            int getChecker(Coordinates coordinates) const noexcept;
            // checks checker at coordinates moved in direction by offset; returns -1 if off of the board
            int getChecker(Coordinates coordinates, CheckDirection direction, int offset) const noexcept;
            // checks if coordinates are in the board
            inline bool isInsideBoard(Coordinates coordinates) const noexcept{ if(coordinates.x >= 0 && coordinates.x < SIZE.x && coordinates.y >= 0 && coordinates.y < SIZE.y)	return true; return false; }
        private:
            // spots form 0 to WIDTH/HEIGHT - 1
            int board[SIZE.x][SIZE.y];
            // next spot in column that have none checker (if column full value: -1)
            int emptySpot[SIZE.x];
            // checks if game ended
            bool isGameEnded(int player, Coordinates coordinates) const noexcept;
    };
}//namespace c4game