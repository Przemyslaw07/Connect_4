#pragma once

#include "board.hpp"
#include "player.hpp"
#include "inputController.hpp"

#include <vector>
#include <conio.h>
#include <memory>
#include <stdio.h>
#include <string>
#include <iostream>

namespace c4game{
    enum AppStatus{
        close = 0,
        open = 1
    };
	enum GameTypes{
		singlePlayer = 0,
		multiPlayer = 1,
		simulation = 2
	};
    class Connect4App{
        public:
            Connect4App();
            void run();
            std::string getGameTypeName();

            Connect4App(const Connect4App&) = delete;
            Connect4App& operator=(const Connect4App&) = delete;
        private:
            AppStatus appStatus;
            GameTypes gameType;
            int currentPlayer;
            std::vector<std::unique_ptr<BasePlayer>> players{};
            Board board{};

            void setSettings();
            void changeSettings();
            void endGameMessage();
            void nextGame();
    };
}// namespace c4game