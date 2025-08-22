#include <string>
#include <vector>
#include <iostream>
using namespace std;

// Return the number of groups, and the starting positions of a new group (Saved in positions)
int ECNumGroups( const string &str, vector<int> &positions ) {
    
    int currentGroup = '\0';
    int position = 0;
    int groups = 0;
    for(char c: str){
        if (c != currentGroup){
            currentGroup = c;
            groups++;
            positions.push_back(position);
        }
        position++;
    }
    return groups;
}