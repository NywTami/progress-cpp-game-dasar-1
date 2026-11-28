# Legends of C++ Realm - RPG Game

A complete, terminal-based RPG game written in modern C++17 with no external dependencies.

## Features

### Core Gameplay
- **Character System**: Choose between Warrior, Mage, or Rogue
- **Turn-Based Combat**: Strategic battles with special abilities
- **Level Progression**: Experience-based leveling with stat increases
- **Inventory Management**: Potions, weapons, armor, and more
- **Equipment System**: Equip and unequip gear for stat bonuses
- **Merchant System**: Buy and sell items in town
- **Multiple Locations**: Town, Forest, Mountains, Caves, Dungeons, Castle
- **Random Encounters**: Fight different enemies based on location

### Technical Features
- ANSI color-coded terminal output
- Progress bars for HP/MP using Unicode characters
- Combat logs
- Save/Load game functionality
- Cross-platform (Windows, Linux, macOS)
- Clean, modular code structure
- Error handling and input validation
- Zero external dependencies

## Quick Start

### Compilation

```bash
# Single file (recommended)
g++ -std=c++17 -Wall -Wextra -o rpg_game rpg_game.cpp

# Or using clang++
clang++ -std=c++17 -Wall -Wextra -o rpg_game rpg_game.cpp
```

### Running

```bash
./rpg_game.exe    # Windows
./rpg_game        # Linux/macOS
```

## Game Controls

- **Menus**: Use number keys (1-8) to navigate
- **Confirm**: Press Enter to select options
- **Combat**: Choose attacks, skills, healing, or defense

## Controls Reference

| Action | Key |
|--------|-----|
| Attack | 1 |
| Use Skill | 2 |
| Heal | 3 |
| Defend | 4 |
| Yes | y |
| No | n |
| Continue | Enter |

## File Structure

```
c++/
├── rpg_game.cpp          # Main game file (single compilation unit)
├── CMakeLists.txt        # CMake build configuration
├── BUILD_INSTRUCTIONS.md # Detailed build guide
├── README.md             # This file
├── include/              # Header files (modular version)
└── src/                  # Source files (modular version)
```

## Classes Overview

| Class | Purpose |
|-------|---------|
| `Utils` | Screen clearing, input validation, random numbers |
| `Skill` | Player abilities (damage, healing, defense) |
| `Equipment` | Base class for weapons and armor |
| `Character` | Base class for player and enemies |
| `Player` | Player character with class-specific skills |
| `Enemy` | Enemy AI with difficulty levels |
| `Combat` | Turn-based combat system |
| `Inventory` | Item management and shop system |
| `Game` | Main game loop and state management |

## Difficulty Levels

| Level | Enemies | Behavior |
|-------|---------|----------|
| 1 (Easy) | Goblin | 60% attack, 40% random |
| 2 (Medium) | Orc | 70% attack, 20% heal |
| 3 (Hard) | Dark Knight, Dragon | Smart AI with special attacks |

## Class Comparison

| Class | HP | MP | Attack | Special Traits |
|-------|----|----|--------|----------------|
| Warrior | High | Medium | High | 10% damage bonus, defensive |
| Mage | Medium | High | Medium | Magic spells, healing |
| Rogue | Medium | Medium | High | 15% critical chance, 20% dodge |

## Credits

Created with modern C++17 features including:
- Smart pointers for memory management
- STL containers (vector, map, string)
- Modern OOP design patterns
- Cross-platform compatibility
- Clean, maintainable code structure
