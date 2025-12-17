#pragma once

#include "board.hpp"
#include "inputController.hpp"

#include <cstdlib>
#include <memory>
#include <string>
#include <stdio.h>
#include <conio.h>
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
    class Player : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
    class VeryEasyBot : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
    class EasyBot : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
    class MediumBot : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
    class HardBot : public BasePlayer{
        public:
            int chooseCol(Board& board);
            std::string getDifficultyName();
    };
} // namespace c4game