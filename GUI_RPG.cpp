#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cmath>

// RNG Utility
class RNG {
private:
    static std::random_device rd;
    static std::mt19937 gen;

public:
    static int roll(int min, int max) {
        std::uniform_int_distribution<> dist(min, max);
        return dist(rd());
    }
    
    static bool chance(double percentage) {
        std::uniform_real_distribution<> dist(0.0, 100.0);
        return dist(rd()) < percentage;
    }
};

std::random_device RNG::rd;
std::mt19937 RNG::gen(std::random_device{}());

// Color Palette
namespace Colors {
    const sf::Color Background(30, 30, 40);
    const sf::Color Panel(50, 50, 60);
    const sf::Color Text(255, 255, 255);
    const sf::Color Primary(70, 130, 180);
    const sf::Color Secondary(100, 150, 200);
    const sf::Color Success(50, 205, 50);
    const sf::Color Warning(255, 215, 0);
    const sf::Color Danger(220, 50, 50);
    const sf::Color HP_Green(50, 205, 50);
    const sf::Color MP_Blue(30, 144, 255);
    const sf::Color Gold_Yellow(255, 215, 0);
    const sf::Color Border(100, 100, 110);
}

// Item Classes
enum class ItemType { POTION, WEAPON, ARMOR, ACCESSORY, CURRENCY };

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

    std::string getName() const { return name; }
    ItemType getType() const { return type; }
    int getValue() const { return value; }
    virtual bool isUsable() const { return false; }
    virtual int use() { return 0; }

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
};

class Weapon : public Item {
private:
    int attackBonus;

public:
    Weapon(const std::string& name, int bonus, int value = 100)
        : Item(name, ItemType::WEAPON, value), attackBonus(bonus) {}

    int getAttackBonus() const { return attackBonus; }
};

class Armor : public Item {
private:
    int defenseBonus;

public:
    Armor(const std::string& name, int bonus, int value = 100)
        : Item(name, ItemType::ARMOR, value), defenseBonus(bonus) {}

    int getDefenseBonus() const { return defenseBonus; }
};

// Base Character
class Character {
protected:
    std::string name;
    int level;
    int maxHP, currentHP;
    int maxMP, currentMP;
    int baseAttack, baseDefense;
    int experience, maxExperience;
    int gold;
    bool isAlive;

public:
    Character(const std::string& n, int lvl = 1)
        : name(n), level(lvl), maxHP(100), currentHP(100),
          maxMP(50), currentMP(50), baseAttack(10), baseDefense(5),
          experience(0), maxExperience(100), gold(0), isAlive(true) {}

    virtual ~Character() = default;

    virtual int calculateAttack() const { return baseAttack; }
    virtual int calculateDefense() const { return baseDefense; }
    virtual int calculateDamage() const {
        int attack = calculateAttack();
        int variance = RNG::roll(-2, 2);
        int damage = std::max(1, attack + variance);
        if (RNG::chance(10.0)) damage *= 2;
        return damage;
    }

    void takeDamage(int damage) {
        int defense = calculateDefense();
        currentHP -= std::max(1, damage - defense);
        if (currentHP <= 0) { currentHP = 0; isAlive = false; }
    }

    void heal(int amount) {
        if (!isAlive) return;
        currentHP = std::min(currentHP + amount, maxHP);
    }

    void restoreMana(int amount) {
        if (!isAlive) return;
        currentMP = std::min(currentMP + amount, maxMP);
    }

    void gainExperience(int exp) {
        experience += exp;
        while (experience >= maxExperience && level < 50) {
            level++;
            maxHP += 20; currentHP = maxHP;
            maxMP += 10; currentMP = maxMP;
            baseAttack += 3;
            baseDefense += 2;
            maxExperience = (int)(maxExperience * 1.5);
            experience = 0;
        }
    }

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
    void setGold(int g) { gold = g; }
    void setAlive(bool alive) { isAlive = alive; }
};

// Player Class
class Player : public Character {
private:
    std::vector<std::unique_ptr<Item>> inventory;
    std::string charClass;

public:
    Player(const std::string& n, const std::string& c, int lvl = 1)
        : Character(n, lvl), charClass(c) {}

    ~Player() = default;

    void levelUp() override {
        Character::levelUp();
    }

