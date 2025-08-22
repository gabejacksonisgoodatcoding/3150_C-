// Enumerate all subsets of a vector of characters which may contain duplicates
// First, a function for counting the number of subsets
// return the number of subsets (without duplicates) of the vector of chars
#include <vector>
#include <map>
#include <iostream>
#include <algorithm>
using namespace std;

// (1): counting the number of subsets
int ECSubsetEnumCount(const vector<char> &vecChars ) {
  // return the number of subsets (without duplicates) of the vector of chars
  // for example, for [a, b, b], return 6: (), (a), (b), (a,b), (b,b), (a,b,b) 
  // Approach: first store in a map to count the number of occurance of each char
  // The number of subsets is equal to the product of (1+occur number of each char)
  map<char, int> myMap;
  for(char c: vecChars){
    myMap[c]++;
  }

  int count = 1;
  for(auto i: myMap){
    count *= (1 + i.second); 
  }
  return count;
}

// (2): enumerating the subsets, and store the found subsets in setSubsets
// Note: the found subsets can be of any order (but cannot contain duplicates)
// Also note: you should try to make your code as efficient as you can (avoid excessive data copying)
void ECSubsetEnum(const vector<char> &vecChars, vector<vector<char> > &listSubsets ) {
  
  vector<char> myVecChars = vecChars;

  sort(myVecChars.begin(), myVecChars.end());
  listSubsets.emplace_back();


  vector<char> tempVec;
  int counter = 0;
  for(int i = 0; i < myVecChars.size(); i++) {    
    tempVec.push_back(myVecChars[i]);

    int currentSize = listSubsets.size();
    for(int j = 0; j < currentSize; j++){
      vector<char> newSubset = listSubsets[j];  
      newSubset.push_back(myVecChars[i]);

      sort(newSubset.begin(), newSubset.end());


      if (find(listSubsets.begin(), listSubsets.end(), newSubset) == listSubsets.end()) {
          listSubsets.push_back(newSubset);
      }
    }
  }
}


// int main(){

// const vector<char> myVec = {'a', 'b', 'c', 'b'};


// cout <<ECSubsetEnumCount(myVec) << endl;

// vector<vector<char>> myListSubset;

// ECSubsetEnum(myVec, myListSubset);

// for (size_t i = 0; i < myListSubset.size(); ++i) {
//     std::cout << "Vector " << i << ": ";

//     if (myListSubset[i].empty()) {
//         std::cout << "(empty)";
//     } else {
//         for (char c : myListSubset[i]) {
//             std::cout << c << " ";
//         }
//     }
//     std::cout << std::endl;
// }

// }

