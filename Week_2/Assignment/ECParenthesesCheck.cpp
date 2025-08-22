// Check if the string contains valid parentheses
// The string may include '(', ')', '[', ']' and other characters
// These parentheses must be properly matched e.g. (), [()], [([])]

#include <string>
#include <iostream>
#include <stack>

using namespace std;


bool ECParenthesesCheck(const std::string& strInput)
{
/*
    testCases.push_back("()"); // Simple valid case
    testCases.push_back("[[]]"); // Simple valid brackets
    testCases.push_back("[[[][]]]"); // Nested valid brackets
    testCases.push_back("([()[]])"); // Mixed valid nesting
    testCases.push_back("a(b)c"); // Valid with letters


    testCases.push_back("[(])"); // Incorrectly nested
    testCases.push_back("([)]"); // Incorrect nesting
    testCases.push_back("[1+2*(3/4)"); // Missing closing bracket
    testCases.push_back("abc(def]"); // Mismatched parentheses and brackets
    // Implement the ECParenthesesCheck function here...
*/


    std::stack<char> mystack;

    for(char c: strInput){
        if (c == '(' || c=='['){
            mystack.push(c);
        }
        if(c == ']'&& !mystack.empty()){
            if(mystack.top() != '['){
                return false;
            }
            mystack.pop();
        }
        if(c == ')' && !mystack.empty()){
            if(mystack.top() != '('){
                return false;
            }
            mystack.pop();
        }
        

    }

    return mystack.empty();
}

