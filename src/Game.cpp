#include "Game.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

Game::Game()
    : inventory(20), gameDay(1), gameRunning(false) {
    loadLocations();
    currentLocation = locations[0]; // Start in town
}

Game::~Game() = default;

void Game::run() {
    Utils::clearScreen();
    Utils::printHeader("LEGENDS OF C++ REALM");
    std::cout << "\nWelcome, adventurer!" << std::endl;
    
    // Check for saved game
    if (std::ifstream("savegame.dat")) {
        if (Utils::confirm("Found a saved game. Load it?")) {
            loadGame();
        } else {
            createPlayer();
        }
    } else {
        createPlayer();
    }
    
    gameRunning = true;
    gameLoop();
}

void Game::gameLoop() {
    while (gameRunning && player->isAlive()) {
        Utils::clearScreen();
        
        if (currentLocation.isSafe) {
            showTownMenu();
        } else {
            showExplorationMenu();
        }
    }
    
    if (!player->isAlive()) {
        Utils::clearScreen();
        std::cout << "\n" << Utils::RED << Utils::BOLD << "GAME OVER" << Utils::RESET << std::endl;
        std::cout << "Your journey has ended." << std::endl;
        std::cout << "Final Level: " << player->getLevel() << std::endl;
        std::cout << "Total Gold: " << player->getGold() << std::endl;
        Utils::pause();
    }
}

void Game::createPlayer() {
    Utils::clearScreen();
    Utils::printHeader("CREATE YOUR CHARACTER");
    
    std::string name = Utils::getValidString("Enter your name: ");
    
    std::cout << "\nSelect your class:" << std::endl;
    std::cout << "  1. Warrior - High HP and Attack, medium Defense" << std::endl;
    std::cout << "  2. Mage - High Mana and Magic, low HP" << std::endl;
    std::cout << "  3. Rogue - High Agility and Critical hits" << std::endl;
    
    int choice = Utils::getValidInt(1, 3, "Enter choice (1-3): ");
    
    ClassType type;
    switch (choice) {
        case 1: type = ClassType::WARRIOR; break;
        case 2: type = ClassType::MAGE; break;
        case 3: type = ClassType::ROGUE; break;
        default: type = ClassType::WARRIOR; break;
    }
    
    player = std::make_unique<Player>(name, type);
    player->initializeClassSkills();
    
    // Give starting items
    player->addGold(100);
    inventory.addItem(createPotion("Health Potion", 50, 0, 25));
    inventory.addItem(createPotion("Mana Potion", 0, 30, 25));
    
    std::cout << "\n" << Utils::GREEN << "Welcome, " << player->getName() << " the " 
              << classTypeToString(type) << "!" << Utils::RESET << std::endl;
    Utils::pause();
}

void Game::loadLocations() {
    // Town
    locations.push_back({"Town Square", LocationType::TOWN, 0, 0, "A safe haven for travelers", true});
    
    // Forest
    locations.push_back({"Whispering Forest", LocationType::FOREST, 1, 3, "Ancient trees whisper secrets", false});
    locations.push_back({"Deep Woods", LocationType::FOREST, 2, 4, "Dark and dangerous woodland", false});
    
    // Mountains
    locations.push_back({"Stonepeak Mountains", LocationType::MOUNTAIN, 3, 5, "High-altitude challenges", false});
    
    // Caves
    locations.push_back({"Goblin Caves", LocationType::CAVE, 2, 4, "Dank tunnels filled with monsters", false});
    locations.push_back({"Crystal Caverns", LocationType::CAVE, 4, 6, "Glittering halls with ancient dangers", false});
    
    // Dungeons
    locations.push_back({"Old Dungeon", LocationType::DUNGEON, 3, 5, "Ruins of a forgotten fortress", false});
    locations.push_back({"Dark Keep", LocationType::DUNGEON, 5, 7, "A fortress of darkness", false));
    
    // Castle
    locations.push_back({"Royal Castle", LocationType::CASTLE, 6, 8, "The heart of the kingdom", false});
}

