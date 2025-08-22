#include <string>
#include <cctype>
using namespace std;

string RemoveNumbers(string strIn) {
    for(int i = 0; i<strIn.size(); i++){
        if(isdigit(strIn[i])){
            strIn.erase(i, 1);
            i--;
        }

    }

    return strIn;
}
