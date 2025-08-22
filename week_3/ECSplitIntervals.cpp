/*Instructions-
Write the function splitIntervals which takes an vector of integer pairs "intervals"
	and a vector of integers "vals_to_remove"
Each pair element in intervals represents an integer interval, from [pair.first] to [pair.second]
When this function is called, all integers in vals_to_remove should no longer be included in any of the intervals
For example, if intervals equals {{1,8},{7,12}} and vals_to_remove equals {3,5},
after the function is called, intervals will be equal to {{1,2},{4,4},{6,8},{7,12}}.
Note that now, neither 3 nor 5 are present in any of these intervals.
Also, for testing purpose, the order of the intervals in the vector does not matter.
*/

#include <iostream>
#include <vector>
#include <utility>

using namespace std;


/*
{1,8},{7,12}}, vals_to_remove equals {3,5},
{{1,2},{4,4},{6,8},{7,12}}



output:          [(4,5), (6,7), (7,10), (11,12), (16,17)]
expected output: [(4,5), (9,10), (11,12), (16,17)]
*/

void splitIntervals(vector<pair<int,int>> &intervals, const vector<int> &vals_to_remove){
	//Your code here

	vector<pair<int,int>> myResult;

	vector<int> my_vals = vals_to_remove;

	sort(my_vals.begin(), my_vals.end());

	for(auto& interval: intervals){
		int start = interval.first;
		int end = interval.second;
		int current = start;
		for(int remove_val: my_vals){
			if(remove_val < start){
				continue;
			}
			if (remove_val > end) {
                break;
            }
			if(current <= remove_val - 1){
				myResult.push_back({current, remove_val-1});
			}
			current = remove_val + 1;
		}
		if (current <= end){
			myResult.push_back({current,end});
		}
	}

	intervals = myResult;

}