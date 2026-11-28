#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "Item.h"
#include "Utils.h"

// Character base class
class Character {
protected:
    std::string name;
    int level;
    int maxHP;
    int currentHP;
    int maxMP;
    int currentMP;
    int baseAttack;
    int baseDefense;
    int experience;
    int maxExperience;
    int gold;

    // Equipment
    std::unique_ptr<Weapon> weapon;
    std::unique_ptr<Armor> armor;
    std::unique_ptr<Accessory> accessory;

    // Status effects
    bool isAlive;
    bool isPoisoned;
    int poisonDamage;

public:
    Character(const std::string& n, int lvl = 1)
        : name(n), level(lvl), maxHP(100), currentHP(100), 
          maxMP(50), currentMP(50), baseAttack(10), baseDefense(5),
          experience(0), maxExperience(100), gold(0),
          weapon(nullptr), armor(nullptr), accessory(nullptr),
          isAlive(true), isPoisoned(false), poisonDamage(0) {}

    virtual ~Character() = default;

    // Virtual methods for polymorphism
    virtual int calculateAttack() const;
    virtual int calculateDefense() const;
    virtual int calculateDamage() const;
    virtual void takeDamage(int damage);
    virtual void heal(int amount);
    virtual void restoreMana(int amount);

    // Combat methods
    virtual int attack(Character& target);
    virtual bool useSkill(const std::string& skillName, Character& target);
    virtual bool isDead() const { return !isAlive; }

    // Leveling system
    virtual void gainExperience(int exp);
    virtual void levelUp();
    virtual bool canLevelUp() const;

    // getters and setters
    std::string getName() const { return name; }
    int getLevel() const { return level; }
    int getMaxHP() const { return maxHP; }
    int getCurrentHP() const { return currentHP; }
    int getMaxMP() const { return maxMP; }
    int getCurrentMP() const { return currentMP; }
    int getBaseAttack() const { return baseAttack; }
    int getBaseDefense() const { return baseDefense; }
    int getExperience() const { return experience; }
    int getMaxExperience() const { return maxExperience; }
    int getGold() const { return gold; }
    bool getIsAlive() const { return isAlive; }
    bool getIsPoisoned() const { return isPoisoned; }
    int getPoisonDamage() const { return poisonDamage; }

    void setGold(int g) { gold = g; }
    void setAlive(bool alive) { isAlive = alive; }

    // Equipment management
    void equipWeapon(std::unique_ptr<Weapon> w);
    void equipArmor(std::unique_ptr<Armor> a);
    void equipAccessory(std::unique_ptr<Accessory> acc);

    std::unique_ptr<Weapon> unequipWeapon() { return std::move(weapon); }
    std::unique_ptr<Armor> unequipArmor() { return std::move(armor); }
    std::unique_ptr<Accessory> unequipAccessory() { return std::move(accessory); }

    // Status effect methods
    virtual void applyPoison(int damage) { isPoisoned = true; poisonDamage = damage; }
    virtual void removePoison() { isPoisoned = false; poisonDamage = 0; }

    // Display methods
    virtual void displayStats() const;
    virtual void displayCombatStats() const;

    // Process status effects
    virtual int processStatusEffects();
};

// Player class (extends Character)
class Player : public Character {
private:
    std::vector<std::unique_ptr<Item>> inventory;
    std::string charClass;
    std::vector<std::string> unlockedSkills;

public:
    Player(const std::string& n, const std::string& c, int lvl = 1)
        : Character(n, lvl), charClass(c) {
        // Add starting skills based on class
        if (c == "Warrior") {
            unlockedSkills = {"Heavy Strike"};
        } else if (c == "Mage") {
            unlockedSkills = {"Fireball", "Mana Heal"};
        } else if (c == "Rogue") {
            unlockedSkills = {"Backstab"};
        }
    }

    ~Player() = default;

    // Override methods
    void levelUp() override;
    void gainExperience(int exp) override;
    void displayStats() const override;

    // Class-specific methods
    std::string getClass() const { return charClass; }
    bool hasSkill(const std::string& skill) const;
    void unlockSkill(const std::string& skill);

