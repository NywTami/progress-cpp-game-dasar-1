#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <fstream>
#include <sstream>
#include "Character.h"
#include "Combat.h"
#include "Inventory.h"
#include "Utils.h"

enum class Location {
    TOWN,
    FOREST,
    CAVE,
    MOUNTAIN,
    CASTLE
};

class Game {
private:
    Player player;
    Location currentLocation;
    bool isGameRunning;

    // Enemy pools for each location
    std::vector<std::string> forestEnemies = {"Wolf", "Goblin", "Bandit"};
    std::vector<std::string> caveEnemies = {"Bat", "Spider", "Golem"};
    std::vector<std::string> mountainEnemies = {"Eagle", "Yeti", "Orc"};
    std::vector<std::string> castleEnemies = {"Skeleton", "Dark Knight", "Dragon"};

public:
    Game(const std::string& playerName, const std::string& playerClass)
        : player(playerName, playerClass), currentLocation(Location::TOWN), isGameRunning(true) {
        // Give starting items
        player.addItem(ItemFactory::createHealthPotion(50));
        player.addItem(ItemFactory::createWeapon("Rusty Sword", 2, "Rusty"));
        player.addItem(ItemFactory::createArmor("Tattered Clothes", 1, "Cloth"));
    }

    void run() {
        while (isGameRunning) {
            Console::clear();
            showMenu();
            
            int choice = Console::getInt(1, 6);
            handleMenuChoice(choice);
        }
    }

private:
    void showMenu() {
        Console::box("MAIN MENU");
        std::cout << "Location: " << getLocationName(currentLocation) << std::endl;
        std::cout << "Player: " << player.getName() << " - Level " << player.getLevel() << std::endl;
        Console::separator('-', 40);
        
        if (currentLocation == Location::TOWN) {
            std::cout << "1. Explore Forest" << std::endl;
            std::cout << "2. Enter Cave" << std::endl;
            std::cout << "3. Go to Mountain" << std::endl;
            std::cout << "4. Visit Castle" << std::endl;
            std::cout << "5. Town Services" << std::endl;
            std::cout << "6. Character Status" << std::endl;
        } else {
            std::cout << "1. Explore Area" << std::endl;
            std::cout << "2. Travel to Town" << std::endl;
            std::cout << "3. Character Status" << std::endl;
            std::cout << "4. Save Game" << std::endl;
            std::cout << "5. Quit" << std::endl;
        }
        
        std::cout << "\nChoose an option: ";
    }

    std::string getLocationName(Location loc) const {
        switch (loc) {
            case Location::TOWN: return "Town";
            case Location::FOREST: return "Forest";
            case Location::CAVE: return "Cave";
            case Location::MOUNTAIN: return "Mountain";
            case Location::CASTLE: return "Castle";
            default: return "Unknown";
        }
    }

    void handleMenuChoice(int choice) {
        if (currentLocation == Location::TOWN) {
            handleTownMenu(choice);
        } else {
            handleExplorationMenu(choice);
        }
    }

    void handleTownMenu(int choice) {
        switch (choice) {
            case 1:
                travelTo(Location::FOREST);
                break;
            case 2:
                travelTo(Location::CAVE);
                break;
            case 3:
                travelTo(Location::MOUNTAIN);
                break;
            case 4:
                travelTo(Location::CASTLE);
                break;
            case 5:
                townServices();
                break;
            case 6:
                characterStatus();
                break;
        }
    }

    void handleExplorationMenu(int choice) {
        switch (choice) {
            case 1:
                exploreArea();
                break;
            case 2:
                travelTo(Location::TOWN);
                break;
            case 3:
                characterStatus();
                break;
            case 4:
                saveGame();
                break;
            case 5:
                isGameRunning = false;
                break;
        }
    }

    void travelTo(Location location) {
        currentLocation = location;
        std::cout << "\nTraveling to " << getLocationName(location) << "..." << std::endl;
        Console::wait();
    }

    void townServices() {
        Console::clear();
        Console::box("TOWN SERVICES");
        std::cout << "Gold: " << player.getGold() << std::endl;
        
        std::cout << "\n1. Inn (Heal for 20 gold)" << std::endl;
        std::cout << "2. Merchant (Buy items)" << std::endl;
        std::cout << "3. Back" << std::endl;
        
        int choice = Console::getInt(1, 3);
        
        switch (choice) {
            case 1:
                stayAtInn();
                break;
            case 2:
                merchantShop();
                break;
            case 3:
                break;
        }
    }

    void stayAtInn() {
        if (player.getGold() >= 20) {
            player.setGold(player.getGold() - 20);
            player.heal(player.getMaxHP());
            player.restoreMana(player.getMaxMP());
            std::cout << "\nYou stayed at the inn and recovered all HP and MP!" << std::endl;
            Console::wait();
        } else {
            std::cout << "\nNot enough gold!" << std::endl;
            Console::wait();
        }
    }

