#ifndef SUMMONER_H
#define SUMMONER_H

#include "Entity.h"

class Summoner : public Entity {
private:
    int soul;
    int max_soul;
    int summon_count;      // Active summons

public:
    Summoner(string n, int h, int MaxHP, int atk, int def, int s, int max_soul, int sc)
        : Entity(n, h, MaxHP, atk, def), soul(s), max_soul(max_soul), summon_count(sc) {}

    int getSoul() const { return soul; }
    int getMaxSoul() const { return max_soul; }
    int getSummonCount() const { return summon_count; }

    void serang(Entity* target) override;
    void basicAttack(Entity* target);
    
    // Summoner Skills
    void summonAlly(Entity* target);        // Cost: 30 mana, summon pet to assist
    void arcaneBurst(Entity* target);       // Cost: 25 mana, magical AoE damage
    void manaShield();                      // Cost: 15 mana, temporary damage reduction
    void regenMana(int amount);
};

#endif
