#include "Combat.h"
#include "Utils.h"
#include <iostream>
#include <algorithm>

Combat::Combat(Player& p, std::unique_ptr<Enemy> e)
    : player(p), enemy(std::move(e)), playerTurn(true), turnCount(0) {
    combatLog.clear();
    log("=== Combat Started ===");
    log("You encountered a " + enemy->getName() + "!");
}

Combat::~Combat() = default;

void Combat::startCombat() {
    while (!isCombatOver()) {
        displayCombatState();
        executeTurn();
        Utils::delay(500); // Small delay for readability
    }
    
    displayCombatState();
    endCombat(playerWon());
}

void Combat::endCombat(bool playerWon) {
    if (playerWon) {
        log("VICTORY! You defeated the " + enemy->getName() + "!");
        
        // Experience and gold rewards
        int expReward = enemy->getLevel() * 25;
        int goldReward = enemy->getLevel() * 10 + Utils::getRandomInt(5, 20);
        
        player.addExperience(expReward);
        player.addGold(goldReward);
        
        log("Gained " + std::to_string(expReward) + " XP and " + std::to_string(goldReward) + " gold.");
    } else {
        log("DEFEAT! " + player.getName() + " was defeated...");
    }
}

void Combat::executeTurn() {
    turnCount++;
    
    if (playerTurn) {
        playerTurnAction();
    } else {
        enemyTurnAction();
    }
    
    playerTurn = !playerTurn;
    
    // Check if anyone died during the turn
    if (isCombatOver()) return;
}

void Combat::playerTurnAction() {
    std::cout << "\n" << Utils::YELLOW << "--- Your Turn ---" << Utils::RESET << std::endl;
    
    showCombatOptions();
    int choice = Utils::getValidInt(1, 4, "Choose an action (1-4): ");
    
    switch (choice) {
        case 1:
            playerAttack();
            break;
        case 2:
            playerUseSkill();
            break;
        case 3:
            playerHeal();
            break;
        case 4:
            playerDefend();
            break;
    }
}

void Combat::enemyTurnAction() {
    std::cout << "\n" << Utils::RED << "--- Enemy Turn ---" << Utils::RESET << std::endl;
    std::cout << enemy->getName() << " is attacking..." << std::endl;
    Utils::delay(750);
    
    int damage = enemy->attackEnemy(player);
    
    if (damage > 0) {
        player.takeDamage(damage);
        log(enemy->getName() + " attacks for " + std::to_string(damage) + " damage.");
        std::cout << player.getName() << " takes " << damage << " damage!" << std::endl;
    }
}

void Combat::playerAttack() {
    int damage = player.attackEnemy();
    
    if (damage > 0) {
        enemy->takeDamage(damage);
        log(player.getName() + " attacks for " + std::to_string(damage) + " damage.");
        std::cout << enemy->getName() << " takes " << damage << " damage!" << std::endl;
    }
}

void Combat::playerUseSkill() {
    player.displaySkills();
    
    if (player.getSkills().empty()) {
        std::cout << "No skills available!" << std::endl;
        return;
    }
    
    std::cout << "\nSelect a skill (enter number): ";
    int skillIndex = Utils::getValidInt(1, static_cast<int>(player.getSkills().size()), "") - 1;
    
    if (skillIndex >= 0 && skillIndex < static_cast<int>(player.getSkills().size())) {
        const auto& skill = player.getSkills()[skillIndex];
        std::cout << "Using " << skill->name << "..." << std::endl;
        Utils::delay(500);
        
        if (skill->isHealing) {
            int healAmount = player.useSkill(skill->name);
            log(player.getName() + " used " + skill->name + " for " + std::to_string(healAmount) + " healing.");
        } else {
            int damage = player.useSkill(skill->name);
            if (damage > 0) {
                enemy->takeDamage(damage);
                log(player.getName() + " used " + skill->name + " for " + std::to_string(damage) + " damage.");
            }
        }
    }
}

void Combat::playerHeal() {
    int healAmount = 20 + player.getLevel() * 5;
    player.heal(healAmount);
    log(player.getName() + " rests and recovers " + std::to_string(healAmount) + " HP.");
    std::cout << player.getName() << " recovers " << healAmount << " HP." << std::endl;
}

void Combat::playerDefend() {
    int defenseBonus = player.getLevel() * 2;
    player.takeDamage(0); // Just for display - no damage taken
    log(player.getName() + " takes a defensive stance (+20% defense).");
    std::cout << player.getName() + " takes a defensive stance." << std::endl;
    
    // Reduce next incoming damage by 20%
    Utils::delay(500);
    std::cout << "Defense increased for next turn!" << std::endl;
}

void Combat::showCombatOptions() {
    std::cout << "\nCombat Options:" << std::endl;
    std::cout << "  1. Attack" << std::endl;
    
    if (!player.getSkills().empty()) {
        std::cout << "  2. Use Skill" << std::endl;
    } else {
        std::cout << "  2. (No skills available)" << std::endl;
    }
    
    std::cout << "  3. Heal" << std::endl;
    std::cout << "  4. Defend" << std::endl;
}

void Combat::displayCombatState() {
    Utils::clearScreen();
    
    std::cout << Utils::BOLD << Utils::CYAN << "=== COMBAT ===" << Utils::RESET << std::endl;
    Utils::printSeparator('-', 50);
    
    // Player status
    std::cout << Utils::GREEN << "PLAYER: " << player.getName() << " (Lvl " << player.getLevel() << ")" << Utils::RESET << std::endl;
    std::cout << Utils::getHealthBar(player.getCurrentHp(), player.getMaxHp()) << std::endl;
    std::cout << Utils::getManaBar(player.getCurrentMp(), player.getMaxMp()) << std::endl;
    std::cout << "Attack: " << player.getAttack() << " | Defense: " << player.getDefense() << std::endl;
    
    Utils::printSeparator('-', 50);
    
    // Enemy status
    std::cout << Utils::RED << "ENEMY: " << enemy->getName() << " (Lvl " << enemy->getLevel() << ")" << Utils::RESET << std::endl;
    std::cout << Utils::getHealthBar(enemy->getCurrentHp(), enemy->getMaxHp()) << std::endl;
    std::cout << "Attack: " << enemy->getAttack() << " | Defense: " << enemy->getDefense() << std::endl;
    
    Utils::printSeparator('-', 50);
    std::cout << std::endl;
    
    displayCombatLog();
}

void Combat::displayCombatLog() {
    if (combatLog.empty()) return;
    
    std::cout << "Combat Log:" << std::endl;
    int start = std::max(0, static_cast<int>(combatLog.size()) - 6);
    
    for (int i = start; i < static_cast<int>(combatLog.size()); i++) {
        std::cout << "  " << combatLog[i] << std::endl;
    }
}

void Combat::log(const std::string& message) {
    combatLog.push_back(message);
    if (combatLog.size() > 10) {
        combatLog.erase(combatLog.begin());
    }
}

bool Combat::isCombatOver() const {
    return !player.isAlive() || !enemy->isAlive();
}

bool Combat::playerWon() const {
    return player.isAlive() && !enemy->isAlive();
}
