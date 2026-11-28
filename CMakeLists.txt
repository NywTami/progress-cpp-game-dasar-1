cmake_minimum_required(VERSION 3.15)
project(RPGGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(rpg_game
    src/main.cpp
    src/Utils.cpp
    src/Character.cpp
    src/Enemy.cpp
    src/Combat.cpp
    src/Inventory.cpp
    src/Game.cpp
)

# Include directories
target_include_directories(rpg_game PRIVATE include)

# Compiler warnings
if(MSVC)
    target_compile_options(rpg_game PRIVATE /W4 /WX)
else()
    target_compile_options(rpg_game PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

# Debug symbols
set(CMAKE_BUILD_TYPE Debug)
