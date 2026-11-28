#include <windows.h>
#include <windowsx.h>
#include <string>
#include <vector>
#include <sstream>
#include <memory>
#include <random>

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

// Item Types
enum class ItemType { POTION, WEAPON, ARMOR, ACCESSORY };

class Item {
protected:
    std::string name;
    ItemType type;
    int value;

public:
    Item(const std::string& n, ItemType t, int v) : name(n), type(t), value(v) {}
    virtual ~Item() = default;

    std::string getName() const { return name; }
    int getValue() const { return value; }
    virtual bool isUsable() const { return false; }
    virtual int use() { return 0; }
};

class Potion : public Item {
private:
    int healAmount;
    bool restoresMana;

public:
    Potion(const std::string& name, int heal, bool mana = false, int value = 50)
        : Item(name, ItemType::POTION, value), healAmount(heal), restoresMana(mana) {}

    bool isUsable() const override { return true; }
    int use() override { return healAmount; }
    bool restoresHealth() const { return !restoresMana; }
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

    std::string getClass() const { return charClass; }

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

// Game State
enum class GameMode { SPLASH, CHAR_CREATE, MAIN_MENU, COMBAT, INVENTORY };

// UI Controls
struct Button {
    std::string text;
    RECT rect;
    bool hovered;
    bool active;
    COLORREF bgColor;
    COLORREF hoverColor;

    Button(const std::string& t, int x, int y, int w, int h, COLORREF bg, COLORREF hover)
        : text(t), hovered(false), active(false), bgColor(bg), hoverColor(hover) {
        rect.left = x;
        rect.top = y;
        rect.right = x + w;
        rect.bottom = y + h;
    }
};

struct WindowInfo {
    HWND hwnd;
    HINSTANCE hInstance;
    int width;
    int height;
};

// Forward declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
void createControls(WindowInfo& win);
void drawUI(HWND hwnd, GameMode mode, Player& player, Enemy* enemy, std::string& log);
void updateButtons(HWND hwnd, POINT mousePos);

// Global variables
WindowInfo winInfo;
Player* currentPlayer = nullptr;
Enemy* currentEnemy = nullptr;
GameMode currentMode = GameMode::SPLASH;
std::vector<Button> buttons;
std::string combatLog;
std::string selectedClass = "Warrior";
std::string playerName = "Hero";

// Enemy pools
std::vector<std::string> forestEnemies = {"Wolf", "Goblin", "Bandit"};
std::vector<std::string> caveEnemies = {"Bat", "Spider", "Golem"};

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            createControls(winInfo);
            break;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            
            // Fill background
            HBRUSH bgBrush = CreateSolidBrush(RGB(30, 30, 40));
            RECT rc;
            GetClientRect(hwnd, &rc);
            FillRect(hdc, &rc, bgBrush);
            DeleteObject(bgBrush);

            // Draw title
            SetTextColor(hdc, RGB(70, 130, 180));
            SetBkMode(hdc, TRANSPARENT);
            HFONT hFont = CreateFont(48, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, "Arial");
            HFONT oldFont = (HFONT)SelectObject(hdc, hFont);
            std::string title = "DARK REALMS";
            TextOut(hdc, 280, 50, title.c_str(), (int)title.length());
            SelectObject(hdc, oldFont);
            DeleteObject(hFont);

            // Draw UI based on mode
            if (currentPlayer) {
                drawUI(hwnd, currentMode, *currentPlayer, currentEnemy, combatLog);
            }

            EndPaint(hwnd, &ps);
            break;
        }

        case WM_MOUSEMOVE: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            updateButtons(hwnd, pt);
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }

        case WM_LBUTTONDOWN: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            
            // Handle button clicks
            for (size_t i = 0; i < buttons.size(); i++) {
                if (PtInRect(&buttons[i].rect, pt)) {
                    if (currentMode == GameMode::SPLASH) {
                        currentMode = GameMode::CHAR_CREATE;
                    } else if (currentMode == GameMode::CHAR_CREATE) {
                        if (buttons[i].text == "Warrior") selectedClass = "Warrior";
                        else if (buttons[i].text == "Mage") selectedClass = "Mage";
                        else if (buttons[i].text == "Rogue") selectedClass = "Rogue";
                        else if (buttons[i].text == "Back") {
                            currentMode = GameMode::SPLASH;
                        }
                    } else if (currentMode == GameMode::MAIN_MENU) {
                        if (buttons[i].text == "Start Game") {
                            currentPlayer = new Player(playerName, selectedClass);
                            currentPlayer->addItem(std::make_unique<Potion>("Health Potion", 50));
                            currentPlayer->addItem(std::make_unique<Weapon>("Rusty Sword", 2));
                            currentPlayer->addItem(std::make_unique<Armor>("Tattered Clothes", 1));
                            currentMode = GameMode::MAIN_MENU;
                        } else if (buttons[i].text == "Exit") {
                            PostQuitMessage(0);
                        }
                    }
                    break;
                }
            }
            break;
        }

        case WM_DESTROY:
            if (currentPlayer) delete currentPlayer;
            if (currentEnemy) delete currentEnemy;
            PostQuitMessage(0);
            break;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

