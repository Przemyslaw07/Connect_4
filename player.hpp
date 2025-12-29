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
    Checks the height and lines of the checkers around the spot and drops checker where the total points number is the highest.
    Points:
        Height:
            1 <- +2
            2 <- +6
            3 <- +8
            4 <- +4
        Lines:
            1 <- +10
            2 <- +30
            3+ <- +70
    */
    class EasyBot : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
    /*
    MediumBot:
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