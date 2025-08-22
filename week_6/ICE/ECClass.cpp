#include "ECClass.h"
#include <vector>
#include <string>
using namespace std;

// Class for class
ECClass :: ECClass()
{
}

void ECClass :: AddStudent( const ECStudent &s)
{
  listStu.push_back(s);
}

double ECClass :: GetAveMedian() const
{
  vector<double> scores;
  for(auto &student : listStu){
    scores.push_back(student.GetAve());
  }
  sort(scores.begin(), scores.end());

  int n = scores.size();

  if(n % 2 ==0){
    return (scores[n / 2-1]+ scores[n/2]) / 2.0;
  }else{
    return scores[n/2];
  }

}

std::string ECClass :: GetRankedStudentName(int n) const
{
  // your code
  
}

