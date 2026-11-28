#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>
#include <iomanip>
#include <ctime>
#include <thread>
#include <chrono>

#ifdef _WIN32
    #include <windows.h>
#endif

namespace Colors {
    const std::string RESET       = "\033[0m";
    const std::string BOLD        = "\033[1m";
    const std::string DIM         = "\033[2m";
    const std::string ITALIC      = "\033[3m";
    const std::string UNDERLINE   = "\033[4m";
    const std::string RED         = "\033[31m";
    const std::string GREEN       = "\033[32m";
    const std::string YELLOW      = "\033[33m";
    const std::string BLUE        = "\033[34m";
    const std::string MAGENTA     = "\033[35m";
    const std::string CYAN        = "\033[36m";
    const std::string WHITE       = "\033[37m";
    const std::string BRIGHT_RED  = "\033[91m";
    const std::string BRIGHT_GREEN= "\033[92m";
    const std::string BRIGHT_YELLOW="\033[93m";
    const std::string BRIGHT_BLUE = "\033[94m";
    const std::string BRIGHT_MAGENTA="\033[95m";
    const std::string BRIGHT_CYAN = "\033[96m";
    const std::string BRIGHT_WHITE= "\033[97m";
    const std::string GRAY        = "\033[90m";
}

class Utils {
public:
    static void initConsole() {
#ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD dwMode = 0;
            if (GetConsoleMode(hOut, &dwMode)) {
                dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
                SetConsoleMode(hOut, dwMode);
            }
        }
        SetConsoleOutputCP(CP_UTF8);
#endif
    }

    static void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    static void pause() {
        std::cout << "\n" << Colors::GRAY << "Tekan [Enter] untuk melanjutkan..." << Colors::RESET;
        std::string dummy;
        std::getline(std::cin, dummy);
    }

    static void delay(int ms) {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    }

    static int getRandomInt(int min, int max) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dis(min, max);
        return dis(gen);
    }

    static int getValidInt(int min, int max, const std::string& prompt = "> ") {
        int input;
        while (true) {
            std::cout << prompt;
            if (!(std::cin >> input)) {
                if (std::cin.eof()) exit(0);
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << Colors::RED << "Input salah! Masukkan angka antara " << min << " - " << max << ".\n" << Colors::RESET;
                continue;
            }
            if (input < min || input > max) {
                std::cout << Colors::RED << "Pilihan tidak valid! Pilih (" << min << "-" << max << ").\n" << Colors::RESET;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return input;
        }
    }

    static std::string getValidString(const std::string& prompt = "> ") {
        std::string input;
        while (true) {
            std::cout << prompt;
            if (!std::getline(std::cin, input)) {
                if (std::cin.eof()) exit(0);
                std::cin.clear();
                continue;
            }
            auto start = input.find_first_not_of(" \t\r\n");
            if (start == std::string::npos) {
                std::cout << Colors::RED << "Input tidak boleh kosong!\n" << Colors::RESET;
                continue;
            }
            return input.substr(start);
        }
    }

    static bool confirm(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string ans;
            if (!std::getline(std::cin, ans)) {
                if (std::cin.eof()) exit(0);
                return false;
            }
            std::transform(ans.begin(), ans.end(), ans.begin(), ::tolower);
            if (ans == "y" || ans == "ya" || ans == "yes") return true;
            if (ans == "n" || ans == "tidak" || ans == "no") return false;
            std::cout << Colors::YELLOW << "Ketik 'y' atau 'n'.\n" << Colors::RESET;
        }
    }

    static std::string makeBar(int current, int max, int width, const std::string& fillColor) {
        if (max <= 0) max = 1;
        if (current < 0) current = 0;
        int filled = (current * width) / max;
        if (filled > width) filled = width;
        std::string s = fillColor + "[";
        for (int i = 0; i < filled; ++i) s += "█";
        s += Colors::GRAY;
        for (int i = filled; i < width; ++i) s += "░";
        s += fillColor + "]" + Colors::RESET;
        return s;
    }

    static std::string getHpBar(int current, int max, int width = 16) {
        double pct = (double)current / (max <= 0 ? 1 : max);
        std::string c = Colors::BRIGHT_GREEN;
        if (pct < 0.25) c = Colors::BRIGHT_RED;
        else if (pct < 0.5) c = Colors::BRIGHT_YELLOW;
        return makeBar(current, max, width, c) + " " + c + std::to_string(current) + "/" + std::to_string(max) + Colors::RESET;
    }

    static std::string getResourceBar(int current, int max, int width, const std::string& name, const std::string& col) {
        return makeBar(current, max, width, col) + " " + col + std::to_string(current) + "/" + std::to_string(max) + " " + name + Colors::RESET;
    }

    static void printHeader(const std::string& title, const std::string& subtitle = "") {
        std::cout << Colors::CYAN << "╔══════════════════════════════════════════════════════════════════════╗\n" << Colors::RESET;
        std::cout << Colors::CYAN << "║ " << Colors::BOLD << Colors::BRIGHT_WHITE;
        int pad = (68 - (int)title.length()) / 2;
        if (pad < 0) pad = 0;
        std::cout << std::string(pad, ' ') << title;
        int padRight = 68 - pad - (int)title.length();
        if (padRight < 0) padRight = 0;
        std::cout << std::string(padRight, ' ') << Colors::CYAN << " ║\n" << Colors::RESET;
        if (!subtitle.empty()) {
            std::cout << Colors::CYAN << "║ " << Colors::GRAY;
            int subPad = (68 - (int)subtitle.length()) / 2;
            if (subPad < 0) subPad = 0;
            std::cout << std::string(subPad, ' ') << subtitle;
            int subPadR = 68 - subPad - (int)subtitle.length();
            if (subPadR < 0) subPadR = 0;
            std::cout << std::string(subPadR, ' ') << Colors::CYAN << " ║\n" << Colors::RESET;
        }
        std::cout << Colors::CYAN << "╚══════════════════════════════════════════════════════════════════════╝\n" << Colors::RESET;
    }

    static void printBox(const std::vector<std::string>& lines, const std::string& col = Colors::CYAN) {
        std::cout << col << "┌──────────────────────────────────────────────────────────────────────┐\n" << Colors::RESET;
        for (const auto& l : lines) {
            std::cout << col << "│ " << Colors::RESET << std::left << std::setw(68) << l << col << " │\n" << Colors::RESET;
        }
        std::cout << col << "└──────────────────────────────────────────────────────────────────────┘\n" << Colors::RESET;
    }
};

enum class EffectType { Buff, Debuff };
enum class TargetStat { AttackPercent, DefensePoints, DefensePercent };

struct StatusEffect {
    std::string name;
    EffectType type;
    TargetStat target_stat;
    int value;
    int remaining_turns;
    bool dispellable;

    StatusEffect(std::string effect_name, EffectType effect_type, TargetStat stat, int effect_value, int duration, bool can_dispel = true)
        : name(std::move(effect_name)), type(effect_type), target_stat(stat),
          value(effect_value), remaining_turns(duration), dispellable(can_dispel) {}
};

struct StatusPreyMark {
    std::string name;
    EffectType type;
    TargetStat target_stat;
    int stacks;
    int max_stacks;
    int duration;
    bool dispellable;

    StatusPreyMark(std::string effect_name, EffectType effect_type, TargetStat stat,
                   int stack_value, int max_stacks_val, int stack_duration, bool can_dispel = true)
        : name(std::move(effect_name)), type(effect_type), target_stat(stat),
          stacks(stack_value), max_stacks(max_stacks_val), duration(stack_duration), dispellable(can_dispel) {}
};

class Entity {
protected:
    std::string nama;
    int hp;
    int max_hp;
    int attack_power;
    int defense;
    int level;
    int exp;
    int max_exp;
    std::map<std::string, int> resources;
    std::vector<StatusEffect> active_effects;
    StatusPreyMark* active_prey_mark;

public:
    Entity(std::string n, int h, int MaxHP, int atk, int def)
        : nama(n), hp(h), max_hp(MaxHP), attack_power(atk), defense(def),
          level(1), exp(0), max_exp(100), active_prey_mark(nullptr) {}

    virtual ~Entity() {
        if (active_prey_mark) {
            delete active_prey_mark;
            active_prey_mark = nullptr;
        }
    }

    std::string getNama() const { return nama; }
    int getHP() const { return hp; }
    int getMaxHP() const { return max_hp; }
    int getDefense() const { return defense; }
    int getLevel() const { return level; }
    int getExp() const { return exp; }
    int getMaxExp() const { return max_exp; }
    int getAttackPower() const { return attack_power; }
    bool isAlive() const { return hp > 0; }
    int getPreyStackCount() const { return active_prey_mark ? active_prey_mark->stacks : 0; }
    const StatusPreyMark* getPreyMark() const { return active_prey_mark; }
    const std::vector<StatusEffect>& getActiveEffects() const { return active_effects; }

    void setLevel(int l) { level = l; }
    void setExp(int e) { exp = e; }
    void setAttackPower(int a) { attack_power = a; }
    void setDefense(int d) { defense = d; }
    void setMaxHP(int m) { max_hp = m; }
    void setHP(int h) { hp = std::min(h, max_hp); }

    virtual int getMana() const { return 0; }
    virtual int getMaxMana() const { return 0; }
    virtual std::string getPrimaryResourceName() const { return ""; }
    virtual int getPrimaryResourceCurrent() const { return 0; }
    virtual int getPrimaryResourceMax() const { return 0; }
    virtual std::string getPrimaryResourceColor() const { return Colors::WHITE; }

    virtual void terimaDamage(int damage) {
        double persen_reduksi = defense / 10.0;
        if (active_prey_mark) {
            persen_reduksi -= active_prey_mark->stacks * 6.0;
        }
        if (persen_reduksi > 85.0) persen_reduksi = 85.0;
        if (persen_reduksi < 0.0) persen_reduksi = 0.0;

        int actual_damage = (int)(damage * (100.0 - persen_reduksi) / 100.0);
        if (actual_damage < 1 && damage > 0) actual_damage = 1;

        hp -= actual_damage;
        if (hp < 0) hp = 0;

        std::cout << Colors::WHITE << "  " << nama << " menerima " << Colors::BRIGHT_RED
                  << actual_damage << Colors::WHITE << " damage! (Def: " << (int)persen_reduksi
                  << "%, Sisa HP: " << hp << "/" << max_hp << ")\n" << Colors::RESET;
    }

    void pulihkanHP(int amount) {
        if (!isAlive() || amount <= 0) return;
        hp += amount;
        if (hp > max_hp) hp = max_hp;
        std::cout << Colors::GREEN << "  " << nama << " pulih +" << amount
                  << " HP! (HP: " << hp << "/" << max_hp << ")\n" << Colors::RESET;
    }

    void tambahDefense(int amount) {
        defense += amount;
        std::cout << Colors::CYAN << "  " << nama << " mendapat buff DEF +" << amount
                  << "! (Total Def: " << defense << ")\n" << Colors::RESET;
    }

    void tambahAttackPower(int amount) {
        attack_power += amount;
        std::cout << Colors::BRIGHT_YELLOW << "  " << nama << " mendapat buff ATK +" << amount
                  << "! (Total Atk: " << attack_power << ")\n" << Colors::RESET;
    }

    void gainExp(int amount) {
        exp += amount;
        std::cout << Colors::BRIGHT_YELLOW << "  " << nama << " memperoleh +" << amount << " EXP!\n" << Colors::RESET;
        while (exp >= max_exp) {
            exp -= max_exp;
            levelUp();
        }
    }

    virtual void levelUp() {
        level++;
        max_exp = level * 100;
        attack_power += 5;
        defense += 3;
        max_hp += 25;
        hp = max_hp;
        std::cout << "\n" << Colors::BRIGHT_YELLOW << Colors::BOLD
                  << "  ★ LEVEL UP! " << nama << " mencapai Level " << level << "! ★\n"
                  << Colors::GREEN << "  +25 Max HP | +5 ATK | +3 DEF | HP Terpulihkan Penuh!\n" << Colors::RESET;
    }

    void applyEffect(const StatusEffect& effect) {
        active_effects.push_back(effect);
        std::cout << Colors::MAGENTA << "  " << nama << " terkena efek: " << effect.name
                  << " (" << effect.remaining_turns << " turn)\n" << Colors::RESET;
    }

