#pragma once

#include <terminalController.hpp>

#include <memory>
#include <ctime>
#include <functional>
#include <map>

/*
Macro that binds player class to enum value
Must be called in every player class (as private member)
*/
#define REGISTER_PLAYER(ClassName, EnumValue) \
    inline static bool register_##ClassName = ([](){ \
            RegisterPlayer(EnumValue, [](){ return std::make_unique<ClassName>(); }); \
            return true; })();

namespace c4game{
//Forward declarations
    class Board;
//declarations
    enum struct DifficultyLevel{
        player = 0,
        veryeasy = 1,
        easy = 2,
        medium = 3
    };
    enum struct Players{
        none = 0,
        player1 = 1,
        player2 = 2
    };
    class BasePlayer{
        protected:
            inline static std::unordered_map<DifficultyLevel, std::function<std::unique_ptr<BasePlayer>()>> playerRegistry{};
            static void RegisterPlayer(DifficultyLevel difficulty, std::function<std::unique_ptr<BasePlayer>()>&& createFunction){ playerRegistry[difficulty] = std::forward<decltype(createFunction)>(createFunction); }
        public:
            static std::unique_ptr<BasePlayer> createPlayer(DifficultyLevel difficultyLevel);
            virtual int chooseCol(const Board& board) = 0;
            virtual c4string getDifficultyName() const noexcept = 0;
            virtual ~BasePlayer() = default;
    };
    /*
    Player:
    Player chooses where to drop checker
    */
    class Player : public BasePlayer{
        REGISTER_PLAYER(Player, DifficultyLevel::player)
        public:
            int chooseCol(const Board& board) override;
            c4string getDifficultyName() const noexcept override { return "Player"; }
    };
    /*
    VeryEasyBot:
    Checks how many checkers there are around the spot and drops checker where the number is the highest
    */
    class VeryEasyBot : public BasePlayer{
        REGISTER_PLAYER(VeryEasyBot, DifficultyLevel::veryeasy)
        public:
            int chooseCol(const Board& board) override;
            c4string getDifficultyName() const noexcept override { return "Very Easy"; }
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
        REGISTER_PLAYER(EasyBot, DifficultyLevel::easy)
        public:
            int chooseCol(const Board& board) override;
            c4string getDifficultyName() const noexcept override { return "Easy"; }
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
        REGISTER_PLAYER(MediumBot, DifficultyLevel::medium)
        public:
            int chooseCol(const Board& board) override;
            c4string getDifficultyName() const noexcept override { return "Medium"; }
    };
} // namespace c4game