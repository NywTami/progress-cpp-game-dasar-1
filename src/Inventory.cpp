#include "Inventory.h"
#include "Character.h"
#include "Utils.h"
#include <iostream>
#include <algorithm>

// Item implementation
Item::Item(const std::string& n, ItemType t, int v, const std::string& desc,
           int att, int def, int hp, int mp, int qty)
    : name(n), type(t), value(v), attackBonus(att), defenseBonus(def),
      hpBonus(hp), mpBonus(mp), quantity(qty), description(desc) {}

// Inventory implementation
Inventory::Inventory(int slots) : maxSlots(slots) {}

bool Inventory::addItem(const Item& item) {
    // Check if item already exists
    auto it = std::find_if(items.begin(), items.end(),
        [&item](const Item& i) { return i.name == item.name; });
    
    if (it != items.end()) {
        it->quantity += item.quantity;
        return true;
    }
    
    // Check space
    if (items.size() >= static_cast<size_t>(maxSlots)) {
        std::cout << "Inventory full!" << std::endl;
        return false;
    }
    
    items.push_back(item);
    return true;
}

bool Inventory::removeItem(const std::string& name) {
    auto it = std::find_if(items.begin(), items.end(),
        [&name](const Item& i) { return i.name == name; });
    
    if (it != items.end()) {
        items.erase(it);
        return true;
    }
    return false;
}

bool Inventory::hasItem(const std::string& name) const {
    return std::find_if(items.begin(), items.end(),
        [&name](const Item& i) { return i.name == name; }) != items.end();
}

int Inventory::getItemQuantity(const std::string& name) const {
    auto it = std::find_if(items.begin(), items.end(),
        [&name](const Item& i) { return i.name == name; });
    
    if (it != items.end()) {
        return it->quantity;
    }
    return 0;
}

bool Inventory::useItem(const std::string& name, Player& player) {
    auto it = std::find_if(items.begin(), items.end(),
        [&name](const Item& i) { return i.name == name; });
    
    if (it == items.end()) {
        std::cout << "You don't have that item!" << std::endl;
        return false;
    }
    
    if (it->type == ItemType::POTION) {
        if (it->hpBonus > 0) {
            player.heal(it->hpBonus);
            std::cout << player.getName() << " used " << name << " and recovered " << it->hpBonus << " HP!" << std::endl;
        }
        if (it->mpBonus > 0) {
            player.getCurrentMp() = std::min(player.getCurrentMp() + it->mpBonus, player.getMaxMp());
            std::cout << player.getName() << " used " << name << " and recovered " << it->mpBonus << " MP!" << std::endl;
        }
    } else if (it->type == ItemType::WEAPON || it->type == ItemType::ARMOR) {
        std::cout << "Equipping " << name << "..." << std::endl;
        // Equip logic would be handled in equipItem
    }
    
    it->quantity--;
    if (it->quantity <= 0) {
        items.erase(it);
    }
    
    return true;
}

void Inventory::displayInventory() const {
    if (items.empty()) {
        std::cout << "Inventory is empty." << std::endl;
        return;
    }
    
    std::cout << "\n=== Inventory ===" << std::endl;
    std::cout << "Name" << std::setw(15) << "Type" << std::setw(10) << "Qty" << std::setw(10) << "Value" << std::endl;
    Utils::printSeparator('-', 50);
    
    for (const auto& item : items) {
        std::string typeStr;
        switch (item.type) {
            case ItemType::POTION: typeStr = "Potion"; break;
            case ItemType::WEAPON: typeStr = "Weapon"; break;
            case ItemType::ARMOR: typeStr = "Armor"; break;
            case ItemType::ACCESSORY: typeStr = "Accessory"; break;
            default: typeStr = "Other"; break;
        }
        
        std::cout << std::left << std::setw(20) << item.name
                  << std::right << std::setw(10) << typeStr
                  << std::setw(10) << item.quantity
                  << std::setw(10) << item.value << std::endl;
    }
}

void Inventory::displayShop() const {
    std::cout << "\n=== Merchant Shop ===" << std::endl;
    std::cout << "Name" << std::setw(15) << "Type" << std::setw(10) << "Price" << std::endl;
    Utils::printSeparator('-', 50);
    
    for (const auto& item : items) {
        std::string typeStr;
        switch (item.type) {
            case ItemType::POTION: typeStr = "Potion"; break;
            case ItemType::WEAPON: typeStr = "Weapon"; break;
            case ItemType::ARMOR: typeStr = "Armor"; break;
            default: typeStr = "Other"; break;
        }
        
        std::cout << std::left << std::setw(20) << item.name
                  << std::right << std::setw(10) << typeStr
                  << std::setw(10) << item.value << std::endl;
    }
}

int Inventory::getSpace() const {
    return maxSlots - static_cast<int>(items.size());
}

int Inventory::getTotalValue() const {
    int total = 0;
    for (const auto& item : items) {
        total += item.value * item.quantity;
    }
    return total;
}

bool Inventory::isEmpty() const {
    return items.empty();
}

void Inventory::clear() {
    items.clear();
}

// Helper functions for item creation
Item createPotion(const std::string& name, int hp, int mp, int value) {
    return Item(name, ItemType::POTION, value, "Restores health and/or mana", 0, 0, hp, mp);
}

Item createWeapon(const std::string& name, int attack, int value) {
    return Item(name, ItemType::WEAPON, value, "Increases attack power", attack, 0);
}

Item createArmor(const std::string& name, int defense, int hp, int value) {
    return Item(name, ItemType::ARMOR, value, "Increases defense and HP", 0, defense, hp);
}
