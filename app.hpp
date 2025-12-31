#pragma once

#include "board.hpp"
#include "player.hpp"
#include "terminalController.hpp"

#include <vector>
#include <memory>
#include <string>
#include <iostream>

namespace c4game{
    enum struct AppStatus{
        close,
        open,
        changeSettings
    };
	enum struct GameTypes{
		singlePlayer,
		multiPlayer,
		simulation
	};
    std::string getGameTypeName(GameTypes gameType);
    struct AppSettings{
        bool areSettingsSet();
        bool isAppStatus(AppStatus appStatus);
        bool isGameTypes(GameTypes gameType);
        void setAppStatus(AppStatus appStatus);
        void setGameType(GameTypes gameType);
        void clear();
        GameTypes getGameType() const { return *gameType; }
        AppStatus getAppStatus() const { return *appStatus; }
        AppSettings() : appStatus{nullptr}, gameType{nullptr}{};
        ~AppSettings();
        private:
            AppStatus* appStatus;
            GameTypes* gameType;
    };
    class Connect4App{
        public:
            Connect4App();
            void run();

            Connect4App(const Connect4App&) = delete;
            Connect4App& operator=(const Connect4App&) = delete;
        private:
            AppSettings appSettings{};
            std::vector<std::unique_ptr<BasePlayer>> players{};
            int currentPlayer;
            Board board{};

            void setSettings();
            void gameLoop();
            void changeSettings();
            void endGameMessage();
            void nextGame();
    };
}// namespace c4game