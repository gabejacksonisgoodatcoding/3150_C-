//
//  ECReverseInt.cpp
//  
//
//  Created by Yufeng Wu on 11/13/19.
//  Reverse an integer. Assume unsigned.
//

#include <iostream>

using namespace std;

// Reverse an integer (stored in decimal format in a string)
string ECReverseInt(const string &strNumber)
{
    string res;

    // your code goes here
    for(int i = 1; i<strNumber.size(); i++){
        res+= strNumber[-i];
    }

    for(auto i = res.begin(); i != res.end();){
        if(*i == '0'){
            res.erase(i);
        }
        i++;
    }

    return res;
}

int main(){
    string mystring = "1100";

    ECReverseInt(mystring);

    cout << mystring;
}