    // Inventory methods
    void addItem(std::unique_ptr<Item> item);
    bool removeItem(const std::string& itemName);
    Item* findItem(const std::string& itemName);
    const std::vector<std::unique_ptr<Item>>& getInventory() const { return inventory; }

    void displayInventory() const;
    int getItemCount(const std::string& itemName) const;
};

// Enemy class (extends Character)
class Enemy : public Character {
private:
    std::string enemyType;
    int goldReward;
    int expReward;

public:
    Enemy(const std::string& name, const std::string& type, int level = 1)
        : Character(name, level), enemyType(type), goldReward(0), expReward(0) {
        // Scale stats based on level
        maxHP = 50 + (level * 20);
        currentHP = maxHP;
        baseAttack = 8 + (level * 2);
        baseDefense = 3 + (level * 1);
        goldReward = 10 + (level * 5);
        expReward = 15 + (level * 8);
    }

    ~Enemy() = default;

    // Override methods
    int calculateAttack() const override;
    int calculateDefense() const override;
    int calculateDamage() const override;
    void takeDamage(int damage) override;

    // Getters
    std::string getType() const { return enemyType; }
    int getGoldReward() const { return goldReward; }
    int getExpReward() const { return expReward; }

    void displayStats() const override;
    void displayCombatStats() const override;

    // AI behavior
    virtual std::string getEnemyAction();
};

// Implementation of Character methods
inline int Character::calculateAttack() const {
    int bonus = weapon ? weapon->getAttackBonus() : 0;
    return baseAttack + bonus;
}

inline int Character::calculateDefense() const {
    int bonus = armor ? armor->getDefenseBonus() : 0;
    return baseDefense + bonus;
}

inline int Character::calculateDamage() const {
    int attack = calculateAttack();
    int variance = RNG::roll(-2, 2);
    int damage = std::max(1, attack + variance);
    
    // Critical hit chance (10%)
    if (RNG::chance(10.0)) {
        damage *= 2;
        std::cout << "CRITICAL HIT!" << std::endl;
    }
    
    return damage;
}

inline void Character::takeDamage(int damage) {
    int defense = calculateDefense();
    int actualDamage = std::max(1, damage - defense);
    
    currentHP -= actualDamage;
    if (currentHP <= 0) {
        currentHP = 0;
        isAlive = false;
    }
}

inline void Character::heal(int amount) {
    if (!isAlive) return;
    
    currentHP += amount;
    if (currentHP > maxHP) currentHP = maxHP;
}

inline void Character::restoreMana(int amount) {
    if (!isAlive) return;
    
    currentMP += amount;
    if (currentMP > maxMP) currentMP = maxMP;
}

inline void Character::equipWeapon(std::unique_ptr<Weapon> w) {
    weapon = std::move(w);
}

inline void Character::equipArmor(std::unique_ptr<Armor> a) {
    armor = std::move(a);
}

inline void Character::equipAccessory(std::unique_ptr<Accessory> acc) {
    accessory = std::move(acc);
}

inline void Character::displayStats() const {
    Console::box(name + " - Level " + std::to_string(level));
    Console::progressBar("HP", currentHP, maxHP);
    Console::progressBar("MP", currentMP, maxMP);
    std::cout << "Attack: " << calculateAttack() << std::endl;
    std::cout << "Defense: " << calculateDefense() << std::endl;
    std::cout << "Experience: " << experience << "/" << maxExperience << std::endl;
    std::cout << "Gold: " << gold << std::endl;
}

inline void Character::displayCombatStats() const {
    std::cout << name << " (Level " << level << ")" << std::endl;
    Console::progressBar("HP", currentHP, maxHP);
    Console::progressBar("MP", currentMP, maxMP);
}

inline int Character::processStatusEffects() {
    if (isPoisoned) {
        currentHP -= poisonDamage;
        if (currentHP <= 0) {
            currentHP = 0;
            isAlive = false;
        }
        return poisonDamage;
    }
    return 0;
}

inline void Character::gainExperience(int exp) {
    experience += exp;
    while (canLevelUp()) {
        levelUp();
        std::cout << name << " leveled up to level " << level << "!" << std::endl;
    }
}