    void addItem(std::unique_ptr<Item> item) {
        inventory.push_back(std::move(item));
    }

    bool removeItem(const std::string& itemName) {
        for (auto it = inventory.begin(); it != inventory.end(); ++it) {
            if ((*it)->getName() == itemName) {
                inventory.erase(it);
                return true;
            }
        }
        return false;
    }

    Item* findItem(const std::string& itemName) {
        for (auto& item : inventory) {
            if (item->getName() == itemName) return item.get();
        }
        return nullptr;
    }

    const std::vector<std::unique_ptr<Item>>& getInventory() const { return inventory; }
};

// Enemy Class
class Enemy : public Character {
private:
    std::string enemyType;
    int goldReward, expReward;

public:
    Enemy(const std::string& name, const std::string& type, int level = 1)
        : Character(name, level), enemyType(type) {
        maxHP = 50 + (level * 20);
        currentHP = maxHP;
        baseAttack = 8 + (level * 2);
        baseDefense = 3 + (level * 1);
        goldReward = 10 + (level * 5);
        expReward = 15 + (level * 8);
    }

    std::string getType() const { return enemyType; }
    int getGoldReward() const { return goldReward; }
    int getExpReward() const { return expReward; }
};

// UI Button Class
class Button {
private:
    sf::RectangleShape body;
    sf::Text text;
    sf::Vector2f size;
    sf::Vector2f position;
    sf::Color normalColor;
    sf::Color hoverColor;
    sf::Color activeColor;
    bool hovered;
    bool active;

public:
    Button(const std::string& label, sf::Vector2f pos, sf::Vector2f sz, sf::Color norm, sf::Color hov)
        : size(sz), position(pos), normalColor(norm), hoverColor(hov) {
        body.setSize(size);
        body.setPosition(position);
        body.setFillColor(norm);
        
        text.setString(label);
        text.setFont(text.getFont());
        text.setCharacterSize(18);
        text.setPosition(position + sf::Vector2f(10, 5));
        text.setFillColor(sf::Color::White);
        
        hovered = false;
        active = false;
    }

    void update(const sf::Vector2i& mousePos) {
        bool wasHovered = hovered;
        hovered = (mousePos.x >= position.x && mousePos.x <= position.x + size.x &&
                   mousePos.y >= position.y && mousePos.y <= position.y + size.y);

        if (hovered) body.setFillColor(hoverColor);
        else body.setFillColor(normalColor);
    }

    void setActive(bool state) { active = state; body.setFillColor(active ? activeColor : (hovered ? hoverColor : normalColor)); }
    bool isHovered() const { return hovered; }
    bool isActive() const { return active; }
    sf::Vector2f getPosition() const { return position; }
    sf::Vector2f getSize() const { return size; }

    void draw(sf::RenderWindow& window) {
        window.draw(body);
        window.draw(text);
    }

    static sf::Vector2f getTextSize(const std::string& text, unsigned int charSize = 18) {
        sf::Text t;
        t.setString(text);
        t.setCharacterSize(charSize);
        return sf::Vector2f(t.getLocalBounds().width, t.getLocalBounds().height);
    }
};

// Game GUI Class
class GameGUI {
private:
    sf::RenderWindow window;
    Player player;
    Enemy* currentEnemy;
    Location currentLocation;
    bool isGameRunning;
    int selectedButton;

    std::vector<Button> mainButtons;
    std::vector<Button> townButtons;
    std::vector<Button> combatButtons;

    std::string combatLog;
    int logLines;

    // Enemy pools
    std::vector<std::string> forestEnemies = {"Wolf", "Goblin", "Bandit"};
    std::vector<std::string> caveEnemies = {"Bat", "Spider", "Golem"};

public:
    enum class Location { TOWN, FOREST, CAVE } currentLoc;

    GameGUI(const std::string& name, const std::string& characterClass)
        : window(sf::VideoMode(1024, 768), "Dark Realms - GUI RPG"),
          player(name, characterClass), currentEnemy(nullptr),
          isGameRunning(true), selectedButton(0), logLines(0) {
        
        currentLoc = Location::TOWN;
        player.addItem(std::make_unique<Potion>("Health Potion", 50));
        player.addItem(std::make_unique<Weapon>("Rusty Sword", 2));
        player.addItem(std::make_unique<Armor>("Tattered Clothes", 1));

        window.setFramerateLimit(60);
    }

