#include <iostream>
#include <string>
#include <memory>
#include <fstream>
#include <vector>
#include "Utils.h"
#include "Item.h"
#include "Character.h"
#include "Combat.h"
#include "Inventory.h"
#include "Game.h"

// Forward declarations
void showSplashScreen();
void showClassSelection();
std::string selectClass();
void showWelcomeMessage(const std::string& name, const std::string& characterClass);

void showSplashScreen() {
    Console::clear();
    Console::separator('=', 60);
    std::cout << "  " << Console::MAGENTA << "DARK REALMS: C++ RPG" << Console::RESET << std::endl;
    Console::separator('=', 60);
    std::cout << "  A terminal-based RPG adventure" << std::endl;
    std::cout << "  Press Enter to begin..." << std::endl;
    Console::separator('=', 60);
    std::cin.get();
}

void showClassSelection() {
    Console::clear();
    Console::box("CHARACTER CREATION");
    
    std::cout << "Choose your class:" << std::endl;
    std::cout << "\n1. Warrior" << std::endl;
    std::cout << "   - High HP and Attack" << std::endl;
    std::cout << "   - Special: Heavy Strike, Mighty Blow" << std::endl;
    
    std::cout << "\n2. Mage" << std::endl;
    std::cout << "   - High MP and Magic Attack" << std::endl;
    std::cout << "   - Special: Fireball, Lightning Bolt" << std::endl;
    
    std::cout << "\n3. Rogue" << std::endl;
    std::cout << "   - Balanced stats with high critical chance" << std::endl;
    std::cout << "   - Special: Backstab, Shadow Strike" << std::endl;
    
    std::cout << "\nSelect your class (1-3): ";
}

std::string selectClass() {
    int choice = Console::getInt(1, 3);
    
    switch (choice) {
        case 1: return "Warrior";
        case 2: return "Mage";
        case 3: return "Rogue";
        default: return "Warrior";
    }
}

void showWelcomeMessage(const std::string& name, const std::string& characterClass) {
    Console::clear();
    Console::box("WELCOME TO DARK REALMS");
    
    std::cout << "Character Name: " << name << std::endl;
    std::cout << "Class: " << characterClass << std::endl;
    std::cout << "\nYour adventure begins in the safe town..." << std::endl;
    
    std::cout << "\nGame Controls:" << std::endl;
    std::cout << "- Use numbers to navigate menus" << std::endl;
    std::cout << "- Explore different locations" << std::endl;
    std::cout << "- Battle enemies and gain experience" << std::endl;
    std::cout << "- Visit the town to heal and shop" << std::endl;
    std::cout << "- Save your progress anytime" << std::endl;
    
    Console::wait();
}

int main() {
    showSplashScreen();
    
    Console::clear();
    Console::box("CREATE YOUR CHARACTER");
    
    std::cout << "Enter your character's name: ";
    std::string playerName = Console::getString();
    
    if (playerName.empty()) {
        playerName = "Traveler";
    }
    
    showClassSelection();
    std::string characterClass = selectClass();
    
    // Create and start game
    Game game(playerName, characterClass);
    
    showWelcomeMessage(playerName, characterClass);
    
    // Run the game
    game.run();
    
    Console::clear();
    std::cout << "Thanks for playing DARK REALMS!" << std::endl;
    std::cout << "Press Enter to exit..." << std::endl;
    std::cin.get();
    
    return 0;
}