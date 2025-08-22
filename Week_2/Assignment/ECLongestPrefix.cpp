// Find the longest common prefix string amongst the list of strings and return the string
// If there is no common prefix return an empty string ""

#include <vector>
#include <string>
using namespace std;

std::string ECLongestPrefix(const std::vector<std::string> &words) 
{
  // Implement the ECContainsPermutation function here...
  std::string prefix;
  bool myBool;
  for(int i = 0; i < words[0].size(); i++){
    for(int j = 0; j < words.size(); j++){
      if (words[0][i] == words[j][i]){
        myBool = true;
      }else{
        myBool = false;
        break;
      }
    }
    if(myBool == true){
      prefix += words[0][i];
    }
  }
  if(prefix.size() == 0){
    return "";
  }else{
    return prefix;
  }
}
