//
//  ECSimTask3.h
//  
//
//  Flexible task classes, with the following attribues
//  that you can choose any subsets:
//  (i) consequitive: if asked to wait while it wants to run before finish, terminates before completing all the planned time
//  (ii) delayable (can be delayed; e.g. [1,3] can become [4,5] (delayed by 3 time ticks)
//  (iii) deadline to start (must start by certain time)
//  (iv) deadline to finish (must end by some time)
//  (v) periodic: this task runs restarts after it finishes its current iteration
//  (vi) can contain sub-tasks: if any subtask aborts, this task is finished; otherwise it finishes when all subtasks finishes.

#ifndef ECSimTask3_h
#define ECSimTask3_h

#include <vector>
#include <string>
#include <iostream>
using namespace std;

//***********************************************************
// Generic simulation task
//***********************************************************

class ECSimTask
{
public:
    virtual ~ECSimTask() {}
    
    // Get the task id
    virtual std::string GetId() const = 0;
    
    // Is task ready to run at certain time? tick: the current clock time (in simulation unit)
    virtual bool IsReadyToRun(int tick) const = 0;
    
    // Is task complete at certain time? If so, scheduler may remove it from the list. tick the current clock time (in simulation unit)
    virtual bool IsFinished(int tick) const = 0;
    
    // Is task early abort? There can be various reasons for abort: e.g., missed deadline
    virtual bool IsAborted(int tick) const = 0;
    
    // Run the task for some duration (usually 1, but can be more) starting from time tick
    virtual void Run(int tick, int duration) = 0;
    
    // Wait for some duration (usually 1, but can be more), starting from time tick
    virtual void Wait(int tick, int duration) = 0;
    
    // How much total time does the task has to wait to get its turn so far?
    virtual int GetTotWaitTime() const = 0;
    
    // Get total run-time (so far)
    virtual int GetTotRunTime() const = 0;
};


//***********************************************************
// Basic task: you shouldn't need to change this class!
//***********************************************************

//***********************************************************
// Interval task: a single interval

class ECSimIntervalTask : public ECSimTask
{
public:
    ECSimIntervalTask(const std::string &tid, int tmStart, int tmEnd);
    
    // Get the task id
    virtual std::string GetId() const { return this->tid; }
    
    // Is task ready to run at certain time? tick: the current clock time (in simulation unit)
    virtual bool IsReadyToRun(int tick) const;
    
    // Is task complete at certain time? If so, scheduler may remove it from the list. tick the current clock time (in simulation unit)
    virtual bool IsFinished(int tick) const;
    
    // Is task early abort? There can be various reasons for abort: e.g., missed deadline
    virtual bool IsAborted(int tick) const { return false; }
    
    // Run the task for some duration (usually 1, but can be more) starting from time tick
    virtual void Run(int tick, int duration) { cout<<"Im running: "<<GetId()<< " tick is: " << tick<<endl; tmTotRun += duration; }
    
    // Wait for some duration (usually 1, but can be more), starting from time tick
    virtual void Wait(int tick, int duration) { cout<<"Im waiting: "<<GetId()<< " tick is: " << tick<<endl; tmTotWait += duration; }
    
    // How much total time does the task has to wait to get its turn so far?
    virtual int GetTotWaitTime() const { return tmTotWait; }
    
    // Get total run-time (so far)
    virtual int GetTotRunTime() const { return tmTotRun; }
    
private:
    std::string tid;
    int tmStart;
    int tmEnd;
    int tmTotWait;
    int tmTotRun;
};



class ECSimDecorator : public ECSimTask
{

public:
  virtual std::string GetId() const {return task->GetId();};
  virtual bool IsReadyToRun(int tick) {return task->IsReadyToRun(tick);};
  virtual bool IsFinished(int tick) const {return task->IsFinished(tick);};
  virtual bool IsAborted(int tick) const {return task->IsAborted(tick);};
  virtual void Run(int tick, int duration) {return task->Run(tick, duration);};
  virtual void Wait(int tick, int duration) {return task->Wait(tick, duration);};
  virtual int GetTotWaitTime() const {return task->GetTotWaitTime();};
  virtual int GetTotRunTime() const {return task->GetTotRunTime();};


  ECSimDecorator(ECSimTask *pTask);
  ECSimTask* task;
};


//***********************************************************
// Consecutive task: a task that can early abort
// This class modifies the passed-in task to have the consecutive property


class ECSimConsecutiveTask: public ECSimDecorator 
{
public:
  ECSimConsecutiveTask(ECSimTask *pTask);


  void Wait(int tick, int duration) override;
  void Run(int tick, int duration) override;
  bool IsReadyToRun(int tick) const override;
  bool IsAborted(int tick) const override;
private:
  bool started = false;
  bool interupted = false;
    
};

//***********************************************************
// Periodic task: a task that can early abort
// This class modifies the passed-in task to have the early abort property

class ECSimPeriodicTask: public ECSimDecorator
{
public:
  ECSimPeriodicTask(ECSimTask *pTask, int lenSleep);

  void Wait(int tick, int duration) override;
  void Run(int tick, int duration) override;
  bool IsReadyToRun(int tick) const override;
  bool IsAborted(int tick) const override;
  bool IsFinished(int tick) const override;
  void CalculateIntervals();


private:
  vector<pair<int, int>> StartEndTimes;
  int endTick = 0;
  bool firstPeriod = true;
  bool firstStart = true;
  int startTick = 0;
  int sleepLen;
  int nextStart = 0;
  int runLen = 0;


};

//***********************************************************
// Task with a deadline to start: a task that must start by some time; otherwise terminate
// This class modifies the passed-in task to have a deadline to start 

class ECSimStartDeadlineTask: public ECSimDecorator
{
public:
  ECSimStartDeadlineTask(ECSimTask *pTask, int tmStartDeadline);

  // your code here

  bool IsReadyToRun(int tick) const override;
  bool IsAborted(int tick) const override;
  void Run(int tick, int duration ) override;

private:
  int deadline;
  bool hasStarted = false;
};

//***********************************************************
// Task must end by some fixed time click: this is useful e.g. when a task is periodic
// This class modifies the passed-in task to have a deadline to end 

class ECSimEndDeadlineTask: public ECSimDecorator
{
public:
  ECSimEndDeadlineTask(ECSimTask *pTask, int tmEndDeadline);


  // your code here
  bool IsReadyToRun(int tick) const override;
  bool IsAborted(int tick) const override;
private:
  int deadline;

    
};

//***********************************************************
// Composite task: contain multiple sub-tasks

class ECSimCompositeTask : public ECSimTask
{
public:
  ECSimCompositeTask(const std::string &tidIn);
    
  virtual std::string GetId() const override;
    
  // Add subtask
  void AddSubtask(ECSimTask *pt);

  bool IsReadyToRun(int tick) const override;
  virtual bool IsFinished(int tick) const override;
  
  virtual bool IsAborted(int tick) const override;
  virtual void Run(int tick, int duration)override;
  
  virtual void Wait(int tick, int duration)override;
  
  virtual int GetTotWaitTime()const override;
  virtual int GetTotRunTime()const override;

private:

  vector<ECSimTask*> Tasks;
  string ID;

  // your code ehre
    
};

#endif /* ECSimTask3_h */