void Game::showTownMenu() {
    Utils::printHeader("TOWN SQUARE - Day " + std::to_string(gameDay));
    displayLocationInfo();
    displayPlayerStats();
    
    std::cout << "\n--- Actions ---" << std::endl;
    std::cout << "  1. Visit Merchant" << std::endl;
    std::cout << "  2. Stay at Inn (10 gold)" << std::endl;
    std::cout << "  3. Rest (Free)" << std::endl;
    std::cout << "  4. Travel" << std::endl;
    std::cout << "  5. Inventory" << std::endl;
    std::cout << "  6. Equipment" << std::endl;
    std::cout << "  7. Save Game" << std::endl;
    std::cout << "  8. Quit" << std::endl;
    
    int choice = Utils::getValidInt(1, 8, "Enter choice: ");
    
    switch (choice) {
        case 1: {
            // Merchant shop
            Utils::clearScreen();
            Utils::printHeader("MERCHANT SHOP");
            shopItems.clear();
            shopItems.push_back(createPotion("Health Potion", 50, 0, 25));
            shopItems.push_back(createPotion("Mana Potion", 0, 30, 25));
            shopItems.push_back(createPotion("Great Health Potion", 100, 0, 50));
            shopItems.push_back(createWeapon("Iron Sword", 8, 100));
            shopItems.push_back(createWeapon("Steel Sword", 12, 150));
            shopItems.push_back(createArmor("Leather Armor", 3, 20, 80));
            shopItems.push_back(createArmor("Chainmail", 6, 40, 120));
            
            shopItems.push_back(createWeapon("Obsidian Sword", 15, 200));
            shopItems.push_back(createArmor("Plate Armor", 10, 60, 180));
            
            for (int i = 0; i < static_cast<int>(shopItems.size()); i++) {
                std::cout << "  " << i+1 << ". " << shopItems[i].name 
                         << " (" << shopItems[i].value << "g)" << std::endl;
            }
            std::cout << "  " << (shopItems.size()+1) << ". Back" << std::endl;
            
            int buyChoice = Utils::getValidInt(1, static_cast<int>(shopItems.size())+1, "Buy (1-" + std::to_string(shopItems.size()+1) + "): ");
            
            if (buyChoice <= static_cast<int>(shopItems.size())) {
                Item& item = shopItems[buyChoice-1];
                if (player->spendGold(item.value)) {
                    inventory.addItem(item);
                    std::cout << "Bought " << item.name << "!" << std::endl;
                }
            }
            Utils::pause();
            break;
        }
        case 2: {
            // Inn
            if (player->spendGold(10)) {
                player->restoreFullHealth();
                std::cout << "You stayed at the inn and fully recovered." << std::endl;
                gameDay++;
            } else {
                std::cout << "Not enough gold!" << std::endl;
            }
            Utils::pause();
            break;
        }
        case 3: {
            // Free rest
            player->heal(20);
            std::cout << "You rested and recovered some health." << std::endl;
            Utils::pause();
            break;
        }
        case 4: travel(); break;
        case 5: showInventoryMenu(); break;
        case 6: showEquipmentMenu(); break;
        case 7: saveGame(); break;
        case 8: gameRunning = false; break;
    }
}

void Game::showExplorationMenu() {
    Utils::printHeader(currentLocation.name + " - Day " + std::to_string(gameDay));
    displayLocationInfo();
    displayPlayerStats();
    
    std::cout << "\n--- Actions ---" << std::endl;
    std::cout << "  1. Explore" << std::endl;
    std::cout << "  2. Rest (25% HP/MP recovered)" << std::endl;
    std::cout << "  3. Return to Town" << std::endl;
    std::cout << "  4. Inventory" << std::endl;
    std::cout << "  5. Save Game" << std::endl;
    std::cout << "  6. Quit" << std::endl;
    
    int choice = Utils::getValidInt(1, 6, "Enter choice: ");
    
    switch (choice) {
        case 1:
            explore();
            break;
        case 2:
            player->heal(player->getMaxHp() / 4);
            player->heal(player->getMaxMp() / 4);
            std::cout << "You rested and recovered 25% HP and MP." << std::endl;
            Utils::pause();
            break;
        case 3:
            currentLocation = locations[0];
            break;
        case 4:
            showInventoryMenu();
            break;
        case 5:
            saveGame();
            break;
        case 6:
            gameRunning = false;
            break;
    }
}