    void updateEffects() {
        for (auto it = active_effects.begin(); it != active_effects.end(); ) {
            it->remaining_turns--;
            if (it->name == "Burn") {
                int burn = (int)(max_hp * 0.06);
                if (burn < 3) burn = 3;
                hp = std::max(0, hp - burn);
                std::cout << Colors::BRIGHT_RED << "  🔥 " << nama << " terbakar sebesar " << burn << " damage! (Sisa HP: " << hp << ")\n" << Colors::RESET;
            } else if (it->name == "Poison") {
                int psn = (int)(max_hp * 0.05);
                if (psn < 2) psn = 2;
                hp = std::max(0, hp - psn);
                std::cout << Colors::BRIGHT_GREEN << "  ☠️ " << nama << " terkena racun sebesar " << psn << " damage! (Sisa HP: " << hp << ")\n" << Colors::RESET;
            }
            if (it->remaining_turns <= 0) {
                std::cout << Colors::GRAY << "  Efek " << it->name << " pada " << nama << " telah berakhir.\n" << Colors::RESET;
                it = active_effects.erase(it);
            } else {
                ++it;
            }
        }
        updatePreyMarks();
    }

    void applyPreyMark(const StatusPreyMark& prey_mark) {
        if (!active_prey_mark) {
            active_prey_mark = new StatusPreyMark(prey_mark);
            std::cout << Colors::BRIGHT_RED << "  🎯 " << nama << " terkena Prey Mark! ("
                      << active_prey_mark->stacks << " stack, -" << (active_prey_mark->stacks * 6)
                      << "% DEF, Durasi: " << active_prey_mark->duration << " round)\n" << Colors::RESET;
        } else {
            int old = active_prey_mark->stacks;
            active_prey_mark->stacks = std::min(active_prey_mark->stacks + prey_mark.stacks, active_prey_mark->max_stacks);
            if (prey_mark.duration > 0) active_prey_mark->duration = prey_mark.duration;
            std::cout << Colors::BRIGHT_RED << "  🎯 Prey Mark pada " << nama << " bertambah! ("
                      << old << " -> " << active_prey_mark->stacks << " stack, -"
                      << (active_prey_mark->stacks * 6) << "% DEF)\n" << Colors::RESET;
        }
    }

    void updatePreyMarks() {
        if (active_prey_mark) {
            active_prey_mark->duration--;
            if (active_prey_mark->duration <= 0) {
                std::cout << Colors::GRAY << "  🎯 Prey Mark pada " << nama << " telah berakhir.\n" << Colors::RESET;
                delete active_prey_mark;
                active_prey_mark = nullptr;
            }
        }
    }

    virtual void serang(Entity* target) = 0;
};

class Knight : public Entity {
private:
    int faith;
    int max_faith;

public:
    Knight(std::string n, int h, int MaxHP, int atk, int def, int f = 40, int max_f = 100)
        : Entity(n, h, MaxHP, atk, def), faith(f), max_faith(max_f) {}

    int getFaith() const { return faith; }
    int getMaxFaith() const { return max_faith; }
    void setFaith(int f) { faith = std::min(f, max_faith); }

    std::string getPrimaryResourceName() const override { return "Faith"; }
    int getPrimaryResourceCurrent() const override { return faith; }
    int getPrimaryResourceMax() const override { return max_faith; }
    std::string getPrimaryResourceColor() const override { return Colors::BRIGHT_YELLOW; }

    void levelUp() override {
        Entity::levelUp();
        max_faith += 10;
        faith = max_faith;
    }

    void serang(Entity* target) override {
        std::cout << Colors::BRIGHT_YELLOW << "\n🛡️ " << nama << " menebas " << target->getNama() << " dengan Pedang Suci!\n" << Colors::RESET;
        target->terimaDamage(attack_power);
    }

    void regenFaith() {
        faith = std::min(max_faith, faith + 25);
        std::cout << Colors::BRIGHT_YELLOW << "\n✨ " << nama << " berdoa dan meregenerasi +25 Faith! (" << faith << "/" << max_faith << ")\n" << Colors::RESET;
    }

    void shieldBlock() {
        if (faith >= 20) {
            faith -= 20;
            defense += 12;
            std::cout << Colors::CYAN << "\n🛡️ " << nama << " mengaktifkan Shield Block! (+12 Defense, Sisa Faith: " << faith << ")\n" << Colors::RESET;
        } else {
            std::cout << Colors::RED << "\n⚠️ Faith tidak cukup (" << faith << "/20)! Merapal doa...\n" << Colors::RESET;
            regenFaith();
        }
    }

    void powerStrike(Entity* target) {
        if (faith >= 15) {
            faith -= 15;
            std::cout << Colors::BRIGHT_YELLOW << "\n⚔️ " << nama << " melepaskan Power Strike berkekuatan suci!\n" << Colors::RESET;
            target->terimaDamage(attack_power + 25);
        } else {
            std::cout << Colors::RED << "\n⚠️ Faith tidak cukup! Melakukan tebasan biasa.\n" << Colors::RESET;
            serang(target);
        }
    }

    void ultimateCharge(Entity* target) {
        if (faith >= 35) {
            faith -= 35;
            std::cout << Colors::BRIGHT_RED << Colors::BOLD << "\n⚡ " << nama << " menerjang dengan ULTIMATE CHARGE!\n" << Colors::RESET;
            target->terimaDamage(attack_power * 2 + 30);
        } else {
            std::cout << Colors::RED << "\n⚠️ Faith tidak cukup untuk Ultimate! (" << faith << "/35)\n" << Colors::RESET;
            serang(target);
        }
    }

    void blessDefense(Entity* target) {
        if (faith >= 15) {
            faith -= 15;
            std::cout << Colors::BRIGHT_CYAN << "\n✨ " << nama << " memberkati " << target->getNama() << " dengan pertahanan ilahi (+15 DEF)!\n" << Colors::RESET;
            target->tambahDefense(15);
        } else {
            std::cout << Colors::RED << "\n⚠️ Faith tidak cukup untuk Bless Defense!\n" << Colors::RESET;
            regenFaith();
        }
    }
};

class Mage : public Entity {
private:
    int mana;
    int max_mana;

public:
    Mage(std::string n, int h, int MaxHP, int atk, int def, int m = 60, int max_m = 100)
        : Entity(n, h, MaxHP, atk, def), mana(m), max_mana(max_m) {}

    int getMana() const override { return mana; }
    int getMaxMana() const override { return max_mana; }
    void setMana(int m) { mana = std::min(m, max_mana); }

    std::string getPrimaryResourceName() const override { return "Mana"; }
    int getPrimaryResourceCurrent() const override { return mana; }
    int getPrimaryResourceMax() const override { return max_mana; }
    std::string getPrimaryResourceColor() const override { return Colors::BRIGHT_BLUE; }

    void levelUp() override {
        Entity::levelUp();
        max_mana += 15;
        mana = max_mana;
    }

    void serang(Entity* target) override { basicAttack(target); }

    void basicAttack(Entity* target) {
        std::cout << Colors::BLUE << "\n🔮 " << nama << " menembakkan proyektil sihir dasar ke " << target->getNama() << "!\n" << Colors::RESET;
        target->terimaDamage(attack_power);
    }

    void fireball(Entity* target) {
        if (mana >= 12) {
            mana -= 12;
            int dmg = attack_power + 28;
            std::cout << Colors::BRIGHT_RED << "\n🔥 " << nama << " melemparkan FIREBALL dahsyat! (Sisa Mana: " << mana << ")\n" << Colors::RESET;
            target->terimaDamage(dmg);
            if (Utils::getRandomInt(1, 100) <= 60) {
                target->applyEffect(StatusEffect("Burn", EffectType::Debuff, TargetStat::DefensePercent, 0, 3));
            }
        } else {
            std::cout << Colors::RED << "\n⚠️ Mana tidak cukup (" << mana << "/12)! Menggunakan serangan sihir biasa.\n" << Colors::RESET;
            basicAttack(target);
        }
    }

    void ultimateBurst(Entity* target) {
        if (mana >= 30) {
            mana -= 30;
            int dmg = attack_power * 2 + 35;
            std::cout << Colors::BRIGHT_MAGENTA << Colors::BOLD << "\n🌟 " << nama << " merapal ULTIMATE ARCANE BURST! (Sisa Mana: " << mana << ")\n" << Colors::RESET;
            target->terimaDamage(dmg);
        } else {
            std::cout << Colors::RED << "\n⚠️ Mana tidak cukup untuk Ultimate! (" << mana << "/30)\n" << Colors::RESET;
            basicAttack(target);
        }
    }

    void regenMana(int amount) {
        mana = std::min(max_mana, mana + amount);
        std::cout << Colors::BRIGHT_BLUE << "\n💧 " << nama << " memulihkan +" << amount << " Mana! (" << mana << "/" << max_mana << ")\n" << Colors::RESET;
    }
};

class Archer : public Entity {
private:
    int arrows;
    int max_arrows;
    int mana;
    int max_mana;

public:
    Archer(std::string n, int h, int MaxHP, int atk, int def, int a = 20, int max_a = 20, int m = 40, int max_m = 60)
        : Entity(n, h, MaxHP, atk, def), arrows(a), max_arrows(max_a), mana(m), max_mana(max_m) {}

    int getArrows() const { return arrows; }
    int getMaxArrows() const { return max_arrows; }
    int getMana() const override { return mana; }
    int getMaxMana() const override { return max_mana; }

    std::string getPrimaryResourceName() const override { return "Arrows / Mana"; }
    int getPrimaryResourceCurrent() const override { return arrows; }
    int getPrimaryResourceMax() const override { return max_arrows; }
    std::string getPrimaryResourceColor() const override { return Colors::GREEN; }

    void levelUp() override {
        Entity::levelUp();
        max_arrows += 3;
        arrows = max_arrows;
        max_mana += 10;
        mana = max_mana;
    }

    void serang(Entity* target) override {
        if (arrows > 0) {
            arrows--;
            std::cout << Colors::GREEN << "\n🏹 " << nama << " menembakkan panah tajam ke " << target->getNama() << "! (Sisa Panah: " << arrows << ")\n" << Colors::RESET;
            target->terimaDamage(attack_power);
        } else {
            std::cout << Colors::YELLOW << "\n🏹 " << nama << " kehabisan panah! Mengisi ulang secara otomatis.\n" << Colors::RESET;
            reloadArrows();
        }
    }

    void basicAttack(Entity* target) {
        std::cout << Colors::GRAY << "\n🗡️ " << nama << " menyerang jarak dekat dengan belati!\n" << Colors::RESET;
        target->terimaDamage(attack_power * 60 / 100);
    }

    void specialAttack(Entity* target) {
        if (arrows > 0 && mana >= 10) {
            arrows--;
            mana -= 10;
            std::cout << Colors::BRIGHT_GREEN << "\n🏹 " << nama << " melepaskan SPECIAL SHOT! (Damage x1.5)\n" << Colors::RESET;
            target->terimaDamage((int)(attack_power * 1.5));
        } else if (arrows <= 0) {
            reloadArrows();
        } else {
            std::cout << Colors::RED << "\n⚠️ Mana tidak cukup! Menembak panah biasa.\n" << Colors::RESET;
            serang(target);
        }
    }

    void fireArrow(Entity* target) {
        if (arrows > 0 && mana >= 10) {
            arrows--;
            mana -= 10;
            std::cout << Colors::BRIGHT_RED << "\n🔥 " << nama << " meluncurkan FIRE ARROW ke " << target->getNama() << "!\n" << Colors::RESET;
            target->terimaDamage(attack_power + 28);
            target->applyEffect(StatusEffect("Burn", EffectType::Debuff, TargetStat::DefensePercent, 0, 2));
        } else if (arrows <= 0) {
            reloadArrows();
        } else {
            serang(target);
        }
    }

    void lightningArrow(Entity* target) {
        if (arrows > 0 && mana >= 15) {
            arrows--;
            mana -= 15;
            std::cout << Colors::BRIGHT_YELLOW << "\n⚡ " << nama << " melepaskan LIGHTNING ARROW menembus armor!\n" << Colors::RESET;
            target->terimaDamage(attack_power + 38);
        } else if (arrows <= 0) {
            reloadArrows();
        } else {
            serang(target);
        }
    }

    void poisonArrow(Entity* target) {
        if (arrows > 0 && mana >= 10) {
            arrows--;
            mana -= 10;
            std::cout << Colors::GREEN << "\n☠️ " << nama << " menembakkan POISON ARROW ke " << target->getNama() << "!\n" << Colors::RESET;
            target->terimaDamage(attack_power + 18);
            target->applyEffect(StatusEffect("Poison", EffectType::Debuff, TargetStat::DefensePercent, 0, 3));
        } else if (arrows <= 0) {
            reloadArrows();
        } else {
            serang(target);
        }
    }

