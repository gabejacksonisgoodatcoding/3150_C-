// Given a string, find the 3 most frequent letters; if there is a tie, choose alphabetically smallest
// for example, for "I have bad dreams that have bad feelings", return "[(a, 6)(e, 5)(d, 3)]"
#include <cctype>
#include <string>
#include <vector>
#include <map>
#include <iostream>
using namespace std;

void ECMostFrequentLetters( const string &Str, vector<pair<char, int>> &letters ) {
    
    map <char, int> myMap;

    for(char c: Str){
        if(isalpha(c)){
            myMap[tolower(c)]++;
        }
    }

    int mostFreq = 0;
    char myChar = '\0';
    while(letters.size() != 3){
        mostFreq = 0;
        for(auto itr = myMap.begin(); itr != myMap.end(); ++itr){
            if(itr->second > mostFreq || (itr->second == mostFreq && itr->first < myChar)){
                mostFreq = itr->second;
                myChar = itr->first;
            }
        }
        letters.push_back({myChar, mostFreq});
        myMap.erase(myChar);
    }
}
