#include <string>
#include <iostream>

// ensure x is trimed to contain its prefix of length of 
// no more than five after the function call
using namespace std;
void TrimString(string &x)
{
  string res;
  for(unsigned int i=0; i<5 && i<x.size(); ++i)
  {
    res += x[i];
  }
  x = res;
}

int main(){
  string mystring = "Hello World";

  TrimString(mystring);

  cout<< mystring <<endl;

}
