#include "Character.h"
#include <iostream>
#include <algorithm>

// Skill implementation
Skill::Skill(const std::string& n, int c, int d, int h, const std::string& desc, bool heal)
    : name(n), cost(c), damage(d), heal(h), description(desc), isHealing(heal) {}

int Skill::useSkill() {
    return isHealing ? heal : damage;
}

// Equipment implementation
Equipment::Equipment(const std::string& n, int att, int def, int hp, int mp, int p)
    : name(n), attackBonus(att), defenseBonus(def), hpBonus(hp), mpBonus(mp), price(p) {}

Weapon::Weapon(const std::string& n, int att, int dur, int p)
    : Equipment(n, att, 0, 0, 0, p), durability(dur) {}

std::string Weapon::getType() const {
    return "Weapon";
}

Armor::Armor(const std::string& n, int def, int hp, int p)
    : Equipment(n, 0, def, hp, 0, p), durability(100) {}

std::string Armor::getType() const {
    return "Armor";
}

// Helper function
std::string classTypeToString(ClassType type) {
    switch (type) {
        case ClassType::WARRIOR: return "Warrior";
        case ClassType::MAGE: return "Mage";
        case ClassType::ROGUE: return "Rogue";
        default: return "Unknown";
    }
}

// Character implementation
Character::Character(const std::string& n, ClassType type)
    : name(n), level(1), experience(0), maxHp(100), currentHp(100),
      maxMp(50), currentMp(50), attack(10), defense(5), gold(0), classType(type) {
    weapon = nullptr;
    armor = nullptr;
}

Character::~Character() = default;

void Character::addExperience(int exp) {
    experience += exp;
    std::cout << name << " gained " << exp << " experience points!" << std::endl;
    checkLevelUp();
}

void Character::addGold(int amount) {
    gold += amount;
    std::cout << name << " received " << amount << " gold." << std::endl;
}

bool Character::spendGold(int amount) {
    if (gold >= amount) {
        gold -= amount;
        return true;
    }
    return false;
}

void Character::restoreFullHealth() {
    currentHp = maxHp;
    currentMp = maxMp;
}

void Character::updateStats() {
    // Base stats based on level
    maxHp = 100 + (level - 1) * 20;
    maxMp = 50 + (level - 1) * 10;
    attack = 10 + (level - 1) * 3;
    defense = 5 + (level - 1) * 2;
    
    // Apply equipment bonuses
    if (weapon) {
        attack += weapon->attackBonus;
    }
    if (armor) {
        defense += armor->defenseBonus;
        maxHp += armor->hpBonus;
    }
    
    // Cap current stats
    currentHp = std::min(currentHp, maxHp);
    currentMp = std::min(currentMp, maxMp);
}

void Character::checkLevelUp() {
    int expNeeded = level * 100;
    while (experience >= expNeeded) {
        level++;
        experience -= expNeeded;
        updateStats();
        std::cout << "\n" << name << " leveled up to level " << level << "!" << std::endl;
        std::cout << "Stats increased!" << std::endl;
        expNeeded = level * 100;
    }
}

int Character::attackEnemy() {
    int baseDamage = attack;
    
    // Critical hit chance (5%)
    if (Utils::getRandomInt(1, 100) <= 5) {
        baseDamage = static_cast<int>(baseDamage * 1.5);
        std::cout << "Critical hit! " << std::endl;
    }
    
    // Miss chance (2%)
    if (Utils::getRandomInt(1, 100) <= 2) {
        std::cout << name << " missed!" << std::endl;
        return 0;
    }
    
    return baseDamage;
}

int Character::useSkill(const std::string& skillName) {
    for (const auto& skill : skills) {
        if (skill->name == skillName) {
            if (currentMp >= skill->cost) {
                currentMp -= skill->cost;
                return skill->useSkill();
            }
            std::cout << "Not enough mana!" << std::endl;
            return 0;
        }
    }
    std::cout << "Unknown skill!" << std::endl;
    return 0;
}

void Character::takeDamage(int damage) {
    // Calculate actual damage with defense
    int actualDamage = std::max(1, damage - defense);
    currentHp -= actualDamage;
    
    if (currentHp < 0) currentHp = 0;
}

void Character::heal(int amount) {
    currentHp = std::min(currentHp + amount, maxHp);
}

bool Character::canUseSkill(const std::string& skillName) const {
    for (const auto& skill : skills) {
        if (skill->name == skillName) {
            return currentMp >= skill->cost;
        }
    }
    return false;
}

