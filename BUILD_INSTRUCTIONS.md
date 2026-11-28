# Build Instructions for Legends of C++ Realm

## Prerequisites

You need one of the following C++ compilers installed:

- **GCC (g++)** - Available on Linux, macOS, or Windows (MinGW/Cygwin)
- **Clang** - Available on Linux, macOS, or Windows (LLVM)
- **MSVC (Visual Studio)** - Windows only

## Building the Game

### Option 1: Using CMake (Recommended)

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Option 2: Using g++ directly

```bash
g++ -std=c++17 -Wall -Wextra -o rpg_game rpg_game.cpp
```

### Option 3: Using clang++

```bash
clang++ -std=c++17 -Wall -Wextra -o rpg_game rpg_game.cpp
```

### Option 4: Using Visual Studio (MSVC)

1. Open Visual Studio
2. Create a new C++ Console Application
3. Replace the contents of main.cpp with `rpg_game.cpp`
4. Build and run

## Compiling the Modular Version (Multiple Files)

If you prefer the modular approach with separate files:

```bash
# With g++
g++ -std=c++17 -Wall -Wextra -Iinclude -o rpg_game \
    src/main.cpp \
    src/Utils.cpp \
    src/Character.cpp \
    src/Enemy.cpp \
    src/Combat.cpp \
    src/Inventory.cpp \
    src/Game.cpp

# With clang++
clang++ -std=c++17 -Wall -Wextra -Iinclude -o rpg_game \
    src/main.cpp \
    src/Utils.cpp \
    src/Character.cpp \
    src/Enemy.cpp \
    src/Combat.cpp \
    src/Inventory.cpp \
    src/Game.cpp
```

## Troubleshooting

### "g++ not found"
- Install MinGW-w64 on Windows, or use your system's package manager (apt, brew, etc.)
- For Windows: Download from https://www.mingw-w64.org/

### "No such file or directory"
- Make sure you're in the correct directory (`cd D:\WEB\c++`)
- Verify all files exist in the correct locations

### Linker errors
- Make sure all source files are included in the compilation command
- Check that header files are properly included

## Running the Game

After compilation:
```bash
./rpg_game.exe    # Windows
./rpg_game        # Linux/macOS
```

## Features Included

- ✅ Character system (Warrior, Mage, Rogue)
- ✅ Turn-based combat with special abilities
- ✅ Level-up system with experience points
- ✅ Inventory management with potions
- ✅ Equipment system (weapons, armor)
- ✅ Multiple locations (town, forest, caves, dungeons, castle)
- ✅ Random encounters with different enemies
- ✅ Merchant shop system
- ✅ Save/Load game functionality
- ✅ ANSI color-coded terminal output
- ✅ Progress bars for HP/MP
- ✅ Combat logs
- ✅ Clean, modular code structure

## File Structure

```
c++/
├── rpg_game.cpp          # Single-file version (easiest to compile)
├── CMakeLists.txt        # CMake build configuration
├── BUILD_INSTRUCTIONS.md # This file
├── include/              # Header files for modular version
│   ├── Utils.h
│   ├── Character.h
│   ├── Enemy.h
│   ├── Combat.h
│   ├── Inventory.h
│   └── Game.h
└── src/                  # Source files for modular version
    ├── main.cpp
    ├── Utils.cpp
    ├── Character.cpp
    ├── Enemy.cpp
    ├── Combat.cpp
    ├── Inventory.cpp
    └── Game.cpp
```

## System Requirements

- C++17 or later compiler
- Windows, Linux, or macOS
- 20MB disk space
- Standard library only (no external dependencies)

## Game Controls

- Use number keys (1-8) to navigate menus
- Press Enter to confirm selections
- Follow on-screen prompts

## Bugs or Issues

If you encounter any issues:
1. Make sure you're using C++17 or later
2. Check that all files are properly saved
3. Verify no syntax errors in compilation output
