//Checks whether string s2 contains any permutation of string s1 
//Otherwise return false

#include <string>
#include <vector>
using namespace std;

/*    cout << boolalpha; // Print "true"/"false" instead of 1/0
    cout << "Test 1: " << ECContainsPermutation("cse3150", "xyz1053ecsabc") << endl; // true
    cout << "Test 2: " << ECContainsPermutation("cse3150", "xyz1503hescabc") << endl; // false
    cout << "Test 3: " << ECContainsPermutation("abc", "miuoniynbcaefg") << endl; // true
    cout << "Test 4: " << ECContainsPermutation("xyz", "zyxabcdef") << endl; // true
    cout << "Test 5: " << ECContainsPermutation("abcd", "aabbcdd") << endl; // false
    cout << "Test 6: " << ECContainsPermutation("abcd", "efghijkl") << endl; // false
*/

int charToIndex(char c) {
    if (c >= 'a' && c <= 'z'){
        return c - 'a';
    }        
    if (c >= '0' && c <= '9'){
        return 26 + (c - '0');  
    }
}

bool ECContainsPermutation(const std::string& s1, const std::string& s2)
{


    if(s1.size() > s2.size()){
        return false;
    }

    vector<int> s1Count(36, 0);

    vector<int> window(36,0);

    for(char c: s1){
        int index = charToIndex(c);
        s1Count[index]++;
    }

    for (int i = 0; i < s1.size(); i++) {
        int idx = charToIndex(s2[i]);
        window[idx]++;
    }

    if (s1Count == window) return true;




    for (int i = s1.size(); i < s2.size(); i++) {
        int addIdx = charToIndex(s2[i]);       
        int removeIdx = charToIndex(s2[i - s1.size()]); 

        if (addIdx != -1){
            window[addIdx]++;
        }

        if (removeIdx != -1){
            window[removeIdx]--;
        }

        if (s1Count == window){
            return true;
        } 
    }

    return false;
}