inline void Character::levelUp() {
    level++;
    maxHP += 20;
    currentHP = maxHP;
    maxMP += 10;
    currentMP = maxMP;
    baseAttack += 3;
    baseDefense += 2;
    maxExperience = (int)(maxExperience * 1.5);
    experience = 0;
}

inline bool Character::canLevelUp() const {
    return experience >= maxExperience && level < 50;
}

// Enemy implementation
inline int Enemy::calculateAttack() const {
    int variance = RNG::roll(-1, 1);
    return std::max(1, baseAttack + variance);
}

inline int Enemy::calculateDefense() const {
    return baseDefense;
}

inline int Enemy::calculateDamage() const {
    return baseAttack;
}

inline void Enemy::takeDamage(int damage) {
    Character::takeDamage(damage);
}

inline void Enemy::displayStats() const {
    Console::box("Enemy: " + name + " - Level " + std::to_string(level));
    Console::progressBar("HP", currentHP, maxHP);
    std::cout << "Type: " << enemyType << std::endl;
    std::cout << "Attack: " << calculateAttack() << std::endl;
    std::cout << "Defense: " << calculateDefense() << std::endl;
    std::cout << "Gold Reward: " << goldReward << std::endl;
    std::cout << "Experience Reward: " << expReward << std::endl;
}

inline void Enemy::displayCombatStats() const {
    std::cout << name << " (" << enemyType << ") - Level " << level << std::endl;
    Console::progressBar("HP", currentHP, maxHP);
}

inline std::string Enemy::getEnemyAction() {
    if (currentHP < maxHP / 4 && RNG::chance(50.0)) {
        return "heal";
    }
    return "attack";
}

// Player implementation
inline void Player::levelUp() {
    Character::levelUp();
    unlockedSkills.push_back("New Skill");
    
    // Class-specific skill unlocking
    if (charClass == "Warrior" && level == 3) {
        unlockSkill("Mighty Blow");
    } else if (charClass == "Mage" && level == 3) {
        unlockSkill("Lightning Bolt");
    } else if (charClass == "Rogue" && level == 3) {
        unlockSkill("Shadow Strike");
    }
}

inline void Player::gainExperience(int exp) {
    Character::gainExperience(exp);
    std::cout << "You gained " << exp << " experience points!" << std::endl;
}

inline void Player::displayStats() const {
    Character::displayStats();
    std::cout << "Class: " << charClass << std::endl;
    std::cout << "Unlocked Skills: ";
    for (size_t i = 0; i < unlockedSkills.size(); i++) {
        std::cout << unlockedSkills[i];
        if (i < unlockedSkills.size() - 1) std::cout << ", ";
    }
    std::cout << std::endl;
}

inline bool Player::hasSkill(const std::string& skill) const {
    return std::find(unlockedSkills.begin(), unlockedSkills.end(), skill) != unlockedSkills.end();
}

inline void Player::unlockSkill(const std::string& skill) {
    if (!hasSkill(skill)) {
        unlockedSkills.push_back(skill);
    }
}

inline void Player::addItem(std::unique_ptr<Item> item) {
    inventory.push_back(std::move(item));
}

inline bool Player::removeItem(const std::string& itemName) {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if ((*it)->getName() == itemName) {
            inventory.erase(it);
            return true;
        }
    }
    return false;
}

inline Item* Player::findItem(const std::string& itemName) {
    for (auto& item : inventory) {
        if (item->getName() == itemName) {
            return item.get();
        }
    }
    return nullptr;
}

inline void Player::displayInventory() const {
    Console::box("Inventory");
    if (inventory.empty()) {
        std::cout << "Inventory is empty." << std::endl;
        return;
    }
    
    for (const auto& item : inventory) {
        item->display();
        std::cout << std::endl;
    }
}

inline int Player::getItemCount(const std::string& itemName) const {
    int count = 0;
    for (const auto& item : inventory) {
        if (item->getName() == itemName) {
            count++;
        }
    }
    return count;
}

#endif // CHARACTER_H