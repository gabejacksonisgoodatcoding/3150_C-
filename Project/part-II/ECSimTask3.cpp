//
//  ECSimTask3.cpp
//  
//

#include "ECSimTask3.h"
#include <iostream>
using namespace std;

//***********************************************************
// Basic task
//***********************************************************

//***********************************************************
// Interval task: a single interval.
// YW: you shouldn't need to change this class!

ECSimIntervalTask :: ECSimIntervalTask(const std::string &tidIn, int tmStartIn, int tmEndIn) : tid(tidIn), tmStart(tmStartIn), tmEnd(tmEndIn), tmTotWait(0), tmTotRun(0)
{
}

// Is task ready to run at certain time? tick: the current clock time (in simulation unit)
bool ECSimIntervalTask :: IsReadyToRun(int tick) const
{
    return tick >= tmStart && tick <= tmEnd;
}

// Is task complete at certain time? If so, scheduler may remove it from the list. tick the current clock time (in simulation unit)
bool ECSimIntervalTask :: IsFinished(int tick) const
{
    return tick > tmEnd;
}

ECSimDecorator::ECSimDecorator(ECSimTask* task): task(task) {}


//***********************************************************
// Consecutive task: a task that can early abort

ECSimConsecutiveTask :: ECSimConsecutiveTask(ECSimTask *pTask) : ECSimDecorator(pTask)
{
}

void ECSimConsecutiveTask::Wait(int tick, int duration){
    if(started){
        interupted = true;
    }
    task->Wait(tick, duration);
}

void ECSimConsecutiveTask::Run(int tick, int duration){
    started = true;
    task->Run(tick, duration);
}

bool ECSimConsecutiveTask::IsReadyToRun(int tick) const{
    return !interupted && task->IsReadyToRun(tick);
}

bool ECSimConsecutiveTask::IsAborted(int tick) const{
    if(interupted){
        return true;
    }else{
        return false;
    }
}
// your code here

//***********************************************************
// Periodic task: a task that can early abort

ECSimPeriodicTask :: ECSimPeriodicTask(ECSimTask *pTask, int ls) : ECSimDecorator(pTask), sleepLen(ls) {

    CalculateIntervals();
}


bool ECSimPeriodicTask::IsReadyToRun(int tick) const{
    // if(firstPeriod){
    //     return task->IsReadyToRun(tick);
    // }
    
    for (auto interval : StartEndTimes) {
        if (tick >= interval.first && tick <= interval.second) {
            //cout<< "Im returning TRUE! TICK: "<<tick<<endl;
            return true;
        }
    }
    //cout<<"IM returing FALSE! TICK: " <<tick<<endl;
    return false;
    
}


void ECSimPeriodicTask::Run(int tick, int duration){

    task->Run(tick, duration);

    cout<<"Im running: "<<task->GetId() <<" Tick: "<<tick<<endl;

}


void ECSimPeriodicTask::Wait(int tick, int duration){

    task->Wait(tick, duration);


    cout<<"Im waiting: "<<task->GetId() <<" Tick: "<<tick<< endl;

}

void ECSimPeriodicTask::CalculateIntervals(){

    bool inRun = false;
    int startTime = 0;

    for (int i = 0; i < 50; i++) {
        if (task->IsReadyToRun(i)) {
            if(!inRun){
                startTime = i;
                inRun = true;
            }
        } else if (inRun) {
            // We were running, but now hit the end of the block
            cout<<"Start time: "<<startTime<< " End time: " << i-1<<endl;
            StartEndTimes.push_back(std::make_pair(startTime, i - 1));
            inRun = false;
        }
        // If we haven’t entered a ready block yet, just keep scanning
    }
    int patternStart = StartEndTimes.front().first;
    int patternEnd = StartEndTimes.back().second;
    int patternLen = patternEnd - patternStart + 1 + sleepLen;
    vector<pair<int, int>> result;

    for (int r = 0; r < 5; ++r) {
        int offset = r * patternLen;
        for (const auto& interval : StartEndTimes) {
            result.emplace_back(interval.first + offset, interval.second + offset);
        }


    }
    StartEndTimes = result;
    for (size_t i = 0; i < StartEndTimes.size(); ++i) {
        std::cout << "Interval " << i << ": ["
                  << StartEndTimes[i].first << ", "
                  << StartEndTimes[i].second << "]" << std::endl;
    }


}

bool ECSimPeriodicTask::IsAborted(int tick) const{
    return false;
}

bool ECSimPeriodicTask::IsFinished(int tick) const{
    return false;
}





// your code here

//***********************************************************
// Task with a deadline to start: a task that must start by some time; otherwise terminate

ECSimStartDeadlineTask :: ECSimStartDeadlineTask(ECSimTask *pTask, int tmStartDeadlineIn) : ECSimDecorator(pTask), deadline(tmStartDeadlineIn)
{
}

bool ECSimStartDeadlineTask::IsReadyToRun(int tick)const{
    return task->IsReadyToRun(tick);
}

void ECSimStartDeadlineTask::Run(int tick, int duration){
    hasStarted = true;
    task->Run(tick, duration);
}

bool ECSimStartDeadlineTask::IsAborted(int tick) const{
    return (tick > deadline && !hasStarted);
}

// your code here

//***********************************************************
// Task must end by some fixed time click: this is useful e.g. when a task is periodic

ECSimEndDeadlineTask :: ECSimEndDeadlineTask(ECSimTask *pTask, int tmEndDeadlineIn) : ECSimDecorator(pTask), deadline(tmEndDeadlineIn)
{
}


bool ECSimEndDeadlineTask::IsReadyToRun(int tick) const{
    return task->IsReadyToRun(tick);
}

bool ECSimEndDeadlineTask::IsAborted(int tick) const{
    return tick > deadline;
}


// your code here

//***********************************************************
// Composite task: contain multiple sub-tasks

ECSimCompositeTask :: ECSimCompositeTask(const std::string &tidIn) : ID(tidIn)
{
}

string ECSimCompositeTask::GetId()const{
    return ID;
}

void ECSimCompositeTask::AddSubtask(ECSimTask* task){

    Tasks.push_back(task);
}

bool ECSimCompositeTask::IsReadyToRun(int tick)const{

    for(auto i: Tasks){
        if(i->IsReadyToRun(tick)){
            //cout<< "Im returning TRUE! TICK: "<<tick<<endl;
            return true;
        }
    }
    //cout<< "Im returning False! TICK: "<<tick<<endl;
    return false;
}

bool ECSimCompositeTask::IsFinished(int tick) const{
    for(auto i: Tasks){
        if(!(i->IsFinished(tick))){
            return false;
        }
    }
    return true;
}

bool ECSimCompositeTask::IsAborted(int tick) const{
    for(auto i: Tasks){
        if (!(i->IsAborted(tick))){
            return false;
        }
    }
    return true;
}

void ECSimCompositeTask::Run(int tick, int duration){
    Tasks[0]->Run(tick, duration);
}

void ECSimCompositeTask::Wait(int tick, int duration){
    Tasks[0]->Wait(tick, duration);

}

int ECSimCompositeTask::GetTotRunTime()const{
    int total = 0;
    for(auto i: Tasks){
        total += i->GetTotRunTime();
    }
    return total;
    
}

int ECSimCompositeTask::GetTotWaitTime()const{
    int total = 0;
    for(auto i: Tasks){
        total += i->GetTotWaitTime();
    }
    return total;
}


// your code here
