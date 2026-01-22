cmake_minimum_required(VERSION 4.2.1)

project(Connect_4)

add_library(Core STATIC)
target_sources(Core
    PRIVATE
        src/core/c4string.cpp
        src/core/colors.cpp
        src/core/terminalController.cpp

    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            include/core
        FILES
            include/core/c4string.hpp
            include/core/colors.hpp
            include/core/terminalController.hpp
)

add_executable(Connect4)
target_sources(Connect4
    PRIVATE
        src/main.cpp
        src/game/app.cpp
        src/game/board.cpp
        src/game/player.cpp
    PRIVATE
        FILE_SET HEADERS
        BASE_DIRS
            include/game
        FILES
            include/game/app.hpp
            include/game/board.hpp
            include/game/player.hpp
)
target_link_libraries(Connect4
    PRIVATE
        Core
)
