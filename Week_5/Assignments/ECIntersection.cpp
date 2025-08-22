#include <iostream>
#include <algorithm>
#include <set>
#include <vector>
#include <unordered_map>


// we want to define two functions ECSetIntersection and ECIntersection that find the overlap between two generic containers
// ECSetIntersection does NOT include duplicates. You are free to use functions from the set library as necessary
// ECIntersection DOES include duplicates. For example the ECIntersection between "aaabc" and "aabb" will be "aab".

/*Input:
"aaabc" and "aabb”
Output:
ECSetIntersection: “ab”
ECIntersection: “aab”
*/

using namespace std;

template <typename container, typename T>
void myInsert(container& c, const T& val) {
    c.push_back(val); 
}


template <typename T>
void myInsert(set<T>& s, const T& val) {
    s.insert(val); 
}


template <typename container>
container ECSetIntersection(const container &c1, const container &c2) {
    // TO DO: find the set intersection of the two containers.
    // ie, no duplicates allowed in the result

    container myContainer;

    for (auto i : c1) {
        if (find(c2.begin(), c2.end(), i) != c2.end() &&
            find(myContainer.begin(), myContainer.end(), i) == myContainer.end()) {
            myInsert(myContainer, i);
        }
    }
    return myContainer;
}




template <typename container>
container ECIntersection(const container &c1, const container &c2) {
    // TO DO: find the general intersection of the two containers
    // For this version duplicates are preserved such that if 'e' appears 2 time in EACH container
    // it will appear twice in the result, if it appears 3 times in EACH, then it will appear
    // thrice in the result
    // Use a brute-force algrothim in O(n^2)
    container myContainer;

    using T = typename container::value_type;
    unordered_map<T, int> count1, count2;

    for (const auto& elem : c1) count1[elem]++;
    for (const auto& elem : c2) count2[elem]++;

    for (auto it = count1.begin(); it != count1.end(); ++it) {
        T elem = it->first;
        int count = it->second;

        if (count2.find(elem) != count2.end()) {
            int minCount = min(count, count2[elem]);
            for (int i = 0; i < minCount; ++i) {
                myInsert(myContainer, elem);
            }
        }
    }
    return myContainer;

}


// int main(){
//     // Tests for ECIntersection

//     cout << "\nIntersection Test 1:" << endl;
//     vector<char> v1 = {'a','b','c','d'};
//     vector<char> v2 = {'c','o','w'};
//     vector<char> res1 = ECSetIntersection(v1, v2);
//     for (auto x : res1) cout << x << " ";
//     cout << endl;
//     vector<char> res2 = ECIntersection(v1, v2);
//     for (auto x : res2) cout << x << " ";
//     cout << endl;


//     cout << "\nIntersection Test 2:"  << endl;
//     string str1 = "hello";
//     string str2 = "I like yellow";
//     string res3 = ECSetIntersection(str1, str2);
//     for (auto x : res3) cout << x << " ";
//     cout << endl;
//     string res4 = ECIntersection(str1, str2);
//     for (auto x : res4) cout << x << " ";
//     cout << endl;

    
//     cout << "\nIntersection Test 3:"  << endl;
//     set<int> v3 = {5, 6, 8};
//     set<int> v4 = {1, 2, 3, 4};
//     set<int> res7 = ECSetIntersection(v3, v4);
//     for (auto x : res7) cout << x << " ";
//     cout << endl;
//     set<int> res8 = ECIntersection(v3, v4); 
//     for (auto x : res8) cout << x << " ";
//     cout << endl;

//     cout << "\nIntersection Test 4:"  << endl;
//     vector<char> v5 = {'a', 'a', 'a', 'b','c'};
//     vector<char> v6 = {'a', 'a', 'b', 'b'};
//     vector<char> res9 = ECSetIntersection(v5, v6);
//     for (auto x : res9) cout << x << " ";
//     cout << endl;
//     vector<char> res10 = ECIntersection(v5, v6);
//     for (auto x : res10) cout << x << " ";
//     cout << endl;
// }