    void run() {
        while (window.isOpen() && isGameRunning) {
            handleEvents();
            update();
            render();
        }
    }

private:
    void handleEvents() {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                handleMouseClick(event.mouseButton.x, event.mouseButton.y);
            }
        }
    }

    void handleMouseClick(int x, int y) {
        sf::Vector2i mousePos(x, y);

        if (currentLoc == Location::TOWN) {
            for (size_t i = 0; i < townButtons.size(); i++) {
                if (townButtons[i].isHovered()) {
                    handleTownClick(i);
                    break;
                }
            }
        } else {
            for (size_t i = 0; i < mainButtons.size(); i++) {
                if (mainButtons[i].isHovered()) {
                    handleMainClick(i);
                    break;
                }
            }
        }
    }

    void handleTownClick(int index) {
        switch (index) {
            case 0: currentLoc = Location::FOREST; break;
            case 1: currentLoc = Location::CAVE; break;
            case 2: townServices(); break;
            case 3: characterStatus(); break;
            case 4: isGameRunning = false; break;
        }
    }

    void handleMainClick(int index) {
        switch (index) {
            case 0: exploreArea(); break;
            case 1: currentLoc = Location::TOWN; break;
            case 2: characterStatus(); break;
            case 3: saveGame(); break;
            case 4: isGameRunning = false; break;
        }
    }

    void townServices() {
        // Simple healing
        if (player.getGold() >= 20) {
            player.setGold(player.getGold() - 20);
            player.heal(player.getMaxHP());
            player.restoreMana(player.getMaxMP());
            combatLog = "Stayed at inn - all HP and MP restored!";
        }
    }

    void characterStatus() {
        std::string status = "Name: " + player.getName() + "\n";
        status += "Class: " + player.getClass() + "\n";
        status += "Level: " + std::to_string(player.getLevel()) + "\n";
        status += "HP: " + std::to_string(player.getCurrentHP()) + "/" + std::to_string(player.getMaxHP()) + "\n";
        status += "MP: " + std::to_string(player.getCurrentMP()) + "/" + std::to_string(player.getMaxMP()) + "\n";
        status += "Gold: " + std::to_string(player.getGold()) + "\n";
        combatLog = status;
    }

    void exploreArea() {
        if (RNG::chance(60.0)) {
            startCombat();
        } else {
            combatLog = "Nothing happens. You continue exploring.";
        }
    }

    void startCombat() {
        std::vector<std::string>* enemies = nullptr;
        
        if (currentLoc == Location::FOREST) enemies = &forestEnemies;
        else if (currentLoc == Location::CAVE) enemies = &caveEnemies;

        if (enemies) {
            int idx = RNG::roll(0, enemies->size() - 1);
            currentEnemy = new Enemy((*enemies)[idx], (*enemies)[idx], player.getLevel());
            combatLog = "Combat started against " + currentEnemy->getName() + "!";
        }
    }

    void saveGame() {
        combatLog = "Game saved!";
    }

    void update() {
        // Update buttons
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        if (currentLoc == Location::TOWN) {
            for (auto& button : townButtons) {
                button.update(mousePos);
            }
        } else {
            for (auto& button : mainButtons) {
                button.update(mousePos);
            }
        }

        if (currentEnemy && !currentEnemy->getIsAlive()) {
            int gold = currentEnemy->getGoldReward();
            int exp = currentEnemy->getExpReward();
            player.setGold(player.getGold() + gold);
            player.gainExperience(exp);
            combatLog = "Victory! Gained " + std::to_string(gold) + " gold and " + std::to_string(exp) + " XP!";
            delete currentEnemy;
            currentEnemy = nullptr;
        }
    }

    void render() {
        window.clear(Colors::Background);

        // Draw UI Panels
        renderSidebar();
        renderMainArea();
        renderCombatArea();
        renderLogArea();

        window.display();
    }

    void renderSidebar() {
        sf::RectangleShape sidebar(sf::Vector2f(200, window.getSize().y));
        sidebar.setPosition(0, 0);
        sidebar.setFillColor(Colors::Panel);
        window.draw(sidebar);

        sf::Text title("DARK REALMS", sf::Font(), 24);
        title.setPosition(20, 20);
        title.setFillColor(Colors::Primary);
        window.draw(title);

        sf::Text playerInfo(player.getName(), sf::Font(), 16);
        playerInfo.setPosition(20, 60);
        playerInfo.setFillColor(Colors::Text);
        window.draw(playerInfo);

        // Draw HP/MP bars
        Utils::drawBar(window, "HP", player.getCurrentHP(), player.getMaxHP(), sf::Vector2f(20, 100), sf::Vector2f(160, 20), Colors::HP_Green);
        Utils::drawBar(window, "MP", player.getCurrentMP(), player.getMaxMP(), sf::Vector2f(20, 130), sf::Vector2f(160, 20), Colors::MP_Blue);

        sf::Text stats("Level: " + std::to_string(player.getLevel()) + "\nGold: " + std::to_string(player.getGold()) + "\nLocation: " + getLocationName(), sf::Font(), 14);
        stats.setPosition(20, 160);
        stats.setFillColor(Colors::Text);
        window.draw(stats);
    }

    void renderMainArea() {
        // Draw location banner
        sf::RectangleShape banner(sf::Vector2f(window.getSize().x - 200, 50));
        banner.setPosition(200, 0);
        banner.setFillColor(Colors::Primary);
        window.draw(banner);

        sf::Text locationText(getLocationName(), sf::Font(), 28);
        locationText.setPosition(220, 10);
        locationText.setFillColor(Colors::Text);
        window.draw(locationText);

        // Draw buttons
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        if (currentLoc == Location::TOWN) {
            renderTownButtons();
        } else {
            renderExplorationButtons();
        }

        // Draw enemy if in combat
        if (currentEnemy) {
            renderEnemy(currentEnemy);
        }
    }

    void renderTownButtons() {
        std::vector<std::string> labels = {"Explore Forest", "Enter Cave", "Town Services", "Status", "Exit"};
        float startY = 100;

        townButtons.clear();
        for (size_t i = 0; i < labels.size(); i++) {
            sf::Vector2f pos(20, startY + i * 60);
            sf::Vector2f size(160, 50);
            Button btn(labels[i], pos, size, Colors::Primary, Colors::Secondary);
            
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            btn.update(mousePos);
            btn.draw(window);
            
            townButtons.push_back(std::move(btn));
        }
    }

    void renderExplorationButtons() {
        std::vector<std::string> labels = {"Explore Area", "Return to Town", "Status", "Save", "Exit"};
        float startY = 100;

        mainButtons.clear();
        for (size_t i = 0; i < labels.size(); i++) {
            sf::Vector2f pos(20, startY + i * 60);
            sf::Vector2f size(160, 50);
            Button btn(labels[i], pos, size, Colors::Primary, Colors::Secondary);
            
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            btn.update(mousePos);
            btn.draw(window);
            
            mainButtons.push_back(std::move(btn));
        }
    }

    void renderEnemy(Enemy* enemy) {
        float startX = window.getSize().x - 300;
        float startY = 150;

        // Enemy panel
        sf::RectangleShape panel(sf::Vector2f(280, 200));
        panel.setPosition(startX, startY);
        panel.setFillColor(Colors::Panel);
        panel.setOutlineThickness(2);
        panel.setOutlineColor(Colors::Danger);
        window.draw(panel);

        // Enemy info
        sf::Text enemyName(enemy->getName(), sf::Font(), 24);
        enemyName.setPosition(startX + 10, startY + 10);
        enemyName.setFillColor(Colors::Danger);
        window.draw(enemyName);

        sf::Text enemyType(enemy->getType(), sf::Font(), 16);
        enemyType.setPosition(startX + 10, startY + 40);
        enemyType.setFillColor(Colors::Text);
        window.draw(enemyType);

        Utils::drawBar(window, "Enemy HP", enemy->getCurrentHP(), enemy->getMaxHP(), 
                      sf::Vector2f(startX + 10, startY + 70), sf::Vector2f(260, 20), Colors::Danger);

        sf::Text stats("Level: " + std::to_string(enemy->getLevel()) + "\nAttack: " + std::to_string(enemy->getBaseAttack()), 
                      sf::Font(), 14);
        stats.setPosition(startX + 10, startY + 110);
        stats.setFillColor(Colors::Text);
        window.draw(stats);
    }

    void renderCombatArea() {
        if (currentEnemy) {
            float startX = window.getSize().x - 300;
            float startY = 380;

            // Combat controls
            sf::RectangleShape panel(sf::Vector2f(280, 200));
            panel.setPosition(startX, startY);
            panel.setFillColor(Colors::Panel);
            panel.setOutlineThickness(2);
            panel.setOutlineColor(Colors::Border);
            window.draw(panel);

            std::vector<std::string> labels = {"Attack", "Defend", "Heal", "Flee"};
            float btnY = startY + 30;

            combatButtons.clear();
            for (size_t i = 0; i < labels.size(); i++) {
                sf::Vector2f pos(startX + 20, btnY + i * 40);
                sf::Vector2f size(240, 30);
                Button btn(labels[i], pos, size, Colors::Primary, Colors::Secondary);
                
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                btn.update(mousePos);
                btn.draw(window);
                
                combatButtons.push_back(std::move(btn));
            }
        }
    }

    void renderLogArea() {
        float startX = window.getSize().x - 300;
        float startY = 600;

        // Log panel
        sf::RectangleShape panel(sf::Vector2f(280, 150));
        panel.setPosition(startX, startY);
        panel.setFillColor(Colors::Panel);
        panel.setOutlineThickness(2);
        panel.setOutlineColor(Colors::Border);
        window.draw(panel);

        // Log text
        sf::Text logText("Combat Log:", sf::Font(), 14);
        logText.setPosition(startX + 10, startY + 10);
        logText.setFillColor(Colors::Primary);
        window.draw(logText);

        // Display recent log lines
        std::vector<std::string> lines;
        if (!combatLog.empty()) {
            std::stringstream ss(combatLog);
            std::string line;
            while (std::getline(ss, line)) {
                lines.push_back(line);
                if (lines.size() >= 5) break;
            }
        }

        float textY = startY + 40;
        for (size_t i = 0; i < lines.size(); i++) {
            sf::Text lineText(lines[i], sf::Font(), 12);
            lineText.setPosition(startX + 15, textY + i * 18);
            lineText.setFillColor(Colors::Text);
            window.draw(lineText);
        }
    }

    std::string getLocationName() {
        switch (currentLoc) {
            case Location::TOWN: return "Town";
            case Location::FOREST: return "Forest";
            case Location::CAVE: return "Cave";
            default: return "Unknown";
        }
    }
};

