#ifndef COMBAT_H
#define COMBAT_H

#include "Character.h"
#include "Enemy.h"
#include <memory>
#include <vector>
#include <string>

class Combat {
private:
    Player& player;
    std::unique_ptr<Enemy> enemy;
    bool playerTurn;
    int turnCount;
    std::vector<std::string> combatLog;
    
public:
    Combat(Player& p, std::unique_ptr<Enemy> e);
    ~Combat();
    
    // Main combat methods
    void startCombat();
    void endCombat(bool playerWon);
    
    // Turn-based combat
    void playerTurnAction();
    void enemyTurnAction();
    void executeTurn();
    
    // Combat actions
    void playerAttack();
    void playerUseSkill();
    void playerHeal();
    void playerDefend();
    void showCombatOptions();
    
    // Display methods
    void displayCombatState();
    void displayCombatLog();
    void log(const std::string& message);
    
    // Utilities
    bool isCombatOver() const;
    bool playerWon() const;
};

#endif // COMBAT_H
