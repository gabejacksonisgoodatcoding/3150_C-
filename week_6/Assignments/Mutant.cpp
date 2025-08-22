#include "Mutant.h"
#include "SurvivorCamp.h" // Needed for Replicator.
#include "Survivor.h"   // Needed for Spitter
#include <iostream>
using namespace std;

// ----- Mutant Base Implementation -----

Mutant::Mutant(const std::string &id, int health, int damage)
    : Combatant(id), health(health), damage(damage) {}


Mutant::Mutant(const std::string &id) : Combatant(id) {}

bool Mutant::IsDead() const {
    return health <= 0;
}

int Mutant::GetHealth() const {
    return health;
}

int Mutant::GetDamage() const {
    return damage;
}

void Mutant::setHealth(int newHealth) {
    health = newHealth;
}

void Mutant::setDamage(int newDamage) {
    damage = newDamage;
}

// ----- Zombie Implementation -----

Zombie::Zombie(const std::string &id, int health, int damage)
    : Mutant(id, health, damage) {}

void Zombie::TakeTurn(Combatant* target) {
    cout << GetID() << " attacks " << target->GetID() << ". ";
    target->ReceiveAttack(damage);
}

void Zombie::ReceiveAttack(int dmg) {
    setHealth(health - dmg);
    cout << GetID() << " takes " << dmg << " damage. Health = " << GetHealth() << endl;
}

Replicator::Replicator(const std::string &id, int health, int damage, SurvivorCamp* camp)
    : Zombie(id, health, damage), camp(camp) {

}


Replicator::Replicator(const Replicator& OldReplicator)
    : Zombie(OldReplicator.GetID() + "_clone" + std::to_string(OldReplicator.CloneCount), 
    OldReplicator.GetHealth(), OldReplicator.GetDamage()), camp(OldReplicator.camp) {}


void Replicator::TakeTurn(Combatant* target){

    if(TurnCount > 0 && TurnCount % 2 == 0){
        Replicate = true;
    }
    if(Replicate && !this->IsDead()){
        Replicate = false;
        CloneCount++;
        Replicator* newReplicator = new Replicator(*this);

        camp->AddMutant(newReplicator);
        cout << GetID() << " replicates into " << newReplicator->GetID() << ". ";
    }
    TurnCount++;
    cout << GetID() << " attacks " << target->GetID() << ". ";
    target->ReceiveAttack(damage);
}

Spitter::Spitter(const std::string &id, int health, int damage)
    : Zombie(id, health, damage) {}



void Spitter::TakeTurn(Combatant* target){

    TurnCount++;

    if (TurnCount % 2 == 1) {
        DoPoison = true;
    } else {
        DoPoison = false;
    }
    if(DoPoison){
        Survivor* survivorTarget = dynamic_cast<Survivor*>(target);
        cout << GetID() << " poisons " << target->GetID() << ". " << endl;
        survivorTarget->ApplyPoison();
        DoPoison = false;
    }else{
        cout << GetID() << " attacks " << target->GetID() << ". ";
        target->ReceiveAttack(damage);
    }

}
MutantPack::MutantPack(const std::string &id) : Mutant(id) {}


void MutantPack::AddMutant(Combatant* mutant){
    pack.push_back(mutant);
}

bool MutantPack::IsDead() const{
    return pack.empty();
}

void MutantPack::TakeTurn(Combatant* target){
    for(Combatant* mutant: pack){
        mutant->TakeTurn(target);
    }
}

void MutantPack::ReceiveAttack(int damage){
    pack[0]->ReceiveAttack(damage);
    if(pack[0]->IsDead()){
        delete *pack.begin();
        pack.erase(pack.begin());

    }
}







