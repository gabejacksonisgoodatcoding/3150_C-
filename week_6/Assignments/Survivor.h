#ifndef SURVIVOR_H
#define SURVIVOR_H

#include "Combatant.h"

// Base survivor class.
class Survivor : public Combatant {
public:
    Survivor(const std::string &id, int health, int damage);
    virtual ~Survivor() {}

    bool IsDead() const override;

    int GetHealth() const;
    int GetDamage() const;
    void ApplyPoison();
    void ProcessPoison();
    
protected:
    void setHealth(int newHealth);
    void setDamage(int newDamage);
    
    int health;
    int damage;
    int poisonCounter;
};

// --- Derived Survivor Types ---

// Scavenger: simply attacks the target.
class Scavenger : public Survivor {
public:
    Scavenger(const std::string &id, int health, int damage);
    void TakeTurn(Combatant* target) override;
    void ReceiveAttack(int damage) override;
};


class Brawler : public Scavenger{
    public:
        Brawler(const std::string &id, int health, int damage);
        void TakeTurn(Combatant* target) override;

};

class Acrobat : public Scavenger{
    public:
        Acrobat(const std::string &id, int health, int damage);
        void TakeTurn(Combatant* target) override;
        void ReceiveAttack(int damage) override;
        int Dodge = 1; 
        int TurnCount = 0;
};

class Medic : public Scavenger{
    public:
        Medic(const std::string &id, int health, int damage);
        void TakeTurn(Combatant* target) override;
        int TurnCount = 0;
        bool Heal = true;
};




#endif
