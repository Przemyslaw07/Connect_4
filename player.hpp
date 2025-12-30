#pragma once

#include "board.hpp"
#include "inputController.hpp"

#include <memory>
#include <string>
#include <ctime>
#include <vector>
#include <iostream>

namespace c4game{
    enum DifficultyLevel{
        player = 0,
        veryeasy = 1,
        easy = 2,
        medium = 3,
        hard = 4
    };

    class BasePlayer{
        public:
            static std::unique_ptr<BasePlayer> createPlayer(DifficultyLevel difficultyLevel);
            virtual int chooseCol(Board& board) = 0;
            virtual std::string getDifficultyName() = 0;
            virtual ~BasePlayer() = default;
    };
    /*
    Player:
    Player chooses where to drop checker
    */
    class Player : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
    /*
    VeryEasyBot:
    Checks how many checkers there are around the spot and drops checker where the number is the highest
    */
    class VeryEasyBot : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
    /*
    EasyBot:
    Checks the height and length of checkers lines around the spot and drops checker where the total points number is the highest.
    Points:
        Height:
            1 <- +2
            2 <- +6
            3 <- +8
            4 <- +4
        Lines:
            1 <- +10
            2 <- +30
            3 <- +70
    */
    class EasyBot : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
    /*
    MediumBot:
    Checks the height and length of checkers lines around the spot, taking into account the line block, and drops the checker at the spot where the total number of points is the highest.
    Points:
        Height:
            0 <- +1
            1 <- +3
            2 <- +8
            3 <- +5
            4 <- +3
        Y axis:
            Player1Checkers:
                1 <- +10 (if at least 3 seats in the line are available)
                2 <- +100 (if at least 2 seats in the line are available)
                3 <- +3000
            Player2Checkers:
                1 <- +50 (if at least 3 seats in the line are available)
                2 <- +100 (if at least 2 seats in the line are available)
                3 <- +5000
        Other axes:
            Player1Checkers:
                1 <- +10 (No line block)
                2 <- +100 (Only 1 line block)
                2 <- +2000 (No line block)
                3 <- +3000
            Player2Checkers:
                2 <- +10 (Only 1 line block)
                2 <- +50 (No line block)
                3 <- +5000
    */
    class MediumBot : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
    /*
    HardBot:
    */
    class HardBot : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
} // namespace c4game