    void multiShot(Entity* target) {
        if (arrows >= 2 && mana >= 15) {
            arrows -= 2;
            mana -= 15;
            std::cout << Colors::BRIGHT_GREEN << "\n🏹🏹 " << nama << " melepaskan MULTI SHOT ganda!\n" << Colors::RESET;
            target->terimaDamage(attack_power * 2);
        } else if (arrows < 2) {
            std::cout << Colors::YELLOW << "\nPanah kurang dari 2! Mengisi ulang.\n" << Colors::RESET;
            reloadArrows();
        } else {
            serang(target);
        }
    }

    void ultimateArrow(Entity* target) {
        if (arrows >= 1 && mana >= 25) {
            arrows--;
            mana -= 25;
            std::cout << Colors::BRIGHT_RED << Colors::BOLD << "\n🌟 " << nama << " menarik busur maksimal: ULTIMATE RAIN ARROW!\n" << Colors::RESET;
            target->terimaDamage(attack_power * 3);
        } else {
            std::cout << Colors::RED << "\nSumber daya tidak cukup untuk Ultimate!\n" << Colors::RESET;
            serang(target);
        }
    }

    void reloadArrows() {
        int add = std::max(5, max_arrows * 50 / 100);
        arrows = std::min(max_arrows, arrows + add);
        std::cout << Colors::GREEN << "\n🏹 " << nama << " mengisi ulang +" << add << " anak panah! (" << arrows << "/" << max_arrows << ")\n" << Colors::RESET;
    }

    void regenMana() {
        int add = max_mana * 50 / 100;
        mana = std::min(max_mana, mana + add);
        std::cout << Colors::BLUE << "\n💧 " << nama << " fokus dan memulihkan +" << add << " Mana! (" << mana << "/" << max_mana << ")\n" << Colors::RESET;
    }
};

class Berserker : public Entity {
private:
    int rage;
    int max_rage;
    int berserk_turns_remaining;

    float calculateDamageMultiplier() const {
        if (berserk_turns_remaining > 0 || rage >= 300) return 2.5f;
        return 1.0f + (rage / 30) * 0.1f;
    }

public:
    Berserker(std::string n, int h, int MaxHP, int atk, int r = 0, int max_r = 300)
        : Entity(n, h, MaxHP, atk, 0), rage(r), max_rage(max_r), berserk_turns_remaining(0) {}

    int getRage() const { return rage; }
    int getMaxRage() const { return max_rage; }
    int getBerserkTurns() const { return berserk_turns_remaining; }
    bool isBerserk() const { return berserk_turns_remaining > 0; }

    std::string getPrimaryResourceName() const override { return "Rage"; }
    int getPrimaryResourceCurrent() const override { return rage; }
    int getPrimaryResourceMax() const override { return max_rage; }
    std::string getPrimaryResourceColor() const override { return Colors::BRIGHT_RED; }

    void levelUp() override {
        Entity::levelUp();
        defense = 0;
    }

    void gainRage(int amount) {
        if (amount <= 0 || !isAlive()) return;
        rage = std::min(max_rage, rage + amount);
        std::cout << Colors::BRIGHT_RED << "  💢 " << nama << " memperoleh +" << amount << " Rage (" << rage << "/" << max_rage << ")\n" << Colors::RESET;
        if (rage >= max_rage && berserk_turns_remaining == 0) {
            berserk_turns_remaining = 4;
            std::cout << Colors::RED << Colors::BOLD << "\n  🔥 BERSERK MODE DIAKTIFKAN! Damage x2.5 selama 4 turn!\n" << Colors::RESET;
        }
    }

    void terimaDamage(int damage) override {
        if (damage <= 0 || !isAlive()) return;
        hp = std::max(0, hp - damage);
        std::cout << Colors::WHITE << "  " << nama << " menerima " << Colors::BRIGHT_RED
                  << damage << Colors::WHITE << " damage murni! (DEF: 0%, Sisa HP: " << hp << "/" << max_hp << ")\n" << Colors::RESET;
        int rage_gain = std::max(2, damage * 10 / 100);
        gainRage(rage_gain);
    }

    void serang(Entity* target) override { basicAttack(target); }

    void basicAttack(Entity* target) {
        float mult = calculateDamageMultiplier();
        int dmg = (int)(attack_power * mult);
        std::cout << Colors::RED << "\n⚔️ " << nama << " menebas liar! (Mult x" << std::fixed << std::setprecision(1) << mult << ")\n" << Colors::RESET;
        target->terimaDamage(dmg);
        gainRage(20);
    }

    void rageStrike(Entity* target) {
        int self_damage = std::max(2, max_hp * 5 / 100);
        float mult = calculateDamageMultiplier();
        int dmg = (int)(attack_power * 1.8f * mult);
        std::cout << Colors::BRIGHT_RED << "\n🔥 " << nama << " melancarkan RAGE STRIKE bertenaga darah!\n" << Colors::RESET;
        target->terimaDamage(dmg);
        hp = std::max(0, hp - self_damage);
        std::cout << Colors::GRAY << "  " << nama << " mengorbankan " << self_damage << " HP untuk kekuatan! (Sisa HP: " << hp << ")\n" << Colors::RESET;
        gainRage(25);
    }

    void whirlwind(Entity* target) {
        int self_damage = std::max(2, max_hp * 4 / 100);
        float mult = calculateDamageMultiplier();
        int dmg = (int)(attack_power * 1.4f * mult);
        std::cout << Colors::RED << "\n🌪️ " << nama << " berputar gila dengan WHIRLWIND!\n" << Colors::RESET;
        target->terimaDamage(dmg);
        hp = std::max(0, hp - self_damage);
        std::cout << Colors::GRAY << "  " << nama << " kehilangan " << self_damage << " HP dari putaran! (Sisa HP: " << hp << ")\n" << Colors::RESET;
        gainRage(20);
    }

    void selfHeal() {
        if (rage >= 30) {
            rage -= 30;
            int heal = max_hp * 18 / 100;
            pulihkanHP(heal);
            std::cout << Colors::BRIGHT_GREEN << "\n💖 " << nama << " membakar 30 Rage untuk meregenerasi +" << heal << " HP!\n" << Colors::RESET;
        } else {
            std::cout << Colors::RED << "\n⚠️ Rage tidak cukup untuk Self Heal (" << rage << "/30)!\n" << Colors::RESET;
        }
    }

    void updateBerserkMode() {
        if (berserk_turns_remaining > 0) {
            berserk_turns_remaining--;
            std::cout << Colors::BRIGHT_RED << "  🔥 Status Berserk tersisa " << berserk_turns_remaining << " turn!\n" << Colors::RESET;
            if (berserk_turns_remaining == 0) {
                rage = 0;
                pulihkanHP(max_hp * 10 / 100);
                std::cout << Colors::GRAY << "  💥 Berserk Mode selesai. Tubuh pulih 10% HP.\n" << Colors::RESET;
            }
        }
    }
};

class Hunter : public Entity {
private:
    int energy;
    int max_energy;
    int pet_health;

public:
    Hunter(std::string n, int h, int MaxHP, int atk, int def, int e = 50, int max_e = 100)
        : Entity(n, h, MaxHP, atk, def), energy(e), max_energy(max_e), pet_health(60) {}

    int getEnergy() const { return energy; }
    int getMaxEnergy() const { return max_energy; }
    int getPetHealth() const { return pet_health; }

    std::string getPrimaryResourceName() const override { return "Energy"; }
    int getPrimaryResourceCurrent() const override { return energy; }
    int getPrimaryResourceMax() const override { return max_energy; }
    std::string getPrimaryResourceColor() const override { return Colors::BRIGHT_CYAN; }

    void levelUp() override {
        Entity::levelUp();
        max_energy += 10;
        energy = max_energy;
        pet_health += 20;
    }

    void serang(Entity* target) override { basicAttack(target); }

    void basicAttack(Entity* target) {
        std::cout << Colors::GREEN << "\n🏹 " << nama << " membidik cepat dan menembak " << target->getNama() << "!\n" << Colors::RESET;
        target->terimaDamage(attack_power);
        regenEnergy(10);
    }

    void powerShot(Entity* target) {
        if (energy >= 20) {
            energy -= 20;
            int dmg = attack_power * 160 / 100;
            std::cout << Colors::BRIGHT_CYAN << "\n🎯 " << nama << " melepaskan POWER SHOT presisi tinggi!\n" << Colors::RESET;
            target->terimaDamage(dmg);
        } else {
            std::cout << Colors::RED << "\n⚠️ Energy tidak cukup (" << energy << "/20)!\n" << Colors::RESET;
            basicAttack(target);
        }
    }

    void beastCompanion(Entity* target) {
        if (energy >= 25) {
            energy -= 25;
            int dmg = attack_power * 100 / 100 + 15;
            std::cout << Colors::BRIGHT_YELLOW << "\n🐺 " << nama << " memerintahkan Serigala Pendamping mencabik " << target->getNama() << "!\n" << Colors::RESET;
            target->terimaDamage(dmg);
            if (target->getPreyStackCount() > 0) {
                StatusPreyMark bonus("Prey", EffectType::Debuff, TargetStat::DefensePercent, 1, 10, 0, true);
                target->applyPreyMark(bonus);
            }
        } else {
            std::cout << Colors::RED << "\n⚠️ Energy tidak cukup untuk Beast Companion!\n" << Colors::RESET;
            basicAttack(target);
        }
    }

    void trackingShot(Entity* target) {
        if (energy >= 15) {
            energy -= 15;
            int dmg = attack_power * 130 / 100;
            std::cout << Colors::CYAN << "\n🎯 " << nama << " meluncurkan TRACKING SHOT tepat mengenai titik vital!\n" << Colors::RESET;
            target->terimaDamage(dmg);
        } else {
            basicAttack(target);
        }
    }

    void disadvantageShot(Entity* target) {
        if (energy >= 20) {
            energy -= 20;
            int dmg = attack_power * 140 / 100;
            std::cout << Colors::YELLOW << "\n🔻 " << nama << " menembakkan DISADVANTAGE SHOT merusak formasi musuh!\n" << Colors::RESET;
            target->terimaDamage(dmg);
            if (target->getPreyStackCount() > 0) {
                StatusPreyMark bonus("Prey", EffectType::Debuff, TargetStat::DefensePercent, 2, 10, 0, true);
                target->applyPreyMark(bonus);
            }
        } else {
            basicAttack(target);
        }
    }

    void huntersMark(Entity* target) {
        if (energy >= 10) {
            energy -= 10;
            std::cout << Colors::BRIGHT_RED << "\n🎯 " << nama << " menandai " << target->getNama() << " dengan HUNTER'S MARK!\n" << Colors::RESET;
            if (target->getPreyStackCount() == 0) {
                StatusPreyMark mark("Prey", EffectType::Debuff, TargetStat::DefensePercent, 5, 10, 4, true);
                target->applyPreyMark(mark);
            } else {
                StatusPreyMark ref("Prey", EffectType::Debuff, TargetStat::DefensePercent, 1, 10, 4, true);
                target->applyPreyMark(ref);
            }
        } else {
            std::cout << Colors::RED << "\n⚠️ Energy tidak cukup untuk Hunter's Mark!\n" << Colors::RESET;
            basicAttack(target);
        }
    }

    void regenEnergy(int amount) {
        energy = std::min(max_energy, energy + amount);
        std::cout << Colors::BRIGHT_CYAN << "  ⚡ Energy terisi +" << amount << " (" << energy << "/" << max_energy << ")\n" << Colors::RESET;
    }
};

class Support : public Entity {
private:
    int mana;
    int max_mana;

public:
    Support(std::string n, int h, int MaxHP, int atk, int def, int m = 80, int max_m = 120)
        : Entity(n, h, MaxHP, atk, def), mana(m), max_mana(max_m) {}

    int getMana() const override { return mana; }
    int getMaxMana() const override { return max_mana; }

    std::string getPrimaryResourceName() const override { return "Mana"; }
    int getPrimaryResourceCurrent() const override { return mana; }
    int getPrimaryResourceMax() const override { return max_mana; }
    std::string getPrimaryResourceColor() const override { return Colors::BRIGHT_GREEN; }

    void levelUp() override {
        Entity::levelUp();
        max_mana += 20;
        mana = max_mana;
    }