void Game::travel() {
    Utils::clearScreen();
    Utils::printHeader("TRAVEL DESTINATIONS");
    
    for (int i = 1; i < static_cast<int>(locations.size()); i++) {
        std::cout << "  " << i << ". " << locations[i].name << std::endl;
        std::cout << "     " << locations[i].description << std::endl;
    }
    
    int choice = Utils::getValidInt(1, static_cast<int>(locations.size())-1, "Enter destination: ");
    currentLocation = locations[choice];
    std::cout << "You traveled to " << currentLocation.name << std::endl;
    Utils::pause();
}

void Game::explore() {
    Utils::clearScreen();
    
    int roll = Utils::getRandomInt(1, 100);
    
    if (roll <= 50) {
        // 50% chance of random encounter
        randomEncounter();
    } else if (roll <= 70) {
        // 20% chance of finding treasure
        int goldFound = player->getLevel() * 5 + Utils::getRandomInt(5, 20);
        player->addGold(goldFound);
        std::cout << "You found a hidden cache with " << goldFound << " gold!" << std::endl;
        inventory.addItem(createPotion("Found Potion", 25, 0, 0));
        Utils::pause();
    } else {
        // 30% chance of nothing
        std::cout << "You explored but found nothing of interest." << std::endl;
        Utils::pause();
    }
}

void Game::randomEncounter() {
    // Determine enemy based on location
    std::vector<std::string> enemyTypes;
    
    switch (currentLocation.type) {
        case LocationType::FOREST:
            enemyTypes = {"Goblin", "Goblin", "Orc"};
            break;
        case LocationType::MOUNTAIN:
            enemyTypes = {"Orc", "Orc", "Dark Knight"};
            break;
        case LocationType::CAVE:
            enemyTypes = {"Goblin", "Orc", "Dark Knight"};
            break;
        case LocationType::DUNGEON:
            enemyTypes = {"Orc", "Dark Knight", "Dragon"};
            break;
        case LocationType::CASTLE:
            enemyTypes = {"Dark Knight", "Dragon"};
            break;
        default:
            enemyTypes = {"Goblin"};
    }
    
    int enemyIdx = Utils::getRandomInt(0, static_cast<int>(enemyTypes.size()) - 1);
    std::string enemyType = enemyTypes[enemyIdx];
    
    // Determine enemy level (relative to player)
    int enemyLevel = player->getLevel() + Utils::getRandomInt(-1, 1);
    enemyLevel = std::max(1, enemyLevel);
    
    auto enemy = EnemyFactory::createEnemy(enemyType, enemyLevel);
    
    std::cout << "A " << enemy->getName() << " (Level " << enemy->getLevel() << ") appears!" << std::endl;
    Utils::pause();
    
    // Start combat
    Combat combat(*player, std::move(enemy));
    combat.startCombat();
}

void Game::displayPlayerStats() const {
    std::cout << "\n" << Utils::GREEN << "--- Stats ---" << Utils::RESET << std::endl;
    std::cout << "Level: " << player->getLevel() 
              << " | XP: " << player->getExperience() << std::endl;
    std::cout << Utils::getHealthBar(player->getCurrentHp(), player->getMaxHp()) << std::endl;
    std::cout << Utils::getManaBar(player->getCurrentMp(), player->getMaxMp()) << std::endl;
    std::cout << "Attack: " << player->getAttack() 
              << " | Defense: " << player->getDefense() << std::endl;
    std::cout << "Gold: " << player->getGold() << std::endl;
}

void Game::displayLocationInfo() const {
    std::cout << "\n" << Utils::CYAN << "Location: " << currentLocation.name << Utils::RESET << std::endl;
    std::cout << currentLocation.description << std::endl;
    if (!currentLocation.isSafe) {
        std::cout << Utils::YELLOW << "WARNING: Dangerous area! Enemies may appear." << Utils::RESET << std::endl;
    }
}

void Game::showInventoryMenu() {
    while (true) {
        Utils::clearScreen();
        Utils::printHeader("INVENTORY");
        
        std::cout << "Gold: " << player->getGold() << std::endl;
        std::cout << "Items: " << inventory.getSpace() << " slots free" << std::endl;
        
        inventory.displayInventory();
        
        std::cout << "\n--- Inventory Actions ---" << std::endl;
        std::cout << "  1. Use Item" << std::endl;
        std::cout << "  2. Back" << std::endl;
        
        int choice = Utils::getValidInt(1, 2, "Enter choice: ");
        
        if (choice == 2) break;
        
        std::cout << "Enter item name to use: ";
        std::string itemName = Utils::getValidString("");
        
        if (inventory.useItem(itemName, *player)) {
            std::cout << "Used " << itemName << "!" << std::endl;
        }
        
        Utils::pause();
    }
}

