class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        vector<vector<>int>> merged;

        //sort the intervals based on the starting time
        sort(intervals.begin(), intervals.end());

        for(auto interval : intervals) {
            //if the merged array is empty or if the current interval does not overlap with the previous
            if(merged.empty() || merged.back()[1] < interval[0]) {
                merged.push_back(interval);
            } else {
                //there is an overlap, so we merge the current and previous intervals
                merged.back()[1] = max(merged.back()[1], interval[1]);
            }
        }
        return merged;
    }
};