#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include "Item.h"
#include "Character.h"
#include "Utils.h"

class InventorySystem {
private:
    std::vector<std::unique_ptr<Item>> items;

public:
    InventorySystem() = default;

    void addItem(std::unique_ptr<Item> item) {
        items.push_back(std::move(item));
    }

    bool removeItem(const std::string& itemName) {
        for (auto it = items.begin(); it != items.end(); ++it) {
            if ((*it)->getName() == itemName) {
                items.erase(it);
                return true;
            }
        }
        return false;
    }

    Item* findItem(const std::string& itemName) {
        for (auto& item : items) {
            if (item->getName() == itemName) {
                return item.get();
            }
        }
        return nullptr;
    }

    int getItemCount(const std::string& itemName) const {
        int count = 0;
        for (const auto& item : items) {
            if (item->getName() == itemName) {
                count++;
            }
        }
        return count;
    }

    void display() const {
        Console::box("Inventory");
        if (items.empty()) {
            std::cout << "Inventory is empty." << std::endl;
            return;
        }
        
        for (const auto& item : items) {
            item->display();
            std::cout << std::endl;
        }
    }

    bool hasItem(const std::string& itemName) const {
        return findItem(itemName) != nullptr;
    }

    std::vector<std::string> getAllItemNames() const {
        std::vector<std::string> names;
        for (const auto& item : items) {
            names.push_back(item->getName());
        }
        return names;
    }
};

// Predefined items factory
class ItemFactory {
public:
    // Potions
    static std::unique_ptr<Item> createHealthPotion(int amount = 50) {
        return std::make_unique<Potion>("Health Potion", amount, false, 50);
    }

    static std::unique_ptr<Item> createManaPotion(int amount = 30) {
        return std::make_unique<Potion>("Mana Potion", amount, true, 50);
    }

    // Weapons
    static std::unique_ptr<Item> createWeapon(const std::string& name, int bonus, const std::string& material = "Steel") {
        return std::make_unique<Weapon>(name, bonus, material, 100 + (bonus * 20));
    }

    static std::unique_ptr<Item> createSword() {
        return createWeapon("Iron Sword", 5, "Iron");
    }

    static std::unique_ptr<Item> createAxe() {
        return createWeapon("Battle Axe", 8, "Steel");
    }

    static std::unique_ptr<Item> createMagicStaff() {
        return createWeapon("Magic Staff", 12, "Mystic");
    }

    // Armor
    static std::unique_ptr<Item> createArmor(const std::string& name, int bonus, const std::string& material = "Leather") {
        return std::make_unique<Armor>(name, bonus, material, 100 + (bonus * 20));
    }

    static std::unique_ptr<Item> createLeatherArmor() {
        return createArmor("Leather Armor", 3, "Leather");
    }

    static std::unique_ptr<Item> createChainMail() {
        return createArmor("Chain Mail", 6, "Steel");
    }

    static std::unique_ptr<Item> createPlateArmor() {
        return createArmor("Plate Armor", 10, "Mithril");
    }

    // Accessories
    static std::unique_ptr<Item> createAccessory(const std::string& name, const std::string& effect) {
        return std::make_unique<Accessory>(name, effect, 200);
    }

    static std::unique_ptr<Item> createPowerRing() {
        return createAccessory("Power Ring", "+5 Attack");
    }

    static std::unique_ptr<Item> createDefenseBand() {
        return createAccessory("Defense Band", "+5 Defense");
    }

    static std::unique_ptr<Item> createHealthAmulet() {
        return createAccessory("Health Amulet", "+50 Max HP");
    }

    // Enemy loot drops
    static std::vector<std::unique_ptr<Item>> createRandomLoot(int difficulty) {
        std::vector<std::unique_ptr<Item>> loot;
        
        // Always drop some gold (as currency item)
        loot.push_back(std::make_unique<Item>("Gold", ItemType::CURRENCY, 20 + (difficulty * 5), "Currency"));
        
        // Random potion drop (25% chance)
        if (RNG::chance(25.0)) {
            loot.push_back(createHealthPotion(30 + (difficulty * 5)));
        }
        
        // Random equipment drop (15% chance)
        if (RNG::chance(15.0)) {
            int equipmentType = RNG::roll(1, 3);
            if (equipmentType == 1) {
                loot.push_back(createWeapon("Broken Sword", difficulty, "Rusty"));
            } else if (equipmentType == 2) {
                loot.push_back(createArmor("Rags", difficulty / 2, "Torn"));
            } else {
                loot.push_back(createAccessory("Old Coin", "Mysterious"));
            }
        }
        
        return loot;
    }
};

#endif // INVENTORY_H