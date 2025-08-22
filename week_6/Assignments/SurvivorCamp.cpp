#include "SurvivorCamp.h"
#include "Survivor.h"
#include <iostream>
using namespace std;


SurvivorCamp::SurvivorCamp(Combatant* survivor): survivor(survivor){}

SurvivorCamp::~SurvivorCamp() { 
    delete survivor;
}

void SurvivorCamp::AddMutant(Combatant* mutant){
    mutants.push_back(mutant);
}

void SurvivorCamp::SimulateTurn(){  

    if(!mutants[0]->IsDead()){
        survivor->TakeTurn(mutants[0]);
    }

    if(!mutants.empty()){
        if(mutants[0]->IsDead()){
            cout << mutants[0]->GetID() << " has been defeated. ";
            delete mutants[0];
            mutants.erase(mutants.begin());
        }else{
            mutants[0]->TakeTurn(survivor);
        }
    }
    turn++;
}

int SurvivorCamp::SimulateCamp(){   
    
    //Checks if survivor is dead or if there are no more mutants and simulates a turn
    int turns = 0;
    while(!survivor->IsDead() && !mutants.empty()){
        SimulateTurn();
        turns++;
    }
    return turns;
}

