#ifndef COMBAT_H
#define COMBAT_H

#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include "Character.h"
#include "Utils.h"

class Combat {
private:
    Player& player;
    Enemy& enemy;
    int turnCount;

public:
    Combat(Player& p, Enemy& e) : player(p), enemy(e), turnCount(0) {}

    void startCombat() {
        Console::clear();
        Console::box("=== COMBAT STARTED ===");
        std::cout << "You are fighting a " << enemy.getType() << "!" << std::endl;
        Console::separator('-', 40);
        
        while (player.getIsAlive() && enemy.getIsAlive()) {
            turnCount++;
            playerTurn();
            
            if (enemy.getIsAlive()) {
                enemyTurn();
            }
        }
        
        endCombat();
    }

private:
    void playerTurn() {
        Console::clear();
        Console::box("Your Turn - Turn " + std::to_string(turnCount));
        
        // Display both characters
        std::cout << "\nYour Status:" << std::endl;
        player.displayCombatStats();
        std::cout << "\nEnemy Status:" << std::endl;
        enemy.displayCombatStats();
        
        // Process status effects
        int poisonDamage = player.processStatusEffects();
        if (poisonDamage > 0) {
            std::cout << "You take " << poisonDamage << " poison damage!" << std::endl;
        }
        
        if (!player.getIsAlive()) return;
        
        // Player actions
        std::cout << "\nChoose your action:" << std::endl;
        std::cout << "1. Attack" << std::endl;
        std::cout << "2. Special Skills" << std::endl;
        std::cout << "3. Use Item" << std::endl;
        std::cout << "4. Defend" << std::endl;
        std::cout << "5. Flee" << std::endl;
        
        int choice = Console::getInt(1, 5);
        
        switch (choice) {
            case 1:
                playerAttack();
                break;
            case 2:
                playerSpecial();
                break;
            case 3:
                playerUseItem();
                break;
            case 4:
                playerDefend();
                break;
            case 5:
                playerFlee();
                break;
        }
    }

    void playerAttack() {
        int damage = player.calculateDamage();
        enemy.takeDamage(damage);
        std::cout << "\nYou attack the " << enemy.getName() << " for " 
                  << damage << " damage!" << std::endl;
    }

    void playerSpecial() {
        Console::clear();
        Console::box("Available Skills");
        
        std::vector<std::pair<std::string, int>> skills = {
            {"Heavy Strike", 25},      // Warrior
            {"Fireball", 30},          // Mage
            {"Backstab", 35},          // Rogue
            {"Lightning Bolt", 40},    // Mage level 3+
            {"Shadow Strike", 45},     // Rogue level 3+
            {"Mighty Blow", 50}        // Warrior level 3+
        };
        
        // Filter skills based on class and level
        int skillIndex = 0;
        for (const auto& skill : skills) {
            std::cout << skillIndex + 1 << ". " << skill.first 
                      << " (Cost: " << skill.second << " MP)" << std::endl;
            skillIndex++;
        }
        
        std::cout << skillIndex + 1 << ". Back" << std::endl;
        
        int choice = Console::getInt(1, skillIndex + 1);
        if (choice == skillIndex + 1) return;
        
        const std::string& skillName = skills[choice - 1].first;
        int mpCost = skills[choice - 1].second;
        
        if (player.getCurrentMP() < mpCost) {
            std::cout << "Not enough MP!" << std::endl;
            Console::wait();
            return;
        }
        
        player.restoreMana(-mpCost);
        int damage = (player.calculateAttack() * 2) - player.getBaseDefense() + (RNG::roll(10, 20));
        enemy.takeDamage(damage);
        
        std::cout << "\nYou use " << skillName << " on the " << enemy.getName() 
                  << " for " << damage << " damage!" << std::endl;
        
        Console::wait();
    }

    void playerUseItem() {
        Console::clear();
        player.displayInventory();
        
        std::cout << "\nEnter item name to use (or type 'back' to cancel): ";
        std::string itemName = Console::getString();
        
        if (itemName == "back" || itemName == "Back") return;
        
        Item* item = player.findItem(itemName);
        if (!item) {
            std::cout << "Item not found!" << std::endl;
            Console::wait();
            return;
        }
        
        if (!item->isUsable()) {
            std::cout << "This item cannot be used in combat!" << std::endl;
            Console::wait();
            return;
        }
        
        // Apply item effect
        if (item->getType() == ItemType::POTION) {
            Potion* potion = dynamic_cast<Potion*>(item);
            if (potion->restoresHealth()) {
                player.heal(potion->use());
                std::cout << "You used " << item->getName() << " and restored " 
                          << potion->use() << " HP!" << std::endl;
            } else if (potion->restoresMana()) {
                player.restoreMana(potion->use());
                std::cout << "You used " << item->getName() << " and restored " 
                          << potion->use() << " MP!" << std::endl;
            }
        }
        
        // Remove used item
        player.removeItem(itemName);
        
        Console::wait();
    }

    void playerDefend() {
        std::cout << "\nYou take a defensive stance!" << std::endl;
        // Defense bonus for next enemy attack
        enemy.takeDamage(1); // Small damage reduction
    }

    void playerFlee() {
        if (RNG::chance(70.0)) {
            std::cout << "\nYou successfully fled from combat!" << std::endl;
            Console::wait();
            // End combat without penalty
            enemy.setAlive(false);
        } else {
            std::cout << "\nFailed to flee!" << std::endl;
        }
    }

    void enemyTurn() {
        if (!enemy.getIsAlive()) return;
        
        Console::clear();
        Console::box("Enemy Turn - Turn " + std::to_string(turnCount));
        
        std::cout << "\nEnemy " << enemy.getName() << " attacks!" << std::endl;
        
        // Enemy AI action
        std::string action = enemy.getEnemyAction();
        
        if (action == "heal" && enemy.getCurrentHP() < enemy.getMaxHP() / 2) {
            int healAmount = 20 + RNG::roll(10, 30);
            enemy.heal(healAmount);
            std::cout << "The " << enemy.getName() << " heals for " << healAmount << " HP!" << std::endl;
        } else {
            int damage = enemy.calculateDamage();
            player.takeDamage(damage);
            
            std::cout << "The " << enemy.getName() << " attacks you for " 
                      << damage << " damage!" << std::endl;
            
            // Apply poison chance (15%)
            if (RNG::chance(15.0)) {
                player.applyPoison(5);
                std::cout << "You have been poisoned!" << std::endl;
            }
        }
        
        Console::wait();
    }

    void endCombat() {
        Console::clear();
        Console::box("=== COMBAT ENDED ===");
        
        if (player.getIsAlive()) {
            std::cout << "\nVictory!" << std::endl;
            
            int gold = enemy.getGoldReward();
            int exp = enemy.getExpReward();
            
            player.setGold(player.getGold() + gold);
            player.gainExperience(exp);
            
            std::cout << "You received " << gold << " gold and " << exp << " experience points!" << std::endl;
        } else {
            std::cout << "\nDefeat..." << std::endl;
            std::cout << "You have been defeated by the " << enemy.getName() << "!" << std::endl;
            Console::wait();
            exit(0);
        }
        
        Console::wait();
    }
};

#endif // COMBAT_H