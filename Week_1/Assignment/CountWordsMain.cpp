// Usage: ./CountWords  <filename>
// Read a file as given as the first parameter, count the number of spaces in the file and output it
// If no file or bad file is provided, just quit
// Only submit Countwords.cpp
#include <iostream>
#include <fstream>
#include "CountWords.cpp"
using namespace std;

int CountWords(char const *);

int main(int argc, char const *argv[]){
    // Your code goes here
    
    int spaceCount = CountWords(argv[1]);
    cout << "Number of words: " << spaceCount << endl;

   return 0;
}