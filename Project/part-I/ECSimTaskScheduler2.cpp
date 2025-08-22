//
//  ECSimTaskScheduler2.cpp
//  
//
//

#include <vector>
#include <iostream>
#include <climits>
using namespace std;

#include "ECSimTaskScheduler2.h"
#include "ECSimTask.h"


ECSimLWTFTaskScheduler::ECSimLWTFTaskScheduler(){}

ECSimTask* ECSimLWTFTaskScheduler::ChooseTaskToSchedule(const std::vector<ECSimTask *> &listReadyTasks) const{
    int longest= -1;

    ECSimTask* myPointer = nullptr;

    for(auto i: listReadyTasks){
        if(i->GetTotWaitTime() > longest){
            longest = i->GetTotWaitTime();
            myPointer = i;
        }
    }
    return myPointer;
}

ECSimPriorityScheduler::ECSimPriorityScheduler(){}

ECSimTask* ECSimPriorityScheduler::ChooseTaskToSchedule(const std::vector<ECSimTask *> &listReadyTasks) const{

    int lowest_p = INT_MAX;
    ECSimTask* bestTask = nullptr;

    for (auto i : listReadyTasks) {
        if (i->GetPriority() < lowest_p) {
            lowest_p = i->GetPriority();
            bestTask = i;
        }
    }
    return bestTask;

}

ECSimRoundRobinTaskScheduler::ECSimRoundRobinTaskScheduler(){}

void ECSimRoundRobinTaskScheduler::AddTask(ECSimTask *pTask){
    run_occurances.insert({pTask, 0});
    ECSimTaskScheduler::AddTask(pTask);
}

ECSimTask* ECSimRoundRobinTaskScheduler::ChooseTaskToSchedule(const std::vector<ECSimTask *> &listReadyTasks) const{
    int lowest_occurance = INT_MAX;
    ECSimTask* bestTask = nullptr;

    for(auto i: listReadyTasks){
        if (run_occurances[i] < lowest_occurance){
            lowest_occurance = run_occurances[i];
            bestTask = i;
        }
    }
    if(bestTask != nullptr){
        run_occurances[bestTask]++;
        cout <<bestTask->GetId() << " "<< run_occurances[bestTask] <<endl;
        
    }
    return bestTask;

}



