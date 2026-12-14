#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        if(intervals.empty())
            return {};
        
        // must be a vector of intervals (vector<vector<int>>), not a flat vector<int> — each element
        // pushed/merged here is itself a 2-element [start, end] interval, not a single number
        vector<vector<int>> ans;

        // Sort the intervals based on the starting time
        sort(intervals.begin(), intervals.end());

        for(auto &interval : intervals) {
            // If the answer is empty or the current interval does not overlap with the last one in ans
            if(ans.empty() || ans.back()[1] < interval[0]) {
                ans.push_back(interval);
            } else {
                // There is an overlap, so we merge the current interval with the last one in ans
                ans.back()[1] = max(ans.back()[1], interval[1]);
            }
        }
        return ans;
    }
};