//
//  ECSimTask2.cpp
//  
//
//

#include "ECSimTask2.h"
#include <iostream>

//Multi Intervals Task setup
ECMultiIntervalsTask::ECMultiIntervalsTask(const std::string &tid) : ECSimTask(tid) {}

void ECMultiIntervalsTask::AddInterval(int a, int b){
    tmStart.push_back(a);
    tmEnd.push_back(b);
};


bool ECMultiIntervalsTask::IsReadyToRun(int tick) const
{

    for(int i = 0; i < tmStart.size(); i++){
        if(tick >= tmStart[i] && tick <=tmEnd[i]){
            return true;
        }
    }
    return false;

}

bool ECMultiIntervalsTask::IsFinished(int tick) const{

    for (int end : tmEnd) {
        if (tick <= end) {
            return false;
        }
    }
    return true; 
}

ECHardIntervalTask::ECHardIntervalTask(const std::string &tid, int tmStart, int tmEnd) : ECSimTask(tid), tmStart(tmStart), tmEnd(tmEnd){}


bool ECHardIntervalTask::IsReadyToRun(int tick) const{
    //cout << this->GetId() << " tmStart = " << tmStart << " tmEnd = " << tmEnd<<endl;
    return (tick == tmStart && !started) || (started && tick <= tmEnd);
}

bool ECHardIntervalTask::IsFinished(int tick) const{

    if (!started) {
        return tick > tmStart;
    }

    return tick > tmEnd;
}

void ECHardIntervalTask::Run(int tick, int duration){
    ECSimTask::Run(tick, duration);
    cout << GetId() << " total run time: " << GetTotRunTime()<<endl;
    started = true;
}

void ECHardIntervalTask::Wait(int tick, int duration){
    ECSimTask::Wait(tick, duration);
    cout << GetId() << " total wait time: " << GetTotRunTime()<<endl;

}



ECConsecutiveIntervalTask::ECConsecutiveIntervalTask(const std::string &tid, int tmStart, int tmEnd) : ECSimTask(tid), tmStart(tmStart), tmEnd(tmEnd){}

void ECConsecutiveIntervalTask::Run(int tick, int duration){
    started = true;
    ECSimTask::Run(tick, duration);
}

bool ECConsecutiveIntervalTask::IsReadyToRun(int tick) const{
    return !interupted && tick >= tmStart && tick <= tmEnd;
}

bool ECConsecutiveIntervalTask::IsFinished(int tick) const{
    return interupted || tick > tmEnd;
}

void ECConsecutiveIntervalTask::Wait(int tick, int duration){
    if (started) {
        interupted = true;
    }
    ECSimTask::Wait(tick, duration);
}

ECPeriodicTask::ECPeriodicTask(const std::string &tid, int tmStart, int runLen, int sleepLen) : ECSimTask(tid), tmStart(tmStart), runLen(runLen), sleepLen(sleepLen), nextStart(tmStart){}

bool ECPeriodicTask::IsFinished(int tick) const{
    return false;
}

bool ECPeriodicTask::IsReadyToRun(int tick) const {
    return tick >= nextStart && tick < nextStart + runLen;
}

void ECPeriodicTask::Run(int tick, int duration) {
    ECSimTask::Run(tick, duration);
    if(tick >= nextStart + runLen - 1){
        nextStart = nextStart + runLen + sleepLen;
        cout<<this->GetId()<< " is running, nextStart is "<<nextStart<<endl;

    }

}

void ECPeriodicTask::Wait(int tick, int duration){
    ECSimTask::Wait(tick, duration);
    if(tick >= nextStart + runLen - 1){
        nextStart = nextStart + runLen + sleepLen;
        cout<<this->GetId() << " is waiting, nextStart is "<<nextStart<<endl;

    }
}





