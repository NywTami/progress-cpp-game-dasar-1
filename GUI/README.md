# Dark Realms - GUI RPG

A Windows GUI RPG game built with SFML library.

## Features

- **Window-based interface** with SFML
- **Mouse controls** for all menus
- **Visual HP/MP bars** with progress indicators
- **Combat system** with enemy display
- **Inventory system**
- **Character progression** with level-ups
- **Multiple locations**: Town, Forest, Cave

## Prerequisites

Install SFML 2.5 or higher:

### Windows
1. Download SFML from https://www.sfml-dev.org/download.php
2. Extract to `C:\SFML`
3. Add to PATH or copy DLLs to game folder

### Linux
```bash
sudo apt install libsfml-dev
```

### macOS
```bash
brew install sfml
```

## Building

### Windows (MinGW/g++)
```bash
cd D:\WEB\c++
g++ -std=c++17 -o dark_realms_gui.exe GUI_RPG.cpp -lsfml-graphics -lsfml-window -lsfml-system -I.
```

### Windows (Visual Studio)
```bash
# In Visual Studio Developer Command Prompt
cl /std:c++17 /EHsc GUI_RPG.cpp /Fe:dark_realms_gui.exe /link sfml-graphics.lib sfml-window.lib sfml-system.lib
```

### Linux/macOS
```bash
g++ -std=c++17 -o dark_realms_gui GUI_RPG.cpp -lsfml-graphics -lsfml-window -lsfml-system
```

## Running

### Windows
Copy `sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll` to the same folder as the executable, then:
```bash
dark_realms_gui.exe
```

### Linux/macOS
```bash
./dark_realms_gui
```

## Controls

- **Mouse** - Click buttons to navigate
- **Close window** - Exit game