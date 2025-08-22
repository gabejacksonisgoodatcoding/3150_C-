// implement a task scheduler based on the Singleton pattern
#include<set>

class ECScheduler
{
public:
  static ECScheduler& Instance()
{
  static ECScheduler inst;
  return inst;
}
  void StartTask(int id){
    tasks.insert(id);
  }
  void StopTask(int id){
    tasks.erase(id);
  }
  int GetNumRunTasks() const{
    return tasks.size();
  }
  
private:
  ECScheduler(){}
  std::set<int> tasks;
};
