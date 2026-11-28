#ifndef GAME_H
#define GAME_H

#include "Character.h"
#include "Inventory.h"
#include "Enemy.h"
#include "Combat.h"
#include <memory>
#include <string>
#include <vector>

enum class LocationType {
    TOWN,
    FOREST,
    MOUNTAIN,
    CAVE,
    DUNGEON,
    CASTLE
};

struct Location {
    std::string name;
    LocationType type;
    int enemyLevelRangeMin;
    int enemyLevelRangeMax;
    std::string description;
    bool isSafe;
};

class Game {
private:
    std::unique_ptr<Player> player;
    Inventory inventory;
    std::vector<Location> locations;
    Location currentLocation;
    int gameDay;
    bool gameRunning;
    
    // Shop items
    std::vector<Item> shopItems;
    
public:
    Game();
    ~Game();
    
    // Game loop
    void run();
    void gameLoop();
    
    // Player creation
    void createPlayer();
    
    // Location management
    void loadLocations();
    void travel();
    void explore();
    void restInTown();
    
    // Combat management
    void randomEncounter();
    void encounterEnemy(std::unique_ptr<Enemy> enemy);
    
    // Menu systems
    void showTownMenu();
    void showExplorationMenu();
    void showCombatMenu();
    void showInventoryMenu();
    void showEquipmentMenu();
    void showSkillMenu();
    
    // Utility
    void saveGame() const;
    void loadGame();
    void displayPlayerStats() const;
    void displayLocationInfo() const;
    
    // Getters
    Player* getPlayer() { return player.get(); }
    const Player* getPlayer() const { return player.get(); }
    Location getCurrentLocation() const { return currentLocation; }
    void setCurrentLocation(const Location& loc) { currentLocation = loc; }
};

#endif // GAME_H