void Character::equipWeapon(std::unique_ptr<Weapon> w) {
    weapon = std::move(w);
    updateStats();
}

void Character::equipArmor(std::unique_ptr<Armor> a) {
    armor = std::move(a);
    updateStats();
}

void Character::unequipWeapon() {
    weapon = nullptr;
    updateStats();
}

void Character::unequipArmor() {
    armor = nullptr;
    updateStats();
}

// Player implementation
Player::Player(const std::string& n, ClassType type)
    : Character(n, type) {
    initializeClassSkills();
}

Player::~Player() = default;

void Player::initializeClassSkills() {
    skills.clear();
    
    switch (classType) {
        case ClassType::WARRIOR:
            skills.push_back(std::make_unique<Skill>("Slash", 5, 25, 0, "Heavy physical attack"));
            skills.push_back(std::make_unique<Skill>(" Heal", 10, 0, 30, "Restores health"));
            skills.push_back(std::make_unique<Skill>(" Defend", 8, 0, 0, "Reduces incoming damage", true));
            break;
            
        case ClassType::MAGE:
            skills.push_back(std::make_unique<Skill>("Fireball", 15, 40, 0, "Powerful fire spell"));
            skills.push_back(std::make_unique<Skill>(" Heal", 10, 0, 35, "Restores health"));
            skills.push_back(std::make_unique<Skill>("Ice Shield", 12, 0, 0, "Reduces incoming damage", true));
            break;
            
        case ClassType::ROGUE:
            skills.push_back(std::make_unique<Skill>("Backstab", 8, 30, 0, "Critical attack from shadows"));
            skills.push_back(std::make_unique<Skill>("Heal", 10, 0, 25, "Restores health"));
            skills.push_back(std::make_unique<Skill>(" Dodge", 6, 0, 0, "Increases evasion", true));
            break;
    }
}

void Player::addItem(const std::string& item) {
    inventory.push_back(item);
}

void Player::removeItem(const std::string& item) {
    auto it = std::find(inventory.begin(), inventory.end(), item);
    if (it != inventory.end()) {
        inventory.erase(it);
    }
}

bool Player::hasItem(const std::string& item) const {
    return std::find(inventory.begin(), inventory.end(), item) != inventory.end();
}

void Player::learnSkill(const std::string& skillName) {
    if (!hasLearnedSkill(skillName)) {
        learnedSkills.push_back(skillName);
    }
}

bool Player::hasLearnedSkill(const std::string& skillName) const {
    return std::find(learnedSkills.begin(), learnedSkills.end(), skillName) != learnedSkills.end();
}

void Player::displaySkills() const {
    std::cout << "\n--- Skills ---" << std::endl;
    for (const auto& skill : skills) {
        std::cout << "  " << skill->name << " (Cost: " << skill->cost << " MP)" << std::endl;
        std::cout << "    " << skill->description << std::endl;
    }
}

int Player::attackEnemy() {
    int baseDamage = Character::attackEnemy();
    
    // Warrior bonus
    if (classType == ClassType::WARRIOR) {
        baseDamage = static_cast<int>(baseDamage * 1.1);
    }
    
    // Rogue critical bonus
    if (classType == ClassType::ROGUE && Utils::getRandomInt(1, 100) <= 15) {
        baseDamage = static_cast<int>(baseDamage * 2);
        std::cout << "Critical hit from shadows!" << std::endl;
    }
    
    return baseDamage;
}

int Player::useSkill(const std::string& skillName) {
    for (auto& skill : skills) {
        if (skill->name == skillName) {
            if (currentMp >= skill->cost) {
                currentMp -= skill->cost;
                int result = skill->useSkill();
                
                if (skill->isHealing) {
                    currentHp = std::min(currentHp + result, maxHp);
                    std::cout << name << " used " << skillName << " and recovered " << result << " HP!" << std::endl;
                } else {
                    std::cout << name << " used " << skillName << " dealing " << result << " damage!" << std::endl;
                }
                
                return result;
            }
            std::cout << "Not enough mana!" << std::endl;
            return 0;
        }
    }
    std::cout << "Unknown skill!" << std::endl;
    return 0;
}

void Player::takeDamage(int damage) {
    // Rogue dodge chance
    if (classType == ClassType::ROGUE && Utils::getRandomInt(1, 100) <= 20) {
        std::cout << name << " dodged the attack!" << std::endl;
        return;
    }
    
    Character::takeDamage(damage);
}
