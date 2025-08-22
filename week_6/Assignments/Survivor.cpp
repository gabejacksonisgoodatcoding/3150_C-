#include "Survivor.h"
#include <iostream>
using namespace std;

// ----- Survivor Base Implementation -----

Survivor::Survivor(const std::string &id, int health, int damage)
    : Combatant(id), health(health), damage(damage), poisonCounter(0) {}

bool Survivor::IsDead() const {
    return health <= 0;
}

int Survivor::GetHealth() const {
    return health;
}

int Survivor::GetDamage() const {
    return damage;
}

void Survivor::setHealth(int newHealth) {
    health = newHealth;
}

void Survivor::setDamage(int newDamage) {
    damage = newDamage;
}

void Survivor::ApplyPoison() {
    // If not already poisoned, set poison duration to 2 turns.
    if (poisonCounter == 0) {
        poisonCounter = 2;
    }
}



void Survivor::ProcessPoison() {
    // At the start of each turn, if poisoned, apply 2 damage and decrement the counter.
    if (poisonCounter > 0) {
        setHealth(health - 2);
        std::cout << GetID() << " takes 2 poison damage. ";
        poisonCounter--;
        if (poisonCounter == 0) {
            std::cout << GetID() << " is no longer poisoned. ";
        }
    }
}


// ----- Scavenger Implementation -----

Scavenger::Scavenger(const std::string &id, int health, int damage)
    : Survivor(id, health, damage) {}

void Scavenger::TakeTurn(Combatant* target) {
    ProcessPoison();
    cout << GetID() << " attacks " << target->GetID() << ". ";
    target->ReceiveAttack(damage);
}

void Scavenger::ReceiveAttack(int dmg) {
    setHealth(health - dmg);
    cout << GetID() << " receives " << dmg << " damage. Health = " << GetHealth() << endl;
}


//Brawler
Brawler::Brawler(const std::string &id, int health, int damage)
    : Scavenger(id, health, damage) {}

void Brawler::TakeTurn(Combatant* target){
    ProcessPoison();
    cout << GetID() << " attacks " << target->GetID() << ". ";
    target->ReceiveAttack(damage);
    if(target->IsDead()){
        setDamage(GetDamage() + 2);
    }

}



//Acrobat
Acrobat::Acrobat(const std::string &id, int health, int damage)
    : Scavenger(id, health, damage) {}

void Acrobat::ReceiveAttack(int damage){
    if(Dodge <= 0){
        setHealth(health - damage);
        cout << GetID() << " receives " << damage << " damage. Health = " << GetHealth() << endl;
    }else{
        Dodge--;
        cout << GetID() << " Dodges " << damage << " damage. Health = " << GetHealth() << endl;
    }


}
void Acrobat::TakeTurn(Combatant* target){
    ProcessPoison();
    if (TurnCount > 0 && TurnCount % 4 == 0) {
        Dodge++;
    }
    TurnCount++;
    cout << GetID() << " attacks " << target->GetID() << ". ";
    target->ReceiveAttack(damage);

}

//Medic 
Medic::Medic(const std::string &id, int health, int damage)
    : Scavenger(id, health, damage) {}

void Medic::TakeTurn(Combatant* target){


    if(TurnCount > 0 && TurnCount % 3 == 0){
        Heal=true;
    }
    if(Heal){
        if(poisonCounter > 0){
            cout << GetID() << " Recovers from being poisoned" << endl;
            poisonCounter = 0;
        }
        setHealth(GetHealth() + 5);
        cout << GetID() << " Heals for 5, their health is now " << GetHealth() << endl;
        Heal = false;
    }
    TurnCount++;
    ProcessPoison();
    cout << GetID() << " attacks " << target->GetID() << ". ";
    target->ReceiveAttack(damage);
}