    void merchantShop() {
        Console::clear();
        Console::box("MERCHANT SHOP");
        
        std::cout << "Gold: " << player.getGold() << std::endl;
        std::cout << "\nAvailable items:" << std::endl;
        std::cout << "1. Health Potion (50 gold)" << std::endl;
        std::cout << "2. Mana Potion (50 gold)" << std::endl;
        std::cout << "3. Iron Sword (150 gold)" << std::endl;
        std::cout << "4. Leather Armor (150 gold)" << std::endl;
        std::cout << "5. Power Ring (300 gold)" << std::endl;
        std::cout << "6. Back" << std::endl;
        
        int choice = Console::getInt(1, 6);
        
        switch (choice) {
            case 1:
                buyItem("Health Potion", 50, ItemFactory::createHealthPotion(50));
                break;
            case 2:
                buyItem("Mana Potion", 50, ItemFactory::createManaPotion(30));
                break;
            case 3:
                buyItem("Iron Sword", 150, ItemFactory::createSword());
                break;
            case 4:
                buyItem("Leather Armor", 150, ItemFactory::createLeatherArmor());
                break;
            case 5:
                buyItem("Power Ring", 300, ItemFactory::createPowerRing());
                break;
            case 6:
                break;
        }
    }

    void buyItem(const std::string& name, int cost, std::unique_ptr<Item> item) {
        if (player.getGold() >= cost) {
            player.setGold(player.getGold() - cost);
            player.addItem(std::move(item));
            std::cout << "\nYou bought " << name << "!" << std::endl;
            Console::wait();
        } else {
            std::cout << "\nNot enough gold!" << std::endl;
            Console::wait();
        }
    }

    void characterStatus() {
        Console::clear();
        player.displayStats();
        player.displayInventory();
        Console::wait();
    }

    void exploreArea() {
        Console::clear();
        std::cout << "Exploring " << getLocationName(currentLocation) << "..." << std::endl;
        
        // Random encounter
        if (RNG::chance(60.0)) {
            startCombat();
        } else {
            std::cout << "\nNothing happens. You continue exploring." << std::endl;
            
            // Find some loot
            if (RNG::chance(30.0)) {
                auto loot = ItemFactory::createRandomLoot(player.getLevel());
                for (auto& item : loot) {
                    if (item->getType() == ItemType::CURRENCY) {
                        player.setGold(player.getGold() + item->getValue());
                        std::cout << "\nYou found " << item->getValue() << " gold!" << std::endl;
                    } else {
                        player.addItem(std::move(item));
                        std::cout << "\nYou found: " << loot[0]->getName() << std::endl;
                    }
                }
            }
            
            Console::wait();
        }
    }

    void startCombat() {
        // Create enemy based on location
        std::vector<std::string>* enemies = nullptr;
        
        switch (currentLocation) {
            case Location::FOREST:
                enemies = &forestEnemies;
                break;
            case Location::CAVE:
                enemies = &caveEnemies;
                break;
            case Location::MOUNTAIN:
                enemies = &mountainEnemies;
                break;
            case Location::CASTLE:
                enemies = &castleEnemies;
                break;
            default:
                return;
        }
        
        // Select random enemy
        int enemyIndex = RNG::roll(0, enemies->size() - 1);
        std::string enemyName = (*enemies)[enemyIndex];
        
        // Create enemy
        Enemy enemy(enemyName, enemyName, player.getLevel());
        
        // Start combat
        Combat combat(player, enemy);
        combat.startCombat();
    }

    void saveGame() {
        std::ofstream file("savegame.txt");
        if (file.is_open()) {
            file << player.getName() << std::endl;
            file << player.getClass() << std::endl;
            file << player.getLevel() << std::endl;
            file << player.getCurrentHP() << std::endl;
            file << player.getMaxHP() << std::endl;
            file << player.getCurrentMP() << std::endl;
            file << player.getMaxMP() << std::endl;
            file << player.getBaseAttack() << std::endl;
            file << player.getBaseDefense() << std::endl;
            file << player.getExperience() << std::endl;
            file << player.getMaxExperience() << std::endl;
            file << player.getGold() << std::endl;
            file << (int)currentLocation << std::endl;
            file << player.getItemCount("Health Potion") << std::endl;
            file << player.getItemCount("Mana Potion") << std::endl;
            
            file.close();
            std::cout << "\nGame saved successfully!" << std::endl;
            Console::wait();
        } else {
            std::cout << "\nFailed to save game!" << std::endl;
            Console::wait();
        }
    }
};

// Load game function
Game loadGame() {
    std::ifstream file("savegame.txt");
    if (file.is_open()) {
        std::string name, classType;
        int level, hp, maxHp, mp, maxMp, attack, defense, exp, maxExp, gold, loc, hpPotions, mpPotions;
        
        std::getline(file, name);
        std::getline(file, classType);
        file >> level >> hp >> maxHp >> mp >> maxMp >> attack >> defense >> exp >> maxExp >> gold >> loc;
        file >> hpPotions >> mpPotions;
        
        file.close();
        
        Game game(name, classType);
        
        // Restore player stats (would need setter methods)
        // For simplicity, we'll start fresh but with saved items
        return game;
    }
    
    // If no save file, return default game
    return Game("Hero", "Warrior");
}

#endif // GAME_H