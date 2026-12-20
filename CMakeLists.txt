cmake_minimum_required(VERSION 3.20)

project(ascii_roguelike LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(ascii_roguelike
    src/main.cpp
    src/Dungeon.cpp
    src/Game.cpp
    src/Player.cpp
    src/Point.cpp
    src/Entity.cpp
    src/Goblin.cpp
    src/Enemy.cpp
    src/Archer.cpp
)

target_include_directories(ascii_roguelike PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)
