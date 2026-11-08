#include "HeroRoster.h"
#include "entities/Archer.h"
#include "entities/Berserker.h"
#include "entities/Hunter.h"
#include "entities/Knight.h"
#include "entities/Mage.h"
#include "entities/Summoner.h"
#include "entities/Support.h"
#include <iostream>

using namespace std;

namespace { // Archer
    constexpr int ARCHER_ARROWS = 10;
    constexpr int ARCHER_MAX_ARROWS = 10;
    constexpr int ARCHER_MANA = 50;
    constexpr int ARCHER_MAX_MANA = 50;
}
namespace { // Berserker
    constexpr int BERSERKER_RAGE = 0;
    constexpr int BERSERKER_MAX_RAGE = 300;
}
namespace { // Hunter
    constexpr int HUNTER_ENERGY = 40;
    constexpr int HUNTER_MAX_ENERGY = 40;
}
namespace { // Knight
    constexpr int KNIGHT_FAITH = 60;
    constexpr int KNIGHT_MAX_FAITH = 60;
}
namespace { // Mage
    constexpr int MAGE_MANA = 50;
    constexpr int MAGE_MAX_MANA = 50;
}
namespace { // Summoner
    constexpr int SUMMONER_SOUL = 3;
    constexpr int SUMMONER_MAX_SOUL = 3;
    constexpr int SUMMON_COUNT = 3;
}
namespace { // Support
    constexpr int SUPPORT_MANA = 50;
    constexpr int SUPPORT_MAX_MANA = 50;
    constexpr int SUPPORT_FAITH = 50;
    constexpr int SUPPORT_MAX_FAITH = 50;
}
Entity* HeroRoster::createHero(int hero_index, const string& custom_name) {
    if (hero_index < 0 || hero_index >= HERO_COUNT) {
        return nullptr;
    }

    const auto& spec = HERO_SPECS[hero_index];
    string hero_name = custom_name.empty() ? spec.name : custom_name;

    // Existing heroes with specific constructors
    if (hero_index == 0) {  // Archer
        return new Archer(
            hero_name, 
            spec.hp, spec.max_hp, spec.attack, spec.defense,
            ARCHER_ARROWS, ARCHER_MAX_ARROWS, ARCHER_MANA, ARCHER_MAX_MANA);
    }
    if (hero_index == 1) {  // Berserker
        return new Berserker(
            hero_name, 
            spec.hp, spec.max_hp, spec.attack,
            BERSERKER_RAGE, BERSERKER_MAX_RAGE);
    }
    if (hero_index == 2) {  // Hunter
        return new Hunter(
            hero_name,
            spec.hp, spec.max_hp, spec.attack, spec.defense,
            HUNTER_ENERGY, HUNTER_MAX_ENERGY);
    }
    if (hero_index == 3) {  // Knight
        return new Knight(
            hero_name,
            spec.hp, spec.max_hp, spec.attack, spec.defense,
            KNIGHT_FAITH, KNIGHT_MAX_FAITH);
    }
    if (hero_index == 4) {  // Mage
        return new Mage(
            hero_name,
            spec.hp, spec.max_hp, spec.attack, spec.defense,
            MAGE_MANA, MAGE_MAX_MANA);
    }
    if (hero_index == 5) {  // Summoner
        return new Summoner(
            hero_name,
            spec.hp, spec.max_hp, spec.attack, spec.defense,
            SUMMONER_SOUL, SUMMONER_MAX_SOUL, SUMMON_COUNT);
    }
    if (hero_index == 6) {  // Support
        return new Support(
            hero_name, 
            spec.hp, spec.max_hp, spec.attack, spec.defense,
            SUPPORT_MANA, SUPPORT_MAX_MANA, SUPPORT_FAITH, SUPPORT_MAX_FAITH);
    }

    cout << "Hero " << hero_name << " belum tersedia.\n";
    return nullptr;
}

void HeroRoster::listAvailableHeroes() {
    cout << "\n=== Available Heroes ===\n";
    for (int i = 0; i < HERO_COUNT; i++) {
        cout << i << ". " << HERO_SPECS[i].name 
             << " (HP: " << HERO_SPECS[i].max_hp 
             << ", ATK: " << HERO_SPECS[i].attack
             << ", DEF: " << HERO_SPECS[i].defense
             << ", Resource: " << HERO_SPECS[i].primary_resource << ")\n";
    }
}
