@echo off
set "PATH=C:\mingw64\bin;%PATH%"
echo Compiling RPG Game...
g++ -std=c++17 -o rpg_game.exe rpg_game.cpp
if %errorlevel% equ 0 (
    echo Compilation successful!
    echo Running game...
    .\rpg_game.exe
) else (
    echo Compilation failed!
    pause
)
