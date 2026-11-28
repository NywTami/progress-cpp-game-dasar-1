#include "Enemy.h"
#include <iostream>

// EnemyAI implementation
EnemyAI::EnemyAI(int diff) : difficulty(diff) {}

EnemyAI::Move EnemyAI::chooseMove(int playerHp, int enemyHp, int enemyMaxHp) {
    int hpPercentage = (enemyHp * 100) / enemyMaxHp;
    
    // Difficulty-based behavior
    if (difficulty == 1) {
        // Easy: 60% attack, 40% random
        int roll = Utils::getRandomInt(1, 100);
        if (roll <= 60) return Move::ATTACK;
        return Move::RANDOM;
    } else if (difficulty == 2) {
        // Medium: 70% attack, 20% heal, 10% random
        int roll = Utils::getRandomInt(1, 100);
        if (roll <= 70) return Move::ATTACK;
        if (roll <= 90 && hpPercentage < 50) return Move::HEAL;
        return Move::RANDOM;
    } else {
        // Hard: 50% attack, 30% heal, 20% special
        int roll = Utils::getRandomInt(1, 100);
        if (roll <= 50) return Move::ATTACK;
        if (roll <= 80 && hpPercentage < 70) return Move::HEAL;
        if (roll <= 95 && difficulty >= 2) return Move::SPECIAL;
        return Move::RANDOM;
    }
}

// Enemy implementation
Enemy::Enemy(const std::string& n, int lvl, int diff)
    : Character(n, ClassType::WARRIOR), difficulty(diff), hpPercentage(100) {
    setLevel(lvl);
    updateStats();
    
    // Initialize enemy skills
    skills.push_back(std::make_unique<Skill>("Attack", 0, attack, 0, "Basic attack"));
    
    if (lvl >= 3) {
        skills.push_back(std::make_unique<Skill>("Bite", 0, static_cast<int>(attack * 1.5), 0, "Strong physical attack"));
    }
    
    if (lvl >= 5) {
        skills.push_back(std::make_unique<Skill>("Heal", 0, 0, static_cast<int>(maxHp * 0.2), "Restores health"));
    }
}

void Enemy::updateStats() {
    // Enemy stats scale differently
    maxHp = 80 + (level - 1) * 15;
    maxMp = 30 + (level - 1) * 5;
    attack = 8 + (level - 1) * 2;
    defense = 3 + (level - 1) * 1;
    
    currentHp = maxHp;
    currentMp = maxMp;
}

void Enemy::takeDamage(int damage) {
    Character::takeDamage(damage);
    hpPercentage = (currentHp * 100) / maxHp;
}

Enemy::Move Enemy::decideMove(const Player& player) {
    EnemyAI ai(difficulty);
    return ai.chooseMove(player.getCurrentHp(), currentHp, maxHp);
}

int Enemy::attackEnemy(const Player& player) {
    Move move = decideMove(player);
    
    switch (move) {
        case Enemy::Move::ATTACK:
            return Character::attackEnemy();
            
        case Enemy::Move::SPECIAL: {
            // Special attack for stronger enemies
            int damage = static_cast<int>(attack * 1.5);
            if (Utils::getRandomInt(1, 100) <= 10) {
                damage = static_cast<int>(damage * 1.5);
                std::cout << "Critical special attack!" << std::endl;
            }
            return damage;
        }
        
        case Enemy::Move::HEAL:
            if (currentHp < maxHp && currentMp >= 10) {
                currentMp -= 10;
                int healAmount = static_cast<int>(maxHp * 0.2);
                currentHp = std::min(currentHp + healAmount, maxHp);
                std::cout << name << " heals for " << healAmount << " HP!" << std::endl;
                return 0; // No damage this turn
            }
            return Character::attackEnemy();
            
        case Enemy::Move::RANDOM:
        default:
            return Character::attackEnemy();
    }
}

// Enemy factory
std::unique_ptr<Enemy> EnemyFactory::createEnemy(const std::string& type, int level) {
    if (type == "Goblin") {
        return std::make_unique<Enemy>("Goblin", level, 1);
    } else if (type == "Orc") {
        return std::make_unique<Enemy>("Orc", level, 2);
    } else if (type == "Dark Knight") {
        return std::make_unique<Enemy>("Dark Knight", level, 3);
    } else if (type == "Dragon") {
        return std::make_unique<Enemy>("Dragon", level, 3);
    } else {
        // Default enemy
        return std::make_unique<Enemy>("Wild Monster", level, 1);
    }
}

std::vector<std::string> EnemyFactory::getAllEnemyTypes() {
    return {"Goblin", "Orc", "Dark Knight", "Dragon"};
}

int EnemyFactory::getDifficulty(const std::string& type) {
    if (type == "Goblin") return 1;
    if (type == "Orc") return 2;
    if (type == "Dark Knight" || type == "Dragon") return 3;
    return 1;
}