void createControls(WindowInfo& win) {
    buttons.clear();

    if (currentMode == GameMode::SPLASH) {
        buttons.emplace_back("Start Game", 380, 300, 160, 50, RGB(70, 130, 180), RGB(100, 150, 200));
        buttons.emplace_back("Exit", 380, 370, 160, 50, RGB(220, 50, 50), RGB(255, 80, 80));
    } else if (currentMode == GameMode::CHAR_CREATE) {
        buttons.emplace_back("Warrior", 150, 250, 200, 60, RGB(70, 130, 180), RGB(100, 150, 200));
        buttons.emplace_back("Mage", 450, 250, 200, 60, RGB(70, 130, 180), RGB(100, 150, 200));
        buttons.emplace_back("Rogue", 750, 250, 200, 60, RGB(70, 130, 180), RGB(100, 150, 200));
        buttons.emplace_back("Back", 500, 450, 100, 40, RGB(100, 100, 100), RGB(150, 150, 150));
    }
}

void updateButtons(HWND hwnd, POINT mousePos) {
    for (auto& btn : buttons) {
        btn.hovered = PtInRect(&btn.rect, mousePos);
    }
    InvalidateRect(hwnd, NULL, FALSE);
}

void drawUI(HWND hwnd, GameMode mode, Player& player, Enemy* enemy, std::string& log) {
    HDC hdc = GetDC(hwnd);

    // Draw HP/MP bars
    // Player HP bar
    Rectangle(hdc, 20, 150, 400, 180);
    int hpWidth = (player.getCurrentHP() * 380) / player.getMaxHP();
    HBRUSH hpBrush = CreateSolidBrush(RGB(50, 205, 50));
    FillRect(hdc, &RECT{20, 150, 20 + hpWidth, 180}, hpBrush);
    DeleteObject(hpBrush);
    TextOut(hdc, 20, 130, "HP", 2);

    // Player MP bar
    Rectangle(hdc, 20, 190, 400, 220);
    int mpWidth = (player.getCurrentMP() * 380) / player.getMaxMP();
    HBRUSH mpBrush = CreateSolidBrush(RGB(30, 144, 255));
    FillRect(hdc, &RECT{20, 190, 20 + mpWidth, 220}, mpBrush);
    DeleteObject(mpBrush);
    TextOut(hdc, 20, 170, "MP", 2);

    // Player stats
    std::stringstream ss;
    ss << "Level: " << player.getLevel();
    TextOut(hdc, 20, 230, ss.str().c_str(), (int)ss.str().length());
    
    ss.str("");
    ss << "Class: " << player.getClass();
    TextOut(hdc, 20, 250, ss.str().c_str(), (int)ss.str().length());

    ss.str("");
    ss << "Gold: " << player.getGold();
    SetTextColor(hdc, RGB(255, 215, 0));
    TextOut(hdc, 20, 270, ss.str().c_str(), (int)ss.str().length());
    SetTextColor(hdc, RGB(255, 255, 255));

    // Draw buttons
    for (const auto& btn : buttons) {
        HBRUSH btnBrush = CreateSolidBrush(btn.hovered ? btn.hoverColor : btn.bgColor);
        Rectangle(hdc, btn.rect.left, btn.rect.top, btn.rect.right, btn.rect.bottom);
        FillRect(hdc, &btn.rect, btnBrush);
        DeleteObject(btnBrush);
        
        // Draw button text
        TextOut(hdc, btn.rect.left + 10, btn.rect.top + 15, btn.text.c_str(), (int)btn.text.length());
    }

    // Enemy display (if in combat)
    if (enemy && enemy->getIsAlive()) {
        SetTextColor(hdc, RGB(220, 50, 50));
        std::string enemyName = enemy->getName() + " (Level " + std::to_string(enemy->getLevel()) + ")";
        TextOut(hdc, 600, 150, enemyName.c_str(), (int)enemyName.length());
        SetTextColor(hdc, RGB(255, 255, 255));

        // Enemy HP bar
        Rectangle(hdc, 600, 180, 980, 210);
        int enemyHpWidth = (enemy->getCurrentHP() * 380) / enemy->getMaxHP();
        HBRUSH enemyHpBrush = CreateSolidBrush(RGB(220, 50, 50));
        FillRect(hdc, &RECT{600, 180, 600 + enemyHpWidth, 210}, enemyHpBrush);
        DeleteObject(enemyHpBrush);
    }

    // Combat log
    SetTextColor(hdc, RGB(100, 255, 100));
    TextOut(hdc, 20, 400, "Combat Log:", 11);
    
    SetTextColor(hdc, RGB(200, 200, 200));
    if (!log.empty()) {
        TextOut(hdc, 20, 430, log.c_str(), (int)log.length());
    }

    SetTextColor(hdc, RGB(255, 255, 255));

    ReleaseDC(hwnd, hdc);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Register window class
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(RGB(30, 30, 40));
    wc.lpszClassName = "DarkRealmsWindow";
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

    if (!RegisterClassEx(&wc)) {
        MessageBox(NULL, "Window Registration Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    // Create window
    HWND hwnd = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        "DarkRealmsWindow",
        "Dark Realms - GUI RPG",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1024, 768,
        NULL, NULL, hInstance, NULL
    );

    if (!hwnd) {
        MessageBox(NULL, "Window Creation Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    winInfo.hwnd = hwnd;
    winInfo.hInstance = hInstance;
    winInfo.width = 1024;
    winInfo.height = 768;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // Message loop
    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}