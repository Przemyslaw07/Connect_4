#pragma once

#include "board.hpp"
#include "player.hpp"
#include <terminalController.hpp>
#include <c4string.hpp>

#include <memory>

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
    c4string getGameTypeName(GameTypes gameType) noexcept;
    struct AppSettings{
        bool areSettingsSet() const noexcept;
        bool isAppStatus(AppStatus appStatus) const noexcept;
        bool isGameTypes(GameTypes gameType) const noexcept;
        void setAppStatus(AppStatus appStatus);
        void setGameType(GameTypes gameType);
        void clear();
        inline GameTypes getGameType() const noexcept { return *gameType; }
        inline AppStatus getAppStatus() const noexcept { return *appStatus; }
        AppSettings() : appStatus{nullptr}, gameType{nullptr}{};
        ~AppSettings();
        private:
            AppStatus* appStatus;
            GameTypes* gameType;
    };
    class Connect4App{
        public:
            Connect4App() : appSettings(), currentPlayer{0}, players{nullptr, nullptr} {}
            void run();

            Connect4App(const Connect4App&) = delete;
            Connect4App& operator=(const Connect4App&) = delete;
        private:
            AppSettings appSettings{};
            std::unique_ptr<BasePlayer> players[2];
            int currentPlayer;
            Board board{};

            void setSettings();
            void gameLoop();
            void changeSettings();
            void endGameMessage();
            void nextGame();
    };
}// namespace c4game