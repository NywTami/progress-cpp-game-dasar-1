#ifndef SUPPORT_H
#define SUPPORT_H

#include "Entity.h"

class Support : public Entity {
private:
    int mana;
    int max_mana;
    int faith;
    int max_faith;

public:
    Support(string n, int h, int MaxHP, int atk, int def, int m, int maxMana, int f, int maxFaith)
        : Entity(n, h, MaxHP, atk, def), mana(m), max_mana(maxMana), faith(f), max_faith(maxFaith) {}

    int getMana() const override { return mana; }
    int getMaxMana() const { return max_mana; }

    void serang(Entity* target) override; 
    void basicAttack(Entity* target); //1
    void heal(Entity* target); //2
    void massHeal(Entity* p1, Entity* p2, Entity* p3); //3
    void buffDefense(Entity* target); //4
    void buffAttackPower(Entity* target); //5
    void regenMana(int amount); //6
};

#endif
