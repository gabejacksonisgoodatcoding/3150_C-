//
//  ECSimTaskScheduler2.h
//  
//
//  

#ifndef ECSimTaskScheduler2_h
#define ECSimTaskScheduler2_h

#include "ECSimTaskScheduler.h"
#include <unordered_map>

// Now define your new schedulers here...

//***********************************************************
// Longest wait-time first scheduler: choose the task that has waited the longest so far; break ties by the order of requests receiving
class ECSimLWTFTaskScheduler : public ECSimTaskScheduler
{
public:
    ECSimLWTFTaskScheduler();
    // your code here    

protected:
    virtual ECSimTask *ChooseTaskToSchedule(const std::vector<ECSimTask *> &listReadyTasks) const;

};

//***********************************************************
// Priority-based scheduler. By default, each task has the same priority 0; this priorty can be set (the smaller the higher priority, as in Unix/Linux).
class ECSimPriorityScheduler : public ECSimTaskScheduler
{
public:
    ECSimPriorityScheduler();

    // your code here    
protected:
    virtual ECSimTask *ChooseTaskToSchedule(const std::vector<ECSimTask *> &listReadyTasks) const;
};

//***********************************************************
// Round-robin scheduler: the task having run the fewest in the past, get the highest priority
class ECSimRoundRobinTaskScheduler : public ECSimTaskScheduler
{
public:
    ECSimRoundRobinTaskScheduler();

    void AddTask(ECSimTask *pTask);
    
    // your code here    

protected:
    mutable unordered_map<ECSimTask*, int> run_occurances;
    virtual ECSimTask *ChooseTaskToSchedule(const std::vector<ECSimTask *> &listReadyTasks) const;
};


#endif /* ECSimTaskScheduler2_h */
