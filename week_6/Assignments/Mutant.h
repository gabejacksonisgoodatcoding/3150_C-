#ifndef MUTANT_H
#define MUTANT_H

#include "Combatant.h"
#include <vector>
#include <string>
#include "SurvivorCamp.h"
#include "Survivor.h"

// Base mutant class.
class Mutant : public Combatant {
public:
    Mutant(const std::string &id, int health, int damage);
    Mutant(const std::string &id);
    virtual ~Mutant() {}

    bool IsDead() const override;

    int GetHealth() const;
    int GetDamage() const;
    
protected:
    void setHealth(int newHealth);
    void setDamage(int newDamage);
    
    int health;
    int damage;
};

// --- Derived Mutant Types ---

// Zombie: basic mutant that attacks every turn.
class Zombie : public Mutant {
public:
    Zombie(const std::string &id, int health, int damage);
    void TakeTurn(Combatant* target) override;
    void ReceiveAttack(int damage) override;
};

class Replicator : public Zombie {
public:
    Replicator(const std::string &id, int health, int damage, SurvivorCamp* camp);
    void TakeTurn(Combatant* target) override;
    bool Replicate = true;
    Replicator(const Replicator& OldReplicator);
    int CloneCount =0;
    int TurnCount = 0;

protected:
    SurvivorCamp* camp;

};

class Spitter : public Zombie {
public:
    Spitter (const std::string &id, int health, int damage);
    void TakeTurn(Combatant* target) override;
    int TurnCount = 0;
    bool DoPoison = true;
};

class MutantPack : public Mutant{
public:
    MutantPack(const std::string &id);
    bool IsDead() const override;
    void AddMutant(Combatant* mutant);
    void TakeTurn(Combatant* target) override;
    void ReceiveAttack(int damage) override;
    std::vector<Combatant*> pack;
};





#endif