    void serang(Entity* target) override { basicAttack(target); }

    void basicAttack(Entity* target) {
        std::cout << Colors::GREEN << "\n🌿 " << nama << " mengayunkan Tongkat Suci ke arah " << target->getNama() << "!\n" << Colors::RESET;
        target->terimaDamage(attack_power);
    }

    void heal(Entity* target) {
        if (mana >= 15) {
            mana -= 15;
            int amount = 45 + level * 5;
            std::cout << Colors::BRIGHT_GREEN << "\n💚 " << nama << " merapal HEALING LIGHT pada " << target->getNama() << "!\n" << Colors::RESET;
            target->pulihkanHP(amount);
        } else {
            std::cout << Colors::RED << "\n⚠️ Mana tidak cukup untuk Heal! (" << mana << "/15)\n" << Colors::RESET;
        }
    }

    void buffDefense(Entity* target) {
        if (mana >= 15) {
            mana -= 15;
            std::cout << Colors::CYAN << "\n✨ " << nama << " memberikan Sacred Armor buff pada " << target->getNama() << "! (+12 DEF)\n" << Colors::RESET;
            target->tambahDefense(12);
        } else {
            std::cout << Colors::RED << "\n⚠️ Mana tidak cukup untuk Buff Defense!\n" << Colors::RESET;
        }
    }

    void buffAttackPower(Entity* target) {
        if (mana >= 20) {
            mana -= 20;
            std::cout << Colors::BRIGHT_YELLOW << "\n✨ " << nama << " memberikan Blessing of Might pada " << target->getNama() << "! (+12 ATK)\n" << Colors::RESET;
            target->tambahAttackPower(12);
        } else {
            std::cout << Colors::RED << "\n⚠️ Mana tidak cukup untuk Buff Attack!\n" << Colors::RESET;
        }
    }

    void holySmite(Entity* target) {
        if (mana >= 25) {
            mana -= 25;
            int dmg = attack_power * 180 / 100 + 15;
            std::cout << Colors::BRIGHT_YELLOW << "\n⚡ " << nama << " memanggil HOLY SMITE dari langit!\n" << Colors::RESET;
            target->terimaDamage(dmg);
        } else {
            basicAttack(target);
        }
    }

    void regenMana(int amount) {
        mana = std::min(max_mana, mana + amount);
        std::cout << Colors::GREEN << "\n🌿 " << nama << " memulihkan +" << amount << " Mana (" << mana << "/" << max_mana << ")\n" << Colors::RESET;
    }
};

class Summoner : public Entity {
private:
    int soul;
    int max_soul;
    int summon_count;

public:
    Summoner(std::string n, int h, int MaxHP, int atk, int def, int s = 50, int max_s = 100, int sc = 0)
        : Entity(n, h, MaxHP, atk, def), soul(s), max_soul(max_s), summon_count(sc) {}

    int getSoul() const { return soul; }
    int getMaxSoul() const { return max_soul; }
    int getSummonCount() const { return summon_count; }

    std::string getPrimaryResourceName() const override { return "Soul"; }
    int getPrimaryResourceCurrent() const override { return soul; }
    int getPrimaryResourceMax() const override { return max_soul; }
    std::string getPrimaryResourceColor() const override { return Colors::MAGENTA; }

    void levelUp() override {
        Entity::levelUp();
        max_soul += 15;
        soul = max_soul;
    }

    void serang(Entity* target) override { basicAttack(target); }

    void basicAttack(Entity* target) {
        std::cout << Colors::MAGENTA << "\n🔮 " << nama << " menyerang dengan percikan energi jiwa!\n" << Colors::RESET;
        target->terimaDamage(attack_power);
    }

    void summonAlly(Entity* target) {
        if (soul >= 25) {
            soul -= 25;
            summon_count++;
            std::cout << Colors::BRIGHT_MAGENTA << "\n🐉 " << nama << " memanggil Shadow Familiar! (Total Summon: " << summon_count << ")\n" << Colors::RESET;
            int dmg = (int)(attack_power * 1.5) + summon_count * 5;
            target->terimaDamage(dmg);
        } else {
            std::cout << Colors::RED << "\n⚠️ Soul tidak cukup (" << soul << "/25)!\n" << Colors::RESET;
            basicAttack(target);
        }
    }

    void arcaneBurst(Entity* target) {
        if (soul >= 20) {
            soul -= 20;
            int dmg = (int)(attack_power * 1.8) + summon_count * 8;
            std::cout << Colors::BRIGHT_CYAN << "\n⚡ " << nama << " melepaskan SOUL BURST dengan ledakan roh!\n" << Colors::RESET;
            target->terimaDamage(dmg);
        } else {
            std::cout << Colors::RED << "\n⚠️ Soul tidak cukup!\n" << Colors::RESET;
            basicAttack(target);
        }
    }

    void manaShield() {
        if (soul >= 15) {
            soul -= 15;
            defense += 15;
            std::cout << Colors::CYAN << "\n🛡️ " << nama << " menyelimuti diri dengan Soul Barrier! (+15 DEF)\n" << Colors::RESET;
        } else {
            std::cout << Colors::RED << "\n⚠️ Soul tidak cukup untuk Shield!\n" << Colors::RESET;
        }
    }

    void regenSoul(int amount) {
        soul = std::min(max_soul, soul + amount);
        std::cout << Colors::MAGENTA << "\n✨ " << nama << " menyerap roh dan memulihkan +" << amount << " Soul (" << soul << "/" << max_soul << ")\n" << Colors::RESET;
    }
};

class Monster : public Entity {
protected:
    int difficulty;
    std::string monster_type;

public:
    enum class Action { ATTACK, SPECIAL, HEAL, BUFF };

    Monster(std::string n, int h, int Mh, int atk, int def, int diff = 1, std::string type = "Normal")
        : Entity(n, h, Mh, atk, def), difficulty(diff), monster_type(type) {}

    int getDifficulty() const { return difficulty; }
    std::string getType() const { return monster_type; }

    void serang(Entity* target) override {
        std::cout << Colors::BRIGHT_RED << "\n🐾 " << nama << " menerjang ganas ke arah " << target->getNama() << "!\n" << Colors::RESET;
        target->terimaDamage(attack_power);
    }

    Action decideAction() {
        int hpPct = (hp * 100) / max_hp;
        int roll = Utils::getRandomInt(1, 100);

        if (difficulty == 1) {
            if (roll <= 75) return Action::ATTACK;
            return Action::SPECIAL;
        } else if (difficulty == 2) {
            if (hpPct < 35 && roll <= 40) return Action::HEAL;
            if (roll <= 65) return Action::ATTACK;
            if (roll <= 85) return Action::SPECIAL;
            return Action::BUFF;
        } else {
            if (hpPct < 40 && roll <= 45) return Action::HEAL;
            if (roll <= 50) return Action::SPECIAL;
            if (roll <= 80) return Action::ATTACK;
            return Action::BUFF;
        }
    }

    void executeMonsterTurn(Entity* target) {
        Action act = decideAction();
        switch (act) {
            case Action::ATTACK: {
                serang(target);
                break;
            }
            case Action::SPECIAL: {
                int dmg = (int)(attack_power * 1.5);
                std::cout << Colors::BRIGHT_RED << "\n🔥 " << nama << " menggunakan JURUS SPESIAL: Serangan Mematikan!\n" << Colors::RESET;
                target->terimaDamage(dmg);
                if (monster_type == "Dragon" || monster_type == "Shadow Mage") {
                    target->applyEffect(StatusEffect("Burn", EffectType::Debuff, TargetStat::DefensePercent, 0, 2));
                }
                break;
            }
            case Action::HEAL: {
                int heal = max_hp * 20 / 100;
                std::cout << Colors::GREEN << "\n✨ " << nama << " memulihkan diri dengan energi kegelapan! (+" << heal << " HP)\n" << Colors::RESET;
                pulihkanHP(heal);
                break;
            }
            case Action::BUFF: {
                std::cout << Colors::BRIGHT_YELLOW << "\n⚡ " << nama << " mengeluarkan auman mengerikan dan memperkuat serangannya! (+8 ATK)\n" << Colors::RESET;
                tambahAttackPower(8);
                break;
            }
        }
    }
};

class MonsterFactory {
public:
    static std::unique_ptr<Monster> createMonster(const std::string& name, int levelMultiplier = 1) {
        int lvl = std::max(1, levelMultiplier);
        if (name == "Goblin Scout") {
            return std::make_unique<Monster>("Goblin Scout", 60 + lvl * 15, 60 + lvl * 15, 12 + lvl * 3, 5 + lvl * 2, 1, "Goblin");
        } else if (name == "Forest Troll") {
            return std::make_unique<Monster>("Forest Troll", 90 + lvl * 20, 90 + lvl * 20, 16 + lvl * 4, 10 + lvl * 2, 1, "Troll");
        } else if (name == "Orc Berserker") {
            return std::make_unique<Monster>("Orc Berserker", 120 + lvl * 25, 120 + lvl * 25, 22 + lvl * 5, 8 + lvl * 2, 2, "Orc");
        } else if (name == "Shadow Mage") {
            return std::make_unique<Monster>("Shadow Mage", 95 + lvl * 18, 95 + lvl * 18, 26 + lvl * 6, 12 + lvl * 3, 2, "Shadow Mage");
        } else if (name == "Dark Knight") {
            return std::make_unique<Monster>("Dark Knight", 150 + lvl * 30, 150 + lvl * 30, 28 + lvl * 6, 25 + lvl * 4, 3, "Knight");
        } else if (name == "Ice Giant") {
            return std::make_unique<Monster>("Ice Giant", 200 + lvl * 35, 200 + lvl * 35, 32 + lvl * 7, 20 + lvl * 4, 3, "Giant");
        } else if (name == "Ancient Dragon") {
            return std::make_unique<Monster>("Ancient Dragon", 280 + lvl * 45, 280 + lvl * 45, 40 + lvl * 8, 30 + lvl * 5, 3, "Dragon");
        } else if (name == "Demon Lord Malakor") {
            return std::make_unique<Monster>("Demon Lord Malakor", 400 + lvl * 60, 400 + lvl * 60, 50 + lvl * 10, 35 + lvl * 6, 3, "Boss");
        }
        return std::make_unique<Monster>("Wild Beast", 70 + lvl * 15, 70 + lvl * 15, 14 + lvl * 3, 6 + lvl * 2, 1, "Beast");
    }
};

enum class ItemCategory { POTION, WEAPON, ARMOR, ACCESSORY };

struct Item {
    std::string name;
    ItemCategory category;
    int value;
    int atk_bonus;
    int def_bonus;
    int hp_bonus;
    int quantity;
    std::string desc;

    Item(std::string n, ItemCategory c, int val, int atk = 0, int def = 0, int hp = 0, int qty = 1, std::string d = "")
        : name(n), category(c), value(val), atk_bonus(atk), def_bonus(def), hp_bonus(hp), quantity(qty), desc(d) {}
};

class Inventory {
private:
    std::vector<Item> items;
    int max_slots;

public:
    Inventory(int slots = 25) : max_slots(slots) {}

    const std::vector<Item>& getItems() const { return items; }
    int getMaxSlots() const { return max_slots; }

    bool addItem(const Item& item) {
        for (auto& it : items) {
            if (it.name == item.name && it.category == ItemCategory::POTION) {
                it.quantity += item.quantity;
                return true;
            }
        }
        if ((int)items.size() >= max_slots) {
            std::cout << Colors::RED << "  Inventory penuh!\n" << Colors::RESET;
            return false;
        }
        items.push_back(item);
        return true;
    }

    bool removeItem(const std::string& name, int qty = 1) {
        for (auto it = items.begin(); it != items.end(); ++it) {
            if (it->name == name) {
                if (it->quantity > qty) {
                    it->quantity -= qty;
                } else {
                    items.erase(it);
                }
                return true;
            }
        }
        return false;
    }

    int getItemCount(const std::string& name) const {
        for (const auto& it : items) {
            if (it.name == name) return it.quantity;
        }
        return 0;
    }

    bool hasPotion() const {
        for (const auto& it : items) {
            if (it.category == ItemCategory::POTION && it.quantity > 0) return true;
        }
        return false;
    }

