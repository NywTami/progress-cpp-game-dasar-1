#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <iostream>

enum class ItemType {
    POTION,
    WEAPON,
    ARMOR,
    ACCESSORY,
    CURRENCY
};

class Item {
protected:
    std::string name;
    ItemType type;
    int value;
    std::string description;

public:
    Item(const std::string& n, ItemType t, int v, const std::string& desc = "")
        : name(n), type(t), value(v), description(desc) {}

    virtual ~Item() = default;

    // Getters
    std::string getName() const { return name; }
    ItemType getType() const { return type; }
    int getValue() const { return value; }
    std::string getDescription() const { return description; }

    // Virtual methods for item-specific behavior
    virtual bool isUsable() const { return false; }
    virtual int use() { return 0; }

    // Display item info
    virtual void display() const {
        std::cout << name << " - Value: " << value << std::endl;
        if (!description.empty()) {
            std::cout << "  " << description << std::endl;
        }
    }

    static std::string getItemTypeName(ItemType type) {
        switch (type) {
            case ItemType::POTION: return "Potion";
            case ItemType::WEAPON: return "Weapon";
            case ItemType::ARMOR: return "Armor";
            case ItemType::ACCESSORY: return "Accessory";
            case ItemType::CURRENCY: return "Currency";
            default: return "Unknown";
        }
    }
};

// Potion class
class Potion : public Item {
private:
    int healAmount;
    bool restoresMana;

public:
    Potion(const std::string& name, int heal, bool mana = false, int value = 50)
        : Item(name, ItemType::POTION, value, mana ? "Restores mana" : "Restores health"),
          healAmount(heal), restoresMana(mana) {}

    bool isUsable() const override { return true; }
    int use() override { return healAmount; }

    bool restoresHealth() const { return !restoresMana; }
    bool restoresMana() const { return restoresMana; }

    void display() const override {
        std::cout << name << " (" << getItemTypeName(type) << ") - Value: " << value << std::endl;
        if (restoresMana) std::cout << "  Restores " << healAmount << " MP" << std::endl;
        else std::cout << "  Restores " << healAmount << " HP" << std::endl;
    }
};

// Weapon class
class Weapon : public Item {
private:
    int attackBonus;
    std::string material;

public:
    Weapon(const std::string& name, int bonus, const std::string& mat = "Steel", int value = 100)
        : Item(name, ItemType::WEAPON, value, mat + " weapon"),
          attackBonus(bonus), material(mat) {}

    int getAttackBonus() const { return attackBonus; }
    std::string getMaterial() const { return material; }

    void display() const override {
        std::cout << name << " (" << getItemTypeName(type) << ") - Value: " << value << std::endl;
        std::cout << "  Attack Bonus: +" << attackBonus << std::endl;
        std::cout << "  Material: " << material << std::endl;
    }
};

// Armor class
class Armor : public Item {
private:
    int defenseBonus;
    std::string material;

public:
    Armor(const std::string& name, int bonus, const std::string& mat = "Leather", int value = 100)
        : Item(name, ItemType::ARMOR, value, mat + " armor"),
          defenseBonus(bonus), material(mat) {}

    int getDefenseBonus() const { return defenseBonus; }
    std::string getMaterial() const { return material; }

    void display() const override {
        std::cout << name << " (" << getItemTypeName(type) << ") - Value: " << value << std::endl;
        std::cout << "  Defense Bonus: +" << defenseBonus << std::endl;
        std::cout << "  Material: " << material << std::endl;
    }
};

// Accessory class
class Accessory : public Item {
private:
    std::string effect;

public:
    Accessory(const std::string& name, const std::string& eff, int value = 200)
        : Item(name, ItemType::ACCESSORY, value, eff), effect(eff) {}

    std::string getEffect() const { return effect; }

    void display() const override {
        std::cout << name << " (" << getItemTypeName(type) << ") - Value: " << value << std::endl;
        std::cout << "  Effect: " << effect << std::endl;
    }
};

#endif // ITEM_H