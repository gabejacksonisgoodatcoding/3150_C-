#include <iostream>
using namespace std;

// complete the definition of the sorting function ...


bool MyCompare(int i1, int i2){
  return i1 < i2;
}

void ECSortFP(int *listNumbers, int size, bool(*compare)(int, int))
{
  // your code here
  int temp;

  for(int i = 0; i < size; i++){
    for(int j = 0; j < size; j++){
      if(compare(listNumbers[i], listNumbers[j])){
        temp = listNumbers[i];
        listNumbers[i] = listNumbers[j];
        listNumbers[j] = temp;
      }
    }
  }
}

int main()
{
  int arr[] = {1,3,2,4};
  ECSortFP(arr, 4, MyCompare);

  // print it out
  for(int i=0; i<4; ++i)
  {
    cout << arr[i] << " ";
  }
  cout << endl;
}