    void displayInventory() const {
        Utils::printHeader("INVENTORY TAS PETUALANG", "Kapasitas: " + std::to_string(items.size()) + "/" + std::to_string(max_slots));
        if (items.empty()) {
            std::cout << Colors::GRAY << "  (Tas kosong!)\n" << Colors::RESET;
            return;
        }
        std::cout << Colors::CYAN << "  No  Nama Item                     Tipe         Qty   Nilai   Efek\n" << Colors::RESET;
        std::cout << "  ──────────────────────────────────────────────────────────────────\n";
        int idx = 1;
        for (const auto& it : items) {
            std::string typeStr;
            switch (it.category) {
                case ItemCategory::POTION: typeStr = "Potion"; break;
                case ItemCategory::WEAPON: typeStr = "Weapon"; break;
                case ItemCategory::ARMOR: typeStr = "Armor"; break;
                case ItemCategory::ACCESSORY: typeStr = "Accessory"; break;
            }
            std::string statStr = "";
            if (it.atk_bonus > 0) statStr += "+" + std::to_string(it.atk_bonus) + " ATK ";
            if (it.def_bonus > 0) statStr += "+" + std::to_string(it.def_bonus) + " DEF ";
            if (it.hp_bonus > 0) statStr += "+" + std::to_string(it.hp_bonus) + " HP ";
            if (it.category == ItemCategory::POTION) statStr = it.desc;

            std::cout << "  " << std::setw(2) << idx << ". "
                      << std::left << std::setw(26) << it.name
                      << std::setw(12) << typeStr
                      << std::setw(6) << it.quantity
                      << std::setw(7) << (std::to_string(it.value) + "g")
                      << statStr << "\n";
            idx++;
        }
        std::cout << "  ──────────────────────────────────────────────────────────────────\n";
    }

    Item* getItemAt(int idx) {
        if (idx >= 0 && idx < (int)items.size()) return &items[idx];
        return nullptr;
    }
};

struct Location {
    std::string name;
    std::string description;
    int danger_level;
    std::vector<std::string> monster_pool;
    bool is_safe;
};

class Game {
private:
    std::unique_ptr<Entity> player;
    std::string player_class_name;
    Inventory inventory;
    std::vector<Location> locations;
    int current_location_idx;
    int gold;
    int day;
    bool is_running;
    int equipped_weapon_atk;
    int equipped_armor_def;
    std::string equipped_weapon_name;
    std::string equipped_armor_name;

public:
    Game() : current_location_idx(0), gold(150), day(1), is_running(true),
             equipped_weapon_atk(0), equipped_armor_def(0),
             equipped_weapon_name("Tangan Kosong"), equipped_armor_name("Baju Kain") {
        initLocations();
        initStarterInventory();
    }

    void initLocations() {
        locations.push_back({
            "Kota Oakhaven (Aman)",
            "Kota benteng yang ramai dengan pedagang, penginapan hangat, dan para ksatria pelindung.",
            0, {}, true
        });
        locations.push_back({
            "Verdant Plains",
            "Padang rumput luas berangin sepoi-sepoi, sarang goblin liar dan monster hutan pemula.",
            1, {"Goblin Scout", "Forest Troll"}, false
        });
        locations.push_back({
            "Whispering Forest",
            "Hutan lebat misterius di mana pepohonan bergoyang tanpa angin dan suara orc bergema.",
            2, {"Forest Troll", "Orc Berserker"}, false
        });
        locations.push_back({
            "Stonepeak Mountains",
            "Pegunungan batu terjal berlapis salju abadi, rumah bagi para raksasa es dan ksatria kegelapan.",
            3, {"Dark Knight", "Ice Giant"}, false
        });
        locations.push_back({
            "Crimson Swamp",
            "Rawa-rawa beracun bernuansa darah, tempat para penyihir bayangan mempraktikkan ilmu terlarang.",
            3, {"Shadow Mage", "Orc Berserker"}, false
        });
        locations.push_back({
            "Abyssal Dungeon",
            "Labirin bawah tanah purba peninggalan kerajaan terkutuk yang penuh bahaya mematikan.",
            4, {"Dark Knight", "Shadow Mage", "Ice Giant"}, false
        });
        locations.push_back({
            "Dragon's Peak (SARANG BOSS)",
            "Puncak gunung berapi terlarang tempat bersemayamnya Naga Purba dan Raja Iblis Malakor!",
            5, {"Ancient Dragon", "Demon Lord Malakor"}, false
        });
    }

    void initStarterInventory() {
        inventory.addItem(Item("Health Potion", ItemCategory::POTION, 25, 0, 0, 0, 3, "Pulih +50 HP"));
        inventory.addItem(Item("Mana Potion", ItemCategory::POTION, 30, 0, 0, 0, 2, "Pulih +40 Resource"));
    }

    void run() {
        Utils::initConsole();
        showTitleScreen();
        if (checkSaveGame()) {
            if (Utils::confirm("Ditemukan save game! Muat permainan sebelumnya? (y/n): ")) {
                loadGame();
            } else {
                createCharacter();
            }
        } else {
            createCharacter();
        }

        while (is_running && player && player->isAlive()) {
            Utils::clearScreen();
            if (locations[current_location_idx].is_safe) {
                townMenu();
            } else {
                exploreMenu();
            }
        }

        if (player && !player->isAlive()) {
            gameOverScreen();
        }
    }

