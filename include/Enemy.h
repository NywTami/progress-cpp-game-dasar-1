#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"
#include <memory>
#include <vector>
#include <string>

enum class LocationType {
    TOWN,
    FOREST,
    MOUNTAIN,
    CAVE,
    DUNGEON,
    CASTLE
};

class EnemyAI {
public:
    enum class Move {
        ATTACK,
        HEAL,
        SPECIAL,
        RANDOM
    };
    
private:
    int difficulty; // 1 = Easy, 2 = Medium, 3 = Hard
    
public:
    EnemyAI(int diff);
    Move chooseMove(int playerHp, int enemyHp, int enemyMaxHp);
};

class Enemy : public Character {
private:
    int difficulty;
    int hpPercentage;
    
public:
    Enemy(const std::string& name, int level, int difficulty);
    ~Enemy() = default;
    
    void updateStats() override;
    void takeDamage(int damage) override;
    
    Move decideMove(const Player& player);
    int attackEnemy(const Player& player);
    
    int getDifficulty() const { return difficulty; }
    int getHpPercentage() const { return hpPercentage; }
};

class EnemyFactory {
public:
    static std::unique_ptr<Enemy> createEnemy(const std::string& type, int level);
    static std::vector<std::string> getAllEnemyTypes();
    static int getDifficulty(const std::string& type);
};

#endif // ENEMY_H