// Item Factory
class ItemFactory {
public:
    static std::unique_ptr<Item> createHealthPotion(int amount = 50) {
        return std::make_unique<Potion>("Health Potion", amount, false, 50);
    }

    static std::unique_ptr<Item> createManaPotion(int amount = 30) {
        return std::make_unique<Potion>("Mana Potion", amount, true, 50);
    }

    static std::unique_ptr<Item> createSword() {
        return std::make_unique<Weapon>("Iron Sword", 5);
    }

    static std::unique_ptr<Item> createLeatherArmor() {
        return std::make_unique<Armor>("Leather Armor", 3);
    }
};

int main() {
    // Create splash screen
    sf::RenderWindow splash(sf::VideoMode(800, 600), "Loading...");
    
    sf::RectangleShape bg(sf::Vector2f(800, 600));
    bg.setFillColor(Colors::Background);
    
    sf::Text title("DARK REALMS", sf::Font(), 72);
    title.setPosition(100, 200);
    title.setFillColor(Colors::Primary);
    
    sf::Text subtitle("A GUI RPG Adventure", sf::Font(), 36);
    subtitle.setPosition(200, 300);
    subtitle.setFillColor(Colors::Text);
    
    sf::Text press("Press any key to continue...", sf::Font(), 24);
    press.setPosition(250, 500);
    press.setFillColor(Colors::Success);

    while (splash.isOpen()) {
        sf::Event event;
        while (splash.pollEvent(event)) {
            if (event.type == sf::Event::Closed || event.type == sf::Event::KeyPressed || event.type == sf::Event::MouseButtonPressed) {
                splash.close();
                break;
            }
        }
        
        splash.clear(Colors::Background);
        splash.draw(bg);
        splash.draw(title);
        splash.draw(subtitle);
        splash.draw(press);
        splash.display();
    }

    // Character creation
    std::string name = "Hero";
    std::string characterClass = "Warrior";

    // Create main game window
    GameGUI game(name, characterClass);
    game.run();

    return 0;
}