void Game::showEquipmentMenu() {
    Utils::clearScreen();
    Utils::printHeader("EQUIPMENT");
    
    const Weapon* weapon = player->getWeapon();
    const Armor* armor = player->getArmor();
    
    std::cout << "Weapon: ";
    if (weapon) {
        std::cout << weapon->name << " (+" << weapon->attackBonus << " Attack)" << std::endl;
    } else {
        std::cout << "None" << std::endl;
    }
    
    std::cout << "Armor: ";
    if (armor) {
        std::cout << armor->name << " (+" << armor->defenseBonus << " Defense, +" << armor->hpBonus << " HP)" << std::endl;
    } else {
        std::cout << "None" << std::endl;
    }
    
    std::cout << "\n--- Equipment Actions ---" << std::endl;
    std::cout << "  1. View Shop Items" << std::endl;
    std::cout << "  2. Back" << std::endl;
    
    int choice = Utils::getValidInt(1, 2, "Enter choice: ");
    
    if (choice == 1) {
        // Show shop items for equipment
        for (int i = 0; i < static_cast<int>(shopItems.size()); i++) {
            if (shopItems[i].type == ItemType::WEAPON || shopItems[i].type == ItemType::ARMOR) {
                std::cout << "  " << i+1 << ". " << shopItems[i].name 
                         << " (+" << shopItems[i].attackBonus << "/" << shopItems[i].defenseBonus 
                         << ") - " << shopItems[i].value << "g" << std::endl;
            }
        }
        Utils::pause();
    }
}

void Game::saveGame() const {
    std::ofstream file("savegame.dat");
    
    if (!file) {
        std::cout << "Failed to save game!" << std::endl;
        Utils::pause();
        return;
    }
    
    // Save player data
    file << player->getName() << "\n";
    file << classTypeToString(player->getClassType()) << "\n";
    file << player->getLevel() << "\n";
    file << player->getExperience() << "\n";
    file << player->getMaxHp() << "\n";
    file << player->getCurrentHp() << "\n";
    file << player->getMaxMp() << "\n";
    file << player->getCurrentMp() << "\n";
    file << player->getAttack() << "\n";
    file << player->getDefense() << "\n";
    file << player->getGold() << "\n";
    file << gameDay << "\n";
    file << currentLocation.name << "\n";
    
    // Save inventory - simplified for now
    file << "0\n"; // No inventory saved in this version
    
    file.close();
    std::cout << "Game saved successfully!" << std::endl;
    Utils::pause();
}

void Game::loadGame() {
    std::ifstream file("savegame.dat");
    
    if (!file) {
        std::cout << "Failed to load game!" << std::endl;
        Utils::pause();
        return;
    }
    
    std::string name, classType, locName;
    int level, exp, maxHp, curHp, maxMp, curMp, att, def, gold, day;
    
    file >> name >> classType >> level >> exp >> maxHp >> curHp 
         >> maxMp >> curMp >> att >> def >> gold >> day;
    getline(file, locName);
    locName = locName.substr(1);
    
    // Create player from saved data
    ClassType type = ClassType::WARRIOR;
    if (classType == "Warrior") type = ClassType::WARRIOR;
    else if (classType == "Mage") type = ClassType::MAGE;
    else if (classType == "Rogue") type = ClassType::ROGUE;
    
    player = std::make_unique<Player>(name, type);
    player->setLevel(level);
    player->setExperience(exp);
    
    // Restore stats
    player->updateStats();
    player->restoreFullHealth();
    player->addGold(0); // Initialize properly
    
    gameDay = day;
    
    // Find location
    for (const auto& loc : locations) {
        if (loc.name == locName) {
            currentLocation = loc;
            break;
        }
    }
    
    file.close();
    std::cout << "Game loaded successfully!" << std::endl;
    Utils::pause();
}

// Helper to get inventory size (add to Inventory class)
size_t Inventory::size() const {
    return items.size();
}
