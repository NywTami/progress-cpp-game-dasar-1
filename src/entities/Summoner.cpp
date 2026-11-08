#include "Summoner.h"
#include <iostream>

using namespace std;

void Summoner::serang(Entity* target) {
    basicAttack(target);
}

void Summoner::basicAttack(Entity* target) {
    cout << "\n✨ " << nama << " menyerang " << target->getNama() << " dengan sihir dasar!\n";
    target->terimaDamage(attack_power);
}

void Summoner::summonAlly(Entity* target) {
    const int biaya_soul = 30;
    
    if (soul < biaya_soul) {
        cout << "\n⚠️ " << nama << " tidak memiliki cukup soul untuk Summon Ally! "
             << "(Soul: " << soul << "/" << max_soul << ")\n";
        return;
    }
    
    soul -= biaya_soul;
    summon_count++;
    cout << "\n🐉 " << nama << " memanggil sekutu! (Soul: " << soul << "/" << max_soul 
         << " | Summons: " << summon_count << ")\n";
    
    int damage = (int)(attack_power * 1.3);
    target->terimaDamage(damage);
}

void Summoner::arcaneBurst(Entity* target) {
    const int biaya_soul = 25;
    
    if (soul < biaya_soul) {
        cout << "\n⚠️ " << nama << " tidak memiliki cukup soul untuk Arcane Burst! "
             << "(Soul: " << soul << "/" << max_soul << ")\n";
        return;
    }
    
    soul -= biaya_soul;
    cout << "\n⚡ " << nama << " melepaskan Arcane Burst! (Soul: " << soul << "/" << max_soul << ")\n";
    
    int damage = (int)(attack_power * 1.8);
    target->terimaDamage(damage);
}

void Summoner::manaShield() {
    const int biaya_soul = 15;
    
    if (soul < biaya_soul) {
        cout << "\n⚠️ " << nama << " tidak memiliki cukup soul untuk Mana Shield! "
             << "(Soul: " << soul << "/" << max_soul << ")\n";
        return;
    }
    
    soul -= biaya_soul;
    defense += 15;
    cout << "\n🛡️ " << nama << " mengaktifkan Mana Shield! Defense +15 (Defense: " << defense 
         << " | Soul: " << soul << "/" << max_soul << ")\n";
}

void Summoner::regenMana(int amount) {
    soul += amount;
    if (soul > max_soul) {
        soul = max_soul;
    }
    cout << "\n✨ " << nama << " meregenerasi soul! (Soul: " << soul << "/" << max_soul << ")\n";
}
