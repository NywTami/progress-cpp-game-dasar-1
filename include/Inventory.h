#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <vector>
#include <map>
#include <memory>

enum class ItemType {
    POTION,
    WEAPON,
    ARMOR,
    ACCESSORY,
    CRAFTING,
    QUEST
};

struct Item {
    std::string name;
    ItemType type;
    int value;
    int attackBonus;
    int defenseBonus;
    int hpBonus;
    int mpBonus;
    int quantity;
    std::string description;
    
    Item(const std::string& n, ItemType t, int v, const std::string& desc,
         int att = 0, int def = 0, int hp = 0, int mp = 0, int qty = 1);
};

class Inventory {
private:
    friend class Game;
    std::vector<Item> items;
    int maxSlots;
    
public:
    Inventory(int slots = 20);
    
    // Item management
    bool addItem(const Item& item);
    bool removeItem(const std::string& name);
    bool hasItem(const std::string& name) const;
    int getItemQuantity(const std::string& name) const;
    
    // Item usage
    bool useItem(const std::string& name, Player& player);
    void displayInventory() const;
    
    // Equipment management
    void equipItem(const std::string& name, Player& player);
    void unequipItem(const std::string& name, Player& player);
    
    // Shop/merchant
    void addShopItem(const Item& item);
    bool buyItem(Item& item, int& gold);
    void displayShop() const;
    
    // Utilities
    int getSpace() const;
    int getTotalValue() const;
    bool isEmpty() const;
    void clear();
    size_t size() const;
};

#endif // INVENTORY_H
