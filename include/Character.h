#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <map>
#include <vector>
#include <memory>

// Forward declarations
class Weapon;
class Armor;
class Skill;

enum class ClassType {
    WARRIOR,
    MAGE,
    ROGUE
};

std::string classTypeToString(ClassType type);

class Skill {
public:
    std::string name;
    int cost;
    int damage;
    int heal;
    std::string description;
    bool isHealing;
    
    Skill(const std::string& n, int c, int d, int h, const std::string& desc, bool heal = false);
    int useSkill();
};

class Equipment {
public:
    std::string name;
    int attackBonus;
    int defenseBonus;
    int hpBonus;
    int mpBonus;
    int price;
    
    Equipment(const std::string& n, int att, int def, int hp, int mp, int p);
    virtual ~Equipment() = default;
    
    virtual std::string getType() const = 0;
};

class Weapon : public Equipment {
public:
    int durability;
    
    Weapon(const std::string& n, int att, int dur, int p);
    std::string getType() const override;
};

class Armor : public Equipment {
public:
    int durability;
    
    Armor(const std::string& n, int def, int hp, int p);
    std::string getType() const override;
};

class Character {
protected:
    std::string name;
    int level;
    int experience;
    int maxHp;
    int currentHp;
    int maxMp;
    int currentMp;
    int attack;
    int defense;
    int gold;
    ClassType classType;
    
    std::vector<std::unique_ptr<Skill>> skills;
    std::unique_ptr<Weapon> weapon;
    std::unique_ptr<Armor> armor;
    
    // Skill levels for skill tree
    std::map<std::string, int> skillLevels;
    
public:
    Character(const std::string& n, ClassType type);
    virtual ~Character();
    
    // Getters
    std::string getName() const { return name; }
    int getLevel() const { return level; }
    int getExperience() const { return experience; }
    int getMaxHp() const { return maxHp; }
    int getCurrentHp() const { return currentHp; }
    int getMaxMp() const { return maxMp; }
    int getCurrentMp() const { return currentMp; }
    int getAttack() const { return attack; }
    int getDefense() const { return defense; }
    int getGold() const { return gold; }
    ClassType getClassType() const { return classType; }
    
    const std::vector<std::unique_ptr<Skill>>& getSkills() const { return skills; }
    const Weapon* getWeapon() const { return weapon.get(); }
    const Armor* getArmor() const { return armor.get(); }
    
    // Setters
    void setName(const std::string& n) { name = n; }
    void setLevel(int l) { level = l; updateStats(); }
    void setExperience(int exp) { experience = exp; checkLevelUp(); }
    void setGold(int g) { gold = g; }
    
    // Core methods
    void addExperience(int exp);
    void addGold(int amount);
    bool spendGold(int amount);
    
    // Combat methods
    virtual int attackEnemy();
    virtual int useSkill(const std::string& skillName);
    virtual void takeDamage(int damage);
    virtual void heal(int amount);
    virtual bool canUseSkill(const std::string& skillName) const;
    
    // Equipment methods
    void equipWeapon(std::unique_ptr<Weapon> w);
    void equipArmor(std::unique_ptr<Armor> a);
    voidunequipWeapon();
    voidunequipArmor();
    
    // Utility
    bool isAlive() const { return currentHp > 0; }
    void restoreFullHealth();
    
protected:
    virtual void updateStats();
    virtual void checkLevelUp();
};

// Player-specific class
class Player : public Character {
private:
    std::vector<std::string> inventory;
    std::vector<std::string> learnedSkills;
    
public:
    Player(const std::string& n, ClassType type);
    ~Player();
    
    // Inventory management
    void addItem(const std::string& item);
    void removeItem(const std::string& item);
    bool hasItem(const std::string& item) const;
    const std::vector<std::string>& getInventory() const { return inventory; }
    
    // Skill management
    void learnSkill(const std::string& skillName);
    bool hasLearnedSkill(const std::string& skillName) const;
    void displaySkills() const;
    
    // Override methods
    int attackEnemy() override;
    int useSkill(const std::string& skillName) override;
    void takeDamage(int damage) override;
    
    // Class-specific initialization
    void initializeClassSkills();
};

#endif // CHARACTER_H
