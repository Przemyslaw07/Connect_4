#pragma once

#include "board.hpp"
#include "player.hpp"
#include <terminalController.hpp>
#include <c4string.hpp>

#include <memory>

namespace c4game{
    enum struct AppStatus{
        shouldClose,
        preparingGame,
        inGame,
        gameEnded
    };
    class Connect4App{
        AppStatus appStatus{AppStatus::preparingGame};
        Board board{};
        std::unique_ptr<BasePlayer> playersDifficulty[2]{nullptr, nullptr};
        Players currentPlayer{Players::none};
        Players winner{Players::none};
        void toggleCurrentPlayer();
        void setPlayerDifficulty(Players player);
        void setPlayerColor(Players player);
        void setStartingPlayer();
        void setBoardColor();
        void prepareGame();
        void gameLoop();
        void gameEnded();
        public:
            Connect4App() = default;
            Connect4App(const Connect4App&) = delete;
            Connect4App& operator=(const Connect4App&) = delete;

            void run();
    };
}// namespace c4game