    void showTitleScreen() {
        Utils::clearScreen();
        std::cout << Colors::BRIGHT_CYAN << Colors::BOLD;
        std::cout << R"(
    ██████╗ ███████╗ █████╗ ██╗     ███╗   ███╗     ██████╗ ███████╗
    ██╔══██╗██╔════╝██╔══██╗██║     ████╗ ████║    ██╔═══██╗██╔════╝
    ██████╔╝█████╗  ███████║██║     ██╔████╔██║    ██║   ██║█████╗  
    ██╔══██╗██╔══╝  ██╔══██║██║     ██║╚██╔╝██║    ██║   ██║██╔══╝  
    ██║  ██║███████╗██║  ██║███████╗██║ ╚═╝ ██║    ╚██████╔╝██║     
    ╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝╚══════╝╚═╝     ╚═╝     ╚═════╝ ╚═╝     
        ██╗     ███████╗ ██████╗ ███████╗███╗   ██╗██████╗ ███████╗
        ██║     ██╔════╝██╔════╝ ██╔════╝████╗  ██║██╔══██╗██╔════╝
        ██║     █████╗  ██║  ███╗█████╗  ██╔██╗ ██║██║  ██║███████╗
        ██║     ██╔══╝  ██║   ██║██╔══╝  ██║╚██╗██║██║  ██║╚════██║
        ███████╗███████╗╚██████╔╝███████╗██║ ╚████║██████╔╝███████║
        ╚══════╝╚══════╝ ╚═════╝ ╚══════╝╚═╝  ╚═══╝╚═════╝ ╚══════╝
        )" << "\n" << Colors::RESET;
        std::cout << Colors::BRIGHT_YELLOW << "           === Turn-Based Terminal RPG Adventure ===\n" << Colors::RESET;
        std::cout << Colors::GRAY << "           Terintegrasi dengan 7 Karakter Unik & Monster Liar\n\n" << Colors::RESET;
        Utils::pause();
    }

    void createCharacter() {
        Utils::clearScreen();
        Utils::printHeader("PEMBUATAN KARAKTER BARU", "Pilih nama dan kelas ksatria terbaikmu!");

        std::string heroName = Utils::getValidString("Masukkan nama pahlawanmu: ");

        std::cout << "\n" << Colors::BRIGHT_YELLOW << "PILIH KELAS KARAKTER:\n" << Colors::RESET;
        std::cout << "  1. " << Colors::BRIGHT_YELLOW << "Knight" << Colors::RESET
                  << "     - Bertahan tinggi, pelindung dengan resource Faith & perisai suci.\n";
        std::cout << "  2. " << Colors::BRIGHT_BLUE << "Mage" << Colors::RESET
                  << "       - Penyihir penghancur, serangan Fireball & Arcane Burst mematikan.\n";
        std::cout << "  3. " << Colors::BRIGHT_GREEN << "Archer" << Colors::RESET
                  << "     - Pemanah lincah, anak panah elemen, racun, petir, & Multi Shot.\n";
        std::cout << "  4. " << Colors::BRIGHT_RED << "Berserker" << Colors::RESET
                  << "  - Monster petarung darah, DEF 0 tapi serangan x2.5 saat Berserk!\n";
        std::cout << "  5. " << Colors::BRIGHT_CYAN << "Hunter" << Colors::RESET
                  << "     - Pemburu taktis, Prey Mark pelemah armor & serigala pendamping.\n";
        std::cout << "  6. " << Colors::GREEN << "Support" << Colors::RESET
                  << "    - Tabib suci, pemulihan HP masif, buff pertahanan & serangan.\n";
        std::cout << "  7. " << Colors::MAGENTA << "Summoner" << Colors::RESET
                  << "   - Pemanggil arwah kuno, memanggil familiar untuk bertarung bersama.\n";

        int choice = Utils::getValidInt(1, 7, "\nPilih kelas (1-7): ");

        switch (choice) {
            case 1:
                player = std::make_unique<Knight>(heroName, 130, 130, 18, 12, 40, 100);
                player_class_name = "Knight";
                break;
            case 2:
                player = std::make_unique<Mage>(heroName, 90, 90, 24, 6, 60, 100);
                player_class_name = "Mage";
                break;
            case 3:
                player = std::make_unique<Archer>(heroName, 105, 105, 20, 8, 20, 20, 40, 60);
                player_class_name = "Archer";
                break;
            case 4:
                player = std::make_unique<Berserker>(heroName, 140, 140, 26, 0, 300);
                player_class_name = "Berserker";
                break;
            case 5:
                player = std::make_unique<Hunter>(heroName, 110, 110, 21, 9, 50, 100);
                player_class_name = "Hunter";
                break;
            case 6:
                player = std::make_unique<Support>(heroName, 115, 115, 16, 10, 80, 120);
                player_class_name = "Support";
                break;
            case 7:
                player = std::make_unique<Summoner>(heroName, 100, 100, 22, 7, 50, 100, 0);
                player_class_name = "Summoner";
                break;
        }

        std::cout << "\n" << Colors::BRIGHT_GREEN << "Selamat datang, " << player->getNama()
                  << " sang " << player_class_name << "! Petualangan agungmu dimulai sekarang!\n" << Colors::RESET;
        Utils::pause();
    }

    void displayPlayerStatusCard() {
        std::cout << Colors::CYAN << "┌──────────────────────────────────────────────────────────────────────┐\n";
        std::cout << "│ " << Colors::BOLD << Colors::BRIGHT_WHITE << std::left << std::setw(28) << (player->getNama() + " (" + player_class_name + ")")
                  << Colors::YELLOW << "Level: " << std::setw(4) << player->getLevel()
                  << Colors::BRIGHT_YELLOW << "Gold: " << std::setw(6) << (std::to_string(gold) + "g")
                  << Colors::WHITE << "Hari ke-" << std::setw(4) << day << Colors::CYAN << " │\n";
        std::cout << "│                                                                      │\n";
        std::cout << "│  HP:  " << std::left << std::setw(34) << Utils::getHpBar(player->getHP(), player->getMaxHP(), 16)
                  << Colors::YELLOW << "EXP: " << player->getExp() << "/" << player->getMaxExp() << Colors::CYAN << "           │\n";

        std::string resName = player->getPrimaryResourceName();
        if (!resName.empty()) {
            std::string resBar = Utils::getResourceBar(player->getPrimaryResourceCurrent(), player->getPrimaryResourceMax(), 16, resName, player->getPrimaryResourceColor());
            std::cout << "│  " << std::left << std::setw(66) << resBar << Colors::CYAN << "│\n";
        }
        std::cout << "│  ATK: " << Colors::BRIGHT_RED << std::setw(4) << (player->getAttackPower() + equipped_weapon_atk)
                  << Colors::CYAN << "  DEF: " << Colors::BRIGHT_BLUE << std::setw(4) << (player->getDefense() + equipped_armor_def)
                  << Colors::GRAY << "  Senjata: " << std::setw(16) << equipped_weapon_name
                  << " Armor: " << std::setw(14) << equipped_armor_name << Colors::CYAN << "│\n";
        std::cout << "└──────────────────────────────────────────────────────────────────────┘\n" << Colors::RESET;
    }

    void townMenu() {
        Utils::printHeader("KOTA OAKHAVEN - SURGA PARA PETUALANG", "Hari ke-" + std::to_string(day) + " | Suasana kota terasa damai dan hangat.");
        displayPlayerStatusCard();

        std::cout << "\n" << Colors::BRIGHT_WHITE << "AKTIVITAS KOTA:\n" << Colors::RESET;
        std::cout << "  1. " << Colors::YELLOW << "Penginapan (Inn)" << Colors::RESET << "   - Menginap dan pulihkan seluruh HP & Resource (15g)\n";
        std::cout << "  2. " << Colors::BRIGHT_GREEN << "Toko Alkemis" << Colors::RESET << "       - Beli potion kesehatan, mana, dan obat penawar\n";
        std::cout << "  3. " << Colors::BRIGHT_RED << "Pandai Besi" << Colors::RESET << "        - Beli dan pasang senjata serta zirah pelindung\n";
        std::cout << "  4. " << Colors::MAGENTA << "Balai Pelatih" << Colors::RESET << "      - Tingkatkan status ATK dan DEF permanen\n";
        std::cout << "  5. " << Colors::CYAN << "Perjalanan Dunia" << Colors::RESET << "   - Berangkat menjelajahi region berbahaya\n";
        std::cout << "  6. " << Colors::WHITE << "Lihat Tas / Item" << Colors::RESET << "   - Kelola isi tas dan gunakan item\n";
        std::cout << "  7. " << Colors::BRIGHT_YELLOW << "Simpan Game" << Colors::RESET << "        - Simpan progres petualanganmu\n";
        std::cout << "  8. " << Colors::GRAY << "Keluar Game" << Colors::RESET << "\n";

        int choice = Utils::getValidInt(1, 8, "\nPilihan (1-8): ");
        switch (choice) {
            case 1: innRest(); break;
            case 2: alchemistShop(); break;
            case 3: blacksmithShop(); break;
            case 4: trainingGrounds(); break;
            case 5: travelMenu(); break;
            case 6: inventoryMenu(); break;
            case 7: saveGame(); break;
            case 8: is_running = false; break;
        }
    }

    void innRest() {
        if (gold >= 15) {
            gold -= 15;
            player->setHP(player->getMaxHP());
            restorePlayerResources();
            day++;
            std::cout << "\n" << Colors::BRIGHT_GREEN << "🛌 Kamu tidur nyenyak di penginapan. HP dan Resource pulih 100%! (-15g)\n" << Colors::RESET;
        } else {
            std::cout << Colors::RED << "\nEmasmu tidak cukup (butuh 15g)!\n" << Colors::RESET;
        }
        Utils::pause();
    }

    void restorePlayerResources() {
        if (auto k = dynamic_cast<Knight*>(player.get())) k->setFaith(k->getMaxFaith());
        else if (auto m = dynamic_cast<Mage*>(player.get())) m->setMana(m->getMaxMana());
        else if (auto a = dynamic_cast<Archer*>(player.get())) { a->reloadArrows(); a->regenMana(); }
        else if (auto h = dynamic_cast<Hunter*>(player.get())) h->regenEnergy(h->getMaxEnergy());
        else if (auto s = dynamic_cast<Support*>(player.get())) s->regenMana(s->getMaxMana());
        else if (auto su = dynamic_cast<Summoner*>(player.get())) su->regenSoul(su->getMaxSoul());
    }

    void alchemistShop() {
        while (true) {
            Utils::clearScreen();
            Utils::printHeader("TOKO ALKEMIS MADAME FLORA", "Emasmu: " + std::to_string(gold) + "g");
            std::cout << "  1. Health Potion (+50 HP)        - 25g\n";
            std::cout << "  2. Greater Health Potion (+120)  - 55g\n";
            std::cout << "  3. Mana / Energy Potion (+40)    - 30g\n";
            std::cout << "  4. Elixir of Life (+Full HP & Res)- 110g\n";
            std::cout << "  5. Kembali ke Kota\n";

            int c = Utils::getValidInt(1, 5, "\nBeli item (1-5): ");
            if (c == 5) break;

            if (c == 1 && gold >= 25) {
                gold -= 25;
                inventory.addItem(Item("Health Potion", ItemCategory::POTION, 25, 0, 0, 0, 1, "Pulih +50 HP"));
                std::cout << Colors::GREEN << "Membeli Health Potion!\n" << Colors::RESET;
            } else if (c == 2 && gold >= 55) {
                gold -= 55;
                inventory.addItem(Item("Greater Health Potion", ItemCategory::POTION, 55, 0, 0, 0, 1, "Pulih +120 HP"));
                std::cout << Colors::GREEN << "Membeli Greater Health Potion!\n" << Colors::RESET;
            } else if (c == 3 && gold >= 30) {
                gold -= 30;
                inventory.addItem(Item("Mana Potion", ItemCategory::POTION, 30, 0, 0, 0, 1, "Pulih +40 Resource"));
                std::cout << Colors::GREEN << "Membeli Mana Potion!\n" << Colors::RESET;
            } else if (c == 4 && gold >= 110) {
                gold -= 110;
                inventory.addItem(Item("Elixir of Life", ItemCategory::POTION, 110, 0, 0, 0, 1, "Pulih Penuh HP & Res"));
                std::cout << Colors::GREEN << "Membeli Elixir of Life!\n" << Colors::RESET;
            } else {
                std::cout << Colors::RED << "Emas tidak cukup!\n" << Colors::RESET;
            }
            Utils::pause();
        }
    }

    void blacksmithShop() {
        while (true) {
            Utils::clearScreen();
            Utils::printHeader("PANDEGA BESI GORIM", "Emasmu: " + std::to_string(gold) + "g");
            std::cout << Colors::YELLOW << "SENJATA:\n" << Colors::RESET;
            std::cout << "  1. Pedang / Busur Besi (+10 ATK)     - 80g\n";
            std::cout << "  2. Senjata Baja Tempa (+22 ATK)      - 180g\n";
            std::cout << "  3. Senjata Mythril Bercahaya (+38)   - 350g\n";
            std::cout << Colors::CYAN << "ZIRAH PELINDUNG:\n" << Colors::RESET;
            std::cout << "  4. Zirah Kulit Tebal (+6 DEF, +20 HP)- 75g\n";
            std::cout << "  5. Zirah Rantai Baja (+15 DEF, +45)  - 170g\n";
            std::cout << "  6. Zirah Mythril Pelindung (+28 DEF) - 340g\n";
            std::cout << "  7. Kembali ke Kota\n";

            int c = Utils::getValidInt(1, 7, "\nPilihan (1-7): ");
            if (c == 7) break;

            if (c == 1 && gold >= 80) {
                gold -= 80;
                equipped_weapon_name = "Senjata Besi";
                equipped_weapon_atk = 10;
                std::cout << Colors::GREEN << "Memasang Senjata Besi (+10 ATK)!\n" << Colors::RESET;
            } else if (c == 2 && gold >= 180) {
                gold -= 180;
                equipped_weapon_name = "Senjata Baja Tempa";
                equipped_weapon_atk = 22;
                std::cout << Colors::GREEN << "Memasang Senjata Baja Tempa (+22 ATK)!\n" << Colors::RESET;
            } else if (c == 3 && gold >= 350) {
                gold -= 350;
                equipped_weapon_name = "Senjata Mythril";
                equipped_weapon_atk = 38;
                std::cout << Colors::GREEN << "Memasang Senjata Mythril (+38 ATK)!\n" << Colors::RESET;
            } else if (c == 4 && gold >= 75) {
                gold -= 75;
                equipped_armor_name = "Zirah Kulit Tebal";
                equipped_armor_def = 6;
                player->setMaxHP(player->getMaxHP() + 20);
                std::cout << Colors::GREEN << "Memasang Zirah Kulit Tebal (+6 DEF, +20 HP)!\n" << Colors::RESET;
            } else if (c == 5 && gold >= 170) {
                gold -= 170;
                equipped_armor_name = "Zirah Rantai Baja";
                equipped_armor_def = 15;
                player->setMaxHP(player->getMaxHP() + 45);
                std::cout << Colors::GREEN << "Memasang Zirah Rantai Baja (+15 DEF, +45 HP)!\n" << Colors::RESET;
            } else if (c == 6 && gold >= 340) {
                gold -= 340;
                equipped_armor_name = "Zirah Mythril";
                equipped_armor_def = 28;
                player->setMaxHP(player->getMaxHP() + 80);
                std::cout << Colors::GREEN << "Memasang Zirah Mythril (+28 DEF, +80 HP)!\n" << Colors::RESET;
            } else {
                std::cout << Colors::RED << "Emas tidak mencukupi!\n" << Colors::RESET;
            }
            Utils::pause();
        }
    }

    void trainingGrounds() {
        Utils::clearScreen();
        Utils::printHeader("BALAI PELATIH TEMPUR", "Emasmu: " + std::to_string(gold) + "g | Latih fisikmu untuk menjadi pahlawan sejati!");
        int atkCost = 50 + player->getLevel() * 20;
        int defCost = 45 + player->getLevel() * 18;

        std::cout << "  1. Latihan Ayunan Pedang / Sihir (+4 ATK Permanen) - Biaya: " << atkCost << "g\n";
        std::cout << "  2. Latihan Ketahanan Fisik (+3 DEF Permanen)      - Biaya: " << defCost << "g\n";
        std::cout << "  3. Kembali\n";

        int c = Utils::getValidInt(1, 3, "\nPilihan (1-3): ");
        if (c == 1) {
            if (gold >= atkCost) {
                gold -= atkCost;
                player->setAttackPower(player->getAttackPower() + 4);
                std::cout << Colors::BRIGHT_GREEN << "\nLatihan selesai! ATK meningkat +4 permanen!\n" << Colors::RESET;
            } else {
                std::cout << Colors::RED << "\nEmas tidak cukup!\n" << Colors::RESET;
            }
            Utils::pause();
        } else if (c == 2) {
            if (gold >= defCost) {
                gold -= defCost;
                player->setDefense(player->getDefense() + 3);
                std::cout << Colors::BRIGHT_GREEN << "\nLatihan selesai! DEF meningkat +3 permanen!\n" << Colors::RESET;
            } else {
                std::cout << Colors::RED << "\nEmas tidak cukup!\n" << Colors::RESET;
            }
            Utils::pause();
        }
    }

    void travelMenu() {
        Utils::clearScreen();
        Utils::printHeader("PETA DUNIA - PILIH DESTINASI PETUALANGAN", "Bahaya mengintai di setiap jengkal tanah luar benteng!");
        for (int i = 0; i < (int)locations.size(); ++i) {
            std::cout << "  " << (i + 1) << ". " << std::left << std::setw(28) << locations[i].name;
            if (locations[i].is_safe) {
                std::cout << Colors::GREEN << "[Zona Aman]" << Colors::RESET;
            } else {
                std::cout << Colors::RED << "[Bahaya Lv." << locations[i].danger_level << "]" << Colors::RESET;
            }
            std::cout << "\n     " << Colors::GRAY << locations[i].description << Colors::RESET << "\n";
        }
        std::cout << "  " << (locations.size() + 1) << ". Batalkan\n";

        int c = Utils::getValidInt(1, (int)locations.size() + 1, "\nPilih tujuan (1-" + std::to_string(locations.size() + 1) + "): ");
        if (c <= (int)locations.size()) {
            current_location_idx = c - 1;
            std::cout << Colors::BRIGHT_CYAN << "\nBerangkat menuju " << locations[current_location_idx].name << "...\n" << Colors::RESET;
            Utils::pause();
        }
    }

    void exploreMenu() {
        const auto& loc = locations[current_location_idx];
        Utils::printHeader("EKSPLORASI: " + loc.name, "Bahaya Level " + std::to_string(loc.danger_level));
        displayPlayerStatusCard();

        std::cout << "\n" << Colors::BRIGHT_WHITE << "PILIHAN AKSI:\n" << Colors::RESET;
        std::cout << "  1. " << Colors::BRIGHT_RED << "Jelajahi Wilayah" << Colors::RESET << "  - Telusuri semak dan gua, cari monster dan harta karun\n";
        std::cout << "  2. " << Colors::BRIGHT_GREEN << "Istirahat Darurat" << Colors::RESET << " - Pulihkan 25% HP dan Resource (Berisiko diserang musuh)\n";
        std::cout << "  3. " << Colors::WHITE << "Buka Tas / Potion" << Colors::RESET << " - Gunakan item pemulih kesehatan\n";
        std::cout << "  4. " << Colors::CYAN << "Kembali ke Kota" << Colors::RESET << "   - Pulang ke Oakhaven untuk beristirahat aman\n";
        std::cout << "  5. " << Colors::YELLOW << "Simpan Permainan" << Colors::RESET << "\n";

        int c = Utils::getValidInt(1, 5, "\nPilihan (1-5): ");
        switch (c) {
            case 1: exploreArea(); break;
            case 2: restInWild(); break;
            case 3: inventoryMenu(); break;
            case 4: current_location_idx = 0; break;
            case 5: saveGame(); break;
        }
    }

    void restInWild() {
        int amb = Utils::getRandomInt(1, 100);
        if (amb <= 30) {
            std::cout << Colors::RED << "\n⚠️ Saat kamu sedang terlelap, musuh mendadak menyergapmu!\n" << Colors::RESET;
            Utils::pause();
            triggerCombat();
        } else {
            int hpRec = player->getMaxHP() * 25 / 100;
            player->pulihkanHP(hpRec);
            std::cout << Colors::GREEN << "\nKamu beristirahat sejenak dan memulihkan +" << hpRec << " HP.\n" << Colors::RESET;
            Utils::pause();
        }
    }

    void exploreArea() {
        Utils::clearScreen();
        std::cout << Colors::CYAN << "Menjelajahi pelosok " << locations[current_location_idx].name << "...\n" << Colors::RESET;
        Utils::delay(600);

        int roll = Utils::getRandomInt(1, 100);
        if (roll <= 55) {
            triggerCombat();
        } else if (roll <= 80) {
            int gFound = Utils::getRandomInt(15, 40) * (current_location_idx + 1);
            gold += gFound;
            std::cout << Colors::BRIGHT_YELLOW << "\n💎 Kamu menemukan peti harta karun kuno tersembunyi berisi " << gFound << " Gold!\n" << Colors::RESET;
            if (Utils::getRandomInt(1, 100) <= 50) {
                inventory.addItem(Item("Health Potion", ItemCategory::POTION, 25, 0, 0, 0, 1, "Pulih +50 HP"));
                std::cout << Colors::GREEN << "Kamu juga menemukan sebotol Health Potion di dalam peti!\n" << Colors::RESET;
            }
            Utils::pause();
        } else if (roll <= 92) {
            std::cout << Colors::BRIGHT_MAGENTA << "\nKamu bertemu dengan seorang pertapa misterius di reruntuhan!\n" << Colors::RESET;
            std::cout << "Pertapa itu memberkatimu dengan mantra kuno: " << Colors::CYAN << "Max HP bertambah +15!\n" << Colors::RESET;
            player->setMaxHP(player->getMaxHP() + 15);
            player->pulihkanHP(15);
            Utils::pause();
        } else {
            std::cout << Colors::GRAY << "\nKamu menjelajah cukup jauh namun suasana hening dan tidak ada apapun.\n" << Colors::RESET;
            Utils::pause();
        }
    }

    void triggerCombat() {
        const auto& loc = locations[current_location_idx];
        if (loc.monster_pool.empty()) return;

        int mIdx = Utils::getRandomInt(0, (int)loc.monster_pool.size() - 1);
        std::string mName = loc.monster_pool[mIdx];
        auto enemy = MonsterFactory::createMonster(mName, loc.danger_level);

        std::cout << Colors::BRIGHT_RED << Colors::BOLD << "\n⚔️ PERTEMPURAN TERJADI! Seekor " << enemy->getNama()
                  << " (Lv." << enemy->getLevel() << ") muncul menantangmu!\n" << Colors::RESET;
        Utils::pause();

        runCombatLoop(std::move(enemy));
    }

    void displayCombatScreen(Monster* enemy, const std::vector<std::string>& logLines) {
        Utils::clearScreen();
        std::cout << Colors::RED << "╔══════════════════════════════════════════════════════════════════════╗\n";
        std::cout << "║ " << Colors::BOLD << Colors::BRIGHT_WHITE << std::left << std::setw(32) << ("PAHLAWAN: " + player->getNama())
                  << Colors::BRIGHT_RED << std::right << std::setw(36) << ("MUSUH: " + enemy->getNama()) << Colors::RED << " ║\n";
        std::cout << "║ " << Colors::RESET << std::left << std::setw(34) << Utils::getHpBar(player->getHP(), player->getMaxHP(), 14)
                  << std::right << std::setw(34) << Utils::getHpBar(enemy->getHP(), enemy->getMaxHP(), 14) << Colors::RED << " ║\n";

        std::string pRes = player->getPrimaryResourceName();
        std::string pResStr = "";
        if (!pRes.empty()) {
            pResStr = Utils::getResourceBar(player->getPrimaryResourceCurrent(), player->getPrimaryResourceMax(), 12, pRes, player->getPrimaryResourceColor());
        }
        std::cout << "║ " << std::left << std::setw(40) << pResStr << std::right << std::setw(28) << ("ATK: " + std::to_string(enemy->getAttackPower()) + " | DEF: " + std::to_string(enemy->getDefense())) << Colors::RED << " ║\n";
        std::cout << "╚══════════════════════════════════════════════════════════════════════╝\n" << Colors::RESET;

        if (enemy->getPreyStackCount() > 0) {
            std::cout << Colors::BRIGHT_RED << "  [Target Prey: " << enemy->getPreyStackCount() << " Stacks | -" << (enemy->getPreyStackCount() * 6) << "% DEF]\n" << Colors::RESET;
        }

        std::cout << Colors::GRAY << "── RIWAYAT PERTEMPURAN ──────────────────────────────────────────────\n" << Colors::RESET;
        int start = std::max(0, (int)logLines.size() - 5);
        for (int i = start; i < (int)logLines.size(); ++i) {
            std::cout << "  " << logLines[i] << "\n";
        }
        std::cout << Colors::GRAY << "─────────────────────────────────────────────────────────────────────\n" << Colors::RESET;
    }

    void runCombatLoop(std::unique_ptr<Monster> enemy) {
        std::vector<std::string> combatLog;
        combatLog.push_back("Pertarungan dimulai melawan " + enemy->getNama() + "!");
        bool playerTurn = true;

        while (player->isAlive() && enemy->isAlive()) {
            displayCombatScreen(enemy.get(), combatLog);

            if (playerTurn) {
                std::cout << Colors::BRIGHT_YELLOW << "\n--- GILIRANMU (" << player_class_name << ") ---\n" << Colors::RESET;
                executePlayerCombatTurn(enemy.get(), combatLog);
            } else {
                std::cout << Colors::BRIGHT_RED << "\n--- GILIRAN MUSUH (" << enemy->getNama() << ") ---\n" << Colors::RESET;
                Utils::delay(700);
                enemy->executeMonsterTurn(player.get());
                combatLog.push_back(enemy->getNama() + " menyerang balik dengan sengit!");

                player->updateEffects();
                enemy->updateEffects();
                if (auto b = dynamic_cast<Berserker*>(player.get())) {
                    b->updateBerserkMode();
                }
            }

            playerTurn = !playerTurn;
            Utils::delay(400);
        }

        displayCombatScreen(enemy.get(), combatLog);

        if (player->isAlive() && !enemy->isAlive()) {
            std::cout << "\n" << Colors::BRIGHT_GREEN << Colors::BOLD << "🎉 KEMENANGAN! Kamu berhasil mengalahkan " << enemy->getNama() << "! 🎉\n" << Colors::RESET;
            int expEarned = enemy->getLevel() * 35 + Utils::getRandomInt(10, 25);
            int goldEarned = enemy->getLevel() * 15 + Utils::getRandomInt(8, 20);
            gold += goldEarned;
            std::cout << Colors::YELLOW << "  Memperoleh: " << goldEarned << " Gold!\n" << Colors::RESET;
            player->gainExp(expEarned);

            if (Utils::getRandomInt(1, 100) <= 45) {
                inventory.addItem(Item("Health Potion", ItemCategory::POTION, 25, 0, 0, 0, 1, "Pulih +50 HP"));
                std::cout << Colors::BRIGHT_GREEN << "  Musuh menjatuhkan Health Potion!\n" << Colors::RESET;
            }
        } else {
            std::cout << "\n" << Colors::BRIGHT_RED << Colors::BOLD << "💀 KAMU TELAH GUGUR DALAM PERTEMPURAN... 💀\n" << Colors::RESET;
        }
        Utils::pause();
    }

    void executePlayerCombatTurn(Monster* enemy, std::vector<std::string>& log) {
        if (auto k = dynamic_cast<Knight*>(player.get())) {
            std::cout << "  1. Serang Pedang        2. Regen Faith (+25)\n";
            std::cout << "  3. Shield Block (20 F)  4. Power Strike (15 F)\n";
            std::cout << "  5. Ultimate Charge (35) 6. Bless Defense (15 F)\n";
            std::cout << "  7. Gunakan Potion       8. Bertahan Penuh\n";
            int c = Utils::getValidInt(1, 8, "Aksi (1-8): ");
            switch (c) {
                case 1: k->serang(enemy); log.push_back("Knight menebas dengan Pedang Suci."); break;
                case 2: k->regenFaith(); log.push_back("Knight berdoa mengisi Faith."); break;
                case 3: k->shieldBlock(); log.push_back("Knight mengaktifkan Shield Block."); break;
                case 4: k->powerStrike(enemy); log.push_back("Knight menghantam Power Strike."); break;
                case 5: k->ultimateCharge(enemy); log.push_back("Knight menerjang Ultimate Charge!"); break;
                case 6: k->blessDefense(k); log.push_back("Knight memberkati pertahanannya."); break;
                case 7: usePotionInCombat(log); break;
                case 8: k->tambahDefense(8); log.push_back("Knight mengambil posisi bertahan."); break;
            }
        } else if (auto m = dynamic_cast<Mage*>(player.get())) {
            std::cout << "  1. Serang Tongkat Sihir 2. Fireball (12 Mana)\n";
            std::cout << "  3. Ultimate Burst (30)  4. Meditasi Mana (+35)\n";
            std::cout << "  5. Gunakan Potion       6. Bertahan Sihir (+10 DEF)\n";
            int c = Utils::getValidInt(1, 6, "Aksi (1-6): ");
            switch (c) {
                case 1: m->serang(enemy); log.push_back("Mage menembak sihir dasar."); break;
                case 2: m->fireball(enemy); log.push_back("Mage meluncurkan Fireball dahsyat!"); break;
                case 3: m->ultimateBurst(enemy); log.push_back("Mage meledakkan Ultimate Burst!"); break;
                case 4: m->regenMana(35); log.push_back("Mage bermeditasi memulihkan mana."); break;
                case 5: usePotionInCombat(log); break;
                case 6: m->tambahDefense(10); log.push_back("Mage membuat pelindung magis."); break;
            }
        } else if (auto a = dynamic_cast<Archer*>(player.get())) {
            std::cout << "  1. Tembak Panah (1 Arrow) 2. Belati Jarak Dekat\n";
            std::cout << "  3. Special Shot (1A/10M)  4. Fire Arrow (1A/10M)\n";
            std::cout << "  5. Lightning Arrow (15M)  6. Poison Arrow (10M)\n";
            std::cout << "  7. Multi Shot (2A/15M)    8. Ultimate Arrow (25M)\n";
            std::cout << "  9. Reload Panah           10. Gunakan Potion\n";
            int c = Utils::getValidInt(1, 10, "Aksi (1-10): ");
            switch (c) {
                case 1: a->serang(enemy); log.push_back("Archer menembakkan sebutir anak panah."); break;
                case 2: a->basicAttack(enemy); log.push_back("Archer menebas cepat dengan belati."); break;
                case 3: a->specialAttack(enemy); log.push_back("Archer menembakkan Special Shot."); break;
                case 4: a->fireArrow(enemy); log.push_back("Archer melesatkan Fire Arrow membara."); break;
                case 5: a->lightningArrow(enemy); log.push_back("Archer menembus dengan Lightning Arrow."); break;
                case 6: a->poisonArrow(enemy); log.push_back("Archer meracuni musuh dengan Poison Arrow."); break;
                case 7: a->multiShot(enemy); log.push_back("Archer melepaskan Multi Shot ganda!"); break;
                case 8: a->ultimateArrow(enemy); log.push_back("Archer melepaskan Ultimate Arrow mematikan!"); break;
                case 9: a->reloadArrows(); log.push_back("Archer mengisi ulang tabung panahnya."); break;
                case 10: usePotionInCombat(log); break;
            }
        } else if (auto b = dynamic_cast<Berserker*>(player.get())) {
            std::cout << "  1. Tebasan Liar           2. Rage Strike (5% HP)\n";
            std::cout << "  3. Whirlwind (4% HP)      4. Self Heal (30 Rage)\n";
            std::cout << "  5. Gunakan Potion         6. Mengaum Buas (+25 Rage)\n";
            int c = Utils::getValidInt(1, 6, "Aksi (1-6): ");
            switch (c) {
                case 1: b->serang(enemy); log.push_back("Berserker menebas buas membabi buta."); break;
                case 2: b->rageStrike(enemy); log.push_back("Berserker mengorbankan darah untuk Rage Strike!"); break;
                case 3: b->whirlwind(enemy); log.push_back("Berserker berputar mengayunkan Whirlwind!"); break;
                case 4: b->selfHeal(); log.push_back("Berserker membakar Rage memulihkan luka."); break;
                case 5: usePotionInCombat(log); break;
                case 6: b->gainRage(25); log.push_back("Berserker mengaum keras menambah amarah!"); break;
            }
        } else if (auto h = dynamic_cast<Hunter*>(player.get())) {
            std::cout << "  1. Tembakan Cepat         2. Power Shot (20 Energy)\n";
            std::cout << "  3. Serigala Pendamping(25)4. Tracking Shot (15 E)\n";
            std::cout << "  4. Disadvantage Shot (20) 6. Hunter's Mark (10 E)\n";
            std::cout << "  7. Gunakan Potion         8. Fokus & Regen Energy (+25)\n";
            int c = Utils::getValidInt(1, 8, "Aksi (1-8): ");
            switch (c) {
                case 1: h->serang(enemy); log.push_back("Hunter membidik dan menembak cepat."); break;
                case 2: h->powerShot(enemy); log.push_back("Hunter melepaskan Power Shot akurat!"); break;
                case 3: h->beastCompanion(enemy); log.push_back("Serigala Hunter mencabik musuh!"); break;
                case 4: h->trackingShot(enemy); log.push_back("Hunter melesatkan Tracking Shot."); break;
                case 5: h->disadvantageShot(enemy); log.push_back("Hunter menembakkan Disadvantage Shot."); break;
                case 6: h->huntersMark(enemy); log.push_back("Hunter menandai kelemahan musuh!"); break;
                case 7: usePotionInCombat(log); break;
                case 8: h->regenEnergy(25); log.push_back("Hunter mengatur nafas mengisi energi."); break;
            }
        } else if (auto s = dynamic_cast<Support*>(player.get())) {
            std::cout << "  1. Serang Tongkat Suci    2. Healing Light (15 M)\n";
            std::cout << "  3. Sacred Armor (+12 Def) 4. Blessing of Might (+12 Atk)\n";
            std::cout << "  5. Holy Smite (25 Mana)   6. Gunakan Potion\n";
            int c = Utils::getValidInt(1, 6, "Aksi (1-6): ");
            switch (c) {
                case 1: s->serang(enemy); log.push_back("Support menyerang dengan tongkat suci."); break;
                case 2: s->heal(s); log.push_back("Support merapal Healing Light pada diri sendiri."); break;
                case 3: s->buffDefense(s); log.push_back("Support memperkuat pertahanan tubuhnya."); break;
                case 4: s->buffAttackPower(s); log.push_back("Support meningkatkan kekuatan serangnya."); break;
                case 5: s->holySmite(enemy); log.push_back("Support memanggil Holy Smite bercahaya!"); break;
                case 6: usePotionInCombat(log); break;
            }
        } else if (auto su = dynamic_cast<Summoner*>(player.get())) {
            std::cout << "  1. Serang Percikan Jiwa   2. Panggil Shadow Familiar (25 S)\n";
            std::cout << "  3. Arcane Soul Burst (20) 4. Soul Barrier (+15 DEF)\n";
            std::cout << "  5. Serap Jiwa (+30 Soul)  6. Gunakan Potion\n";
            int c = Utils::getValidInt(1, 6, "Aksi (1-6): ");
            switch (c) {
                case 1: su->serang(enemy); log.push_back("Summoner menembakkan percikan roh."); break;
                case 2: su->summonAlly(enemy); log.push_back("Familiar Summoner mencabik musuh!"); break;
                case 3: su->arcaneBurst(enemy); log.push_back("Summoner melepaskan Arcane Soul Burst!"); break;
                case 4: su->manaShield(); log.push_back("Summoner memasang Soul Barrier."); break;
                case 5: su->regenSoul(30); log.push_back("Summoner menyerap energi jiwa dari udara."); break;
                case 6: usePotionInCombat(log); break;
            }
        }
    }

    void usePotionInCombat(std::vector<std::string>& log) {
        if (!inventory.hasPotion()) {
            std::cout << Colors::RED << "Tidak ada potion di dalam tas!\n" << Colors::RESET;
            return;
        }
        std::cout << "\nPILIH POTION:\n";
        int p1 = inventory.getItemCount("Health Potion");
        int p2 = inventory.getItemCount("Greater Health Potion");
        int p3 = inventory.getItemCount("Mana Potion");
        int p4 = inventory.getItemCount("Elixir of Life");

        std::cout << "  1. Health Potion (+50 HP) [Tersedia: " << p1 << "]\n";
        std::cout << "  2. Greater Health Potion (+120 HP) [Tersedia: " << p2 << "]\n";
        std::cout << "  3. Mana Potion (+40 Res) [Tersedia: " << p3 << "]\n";
        std::cout << "  4. Elixir of Life (+Penuh) [Tersedia: " << p4 << "]\n";
        std::cout << "  5. Batal\n";

        int c = Utils::getValidInt(1, 5, "Pilih (1-5): ");
        if (c == 1 && p1 > 0) {
            inventory.removeItem("Health Potion", 1);
            player->pulihkanHP(50);
            log.push_back("Meminum Health Potion (+50 HP).");
        } else if (c == 2 && p2 > 0) {
            inventory.removeItem("Greater Health Potion", 1);
            player->pulihkanHP(120);
            log.push_back("Meminum Greater Health Potion (+120 HP).");
        } else if (c == 3 && p3 > 0) {
            inventory.removeItem("Mana Potion", 1);
            restorePlayerResources();
            log.push_back("Meminum Mana Potion memulihkan resource.");
        } else if (c == 4 && p4 > 0) {
            inventory.removeItem("Elixir of Life", 1);
            player->setHP(player->getMaxHP());
            restorePlayerResources();
            log.push_back("Meminum Elixir of Life pulih 100%!");
        } else {
            std::cout << Colors::RED << "Potion tidak tersedia atau dibatalkan.\n" << Colors::RESET;
        }
    }

    void inventoryMenu() {
        while (true) {
            Utils::clearScreen();
            inventory.displayInventory();
            std::cout << "\n  1. Gunakan Potion    2. Kembali\n";
            int c = Utils::getValidInt(1, 2, "Pilih (1-2): ");
            if (c == 2) break;

            std::vector<std::string> dummyLog;
            usePotionInCombat(dummyLog);
            Utils::pause();
        }
    }

    void saveGame() {
        std::ofstream out("savegame.dat");
        if (!out) {
            std::cout << Colors::RED << "Gagal membuat file save!\n" << Colors::RESET;
            Utils::pause();
            return;
        }
        out << player->getNama() << "\n";
        out << player_class_name << "\n";
        out << player->getLevel() << "\n";
        out << player->getExp() << "\n";
        out << player->getHP() << "\n";
        out << player->getMaxHP() << "\n";
        out << player->getAttackPower() << "\n";
        out << player->getDefense() << "\n";
        out << gold << "\n";
        out << day << "\n";
        out << current_location_idx << "\n";
        out << equipped_weapon_atk << "\n";
        out << equipped_armor_def << "\n";
        out << equipped_weapon_name << "\n";
        out << equipped_armor_name << "\n";

        const auto& itms = inventory.getItems();
        out << itms.size() << "\n";
        for (const auto& it : itms) {
            out << it.name << "\n" << (int)it.category << "\n" << it.value << "\n"
                << it.atk_bonus << "\n" << it.def_bonus << "\n" << it.hp_bonus << "\n"
                << it.quantity << "\n" << it.desc << "\n";
        }
        out.close();
        std::cout << Colors::BRIGHT_GREEN << "\n✅ Permainan berhasil disimpan ke 'savegame.dat'!\n" << Colors::RESET;
        Utils::pause();
    }

    bool checkSaveGame() {
        std::ifstream in("savegame.dat");
        return in.good();
    }

    void loadGame() {
        std::ifstream in("savegame.dat");
        if (!in) {
            std::cout << Colors::RED << "File savegame.dat tidak dapat dibaca!\n" << Colors::RESET;
            createCharacter();
            return;
        }
        std::string hName, clsName;
        int lvl, expVal, hpVal, maxHpVal, atkVal, defVal, gVal, dVal, locIdx, wAtk, aDef;
        std::getline(in, hName);
        std::getline(in, clsName);
        in >> lvl >> expVal >> hpVal >> maxHpVal >> atkVal >> defVal >> gVal >> dVal >> locIdx >> wAtk >> aDef;
        in.ignore();
        std::string wName, aName;
        std::getline(in, wName);
        std::getline(in, aName);

        player_class_name = clsName;
        if (clsName == "Knight") player = std::make_unique<Knight>(hName, hpVal, maxHpVal, atkVal, defVal);
        else if (clsName == "Mage") player = std::make_unique<Mage>(hName, hpVal, maxHpVal, atkVal, defVal);
        else if (clsName == "Archer") player = std::make_unique<Archer>(hName, hpVal, maxHpVal, atkVal, defVal);
        else if (clsName == "Berserker") player = std::make_unique<Berserker>(hName, hpVal, maxHpVal, atkVal, defVal);
        else if (clsName == "Hunter") player = std::make_unique<Hunter>(hName, hpVal, maxHpVal, atkVal, defVal);
        else if (clsName == "Support") player = std::make_unique<Support>(hName, hpVal, maxHpVal, atkVal, defVal);
        else if (clsName == "Summoner") player = std::make_unique<Summoner>(hName, hpVal, maxHpVal, atkVal, defVal);
        else player = std::make_unique<Knight>(hName, hpVal, maxHpVal, atkVal, defVal);

        player->setLevel(lvl);
        player->setExp(expVal);
        gold = gVal;
        day = dVal;
        current_location_idx = locIdx;
        equipped_weapon_atk = wAtk;
        equipped_armor_def = aDef;
        equipped_weapon_name = wName;
        equipped_armor_name = aName;

        int itmSize = 0;
        in >> itmSize;
        in.ignore();
        for (int i = 0; i < itmSize; ++i) {
            std::string iName, iDesc;
            int cat, val, atk, def, hp, qty;
            std::getline(in, iName);
            in >> cat >> val >> atk >> def >> hp >> qty;
            in.ignore();
            std::getline(in, iDesc);
            inventory.addItem(Item(iName, (ItemCategory)cat, val, atk, def, hp, qty, iDesc));
        }
        in.close();
        std::cout << Colors::BRIGHT_GREEN << "\n✅ Permainan berhasil dimuat! Selamat kembali, " << player->getNama() << "!\n" << Colors::RESET;
        Utils::pause();
    }

    void gameOverScreen() {
        Utils::clearScreen();
        std::cout << Colors::BRIGHT_RED << Colors::BOLD;
        std::cout << R"(
    ██████╗  █████╗ ███╗   ███╗███████╗     ██████╗ ██╗   ██╗███████╗██████╗ 
    ██╔════╝ ██╔══██╗████╗ ████║██╔════╝    ██╔═══██╗██║   ██║██╔════╝██╔══██╗
    ██║  ███╗███████║██╔████╔██║█████╗      ██║   ██║██║   ██║█████╗  ██████╔╝
    ██║   ██║██╔══██║██║╚██╔╝██║██╔══╝      ██║   ██║╚██╗ ██╔╝██╔══╝  ██╔══██╗
    ╚██████╔╝██║  ██║██║ ╚═╝ ██║███████╗    ╚██████╔╝ ╚████╔╝ ███████╗██║  ██║
     ╚═════╝ ╚═╝  ╚═╝╚═╝     ╚═╝╚══════╝     ╚═════╝   ╚═══╝  ╚══════╝╚═╝  ╚═╝
        )" << "\n" << Colors::RESET;
        std::cout << Colors::WHITE << "  Pahlawan " << player->getNama() << " telah gugur setelah bertahan selama " << day << " hari.\n";
        std::cout << "  Level Akhir: " << player->getLevel() << " | Emas Terkumpul: " << gold << "g\n\n";
        Utils::pause();
    }
};

int main() {
    try {
        Game game;
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "Terjadi kesalahan sistem: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
