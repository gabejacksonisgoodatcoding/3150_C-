// Usage: ./CountWords  <filename>
// Read a file as given as the first parameter, count the number of spaces in the file and output it
// If no file or bad file is provided, just quit

#include <iostream>
#include <fstream>
using namespace std;

int CountWords(char const *fileInput){
    // Your code goes here	

    // open file
    ifstream f(fileInput);
    int numSpaces = 0;
    string s;
    if (f.is_open()){
        while(getline(f, s)){
            for(int i=0; i<s.size(); i++){
                if(s[i] == ' '){
                    numSpaces++;
                }
            }
        }
        f.close();
    }

    
    // your code here

    // note: when you read from file, if you reach the end of the file, f.eof() will be true
    return numSpaces;

}