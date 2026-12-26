cmake_minimum_required(VERSION 3.20)
project(CITM_a0.9.1_s260808)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_EXE_LINKER_FLAGS "-mconsole")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--stack=16777216")

add_executable(CITM_a0.9.1_s260808
        ./Code/main.cpp
        ./Code/game.cpp
        ./Code/game_nether.cpp
        ./Code/game_end.cpp
        ./Code/entity.cpp
        ./Code/ui.cpp
        ./Code/map.cpp
        ./Code/save.cpp
        ./Code/player.cpp
        ./Lib/game.h
        ./Lib/game_nether.h
        ./Lib/game_end.h
        ./Lib/entity.h
        ./Lib/ui.h
        ./Lib/map.h
        ./Lib/save.h
        ./Lib/player.h
)