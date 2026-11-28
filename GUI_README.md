# SFML-based GUI RPG

A GUI version of the RPG game using SFML library.

## Prerequisites

1. Install SFML 2.5+:
   - Windows: Download from https://www.sfml-dev.org/download.php
   - Linux: `sudo apt install libsfml-dev`
   - macOS: `brew install sfml`

2. Build with SFML support:
```bash
# Windows (MinGW)
g++ -std=c++17 -o dark_realms_gui.exe main.cpp -I. -lsfml-graphics -lsfml-window -lsfml-system

# Linux
g++ -std=c++17 -o dark_realms_gui main.cpp -lsfml-graphics -lsfml-window -lsfml-system
```

## Features
- Windowed graphics with SFML
- Mouse input for menus
- Custom UI buttons and panels
- Animated combat effects
- Visual HP bars
- Sound effects support
- Responsive layout