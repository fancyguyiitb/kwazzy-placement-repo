#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxSubarraySum(vector<int> &arr) {
        // int n = arr.size();
        // int ans = INT_MIN;

        // solveRec(0, arr, n, ans);

        // return ans;

        return solveKadane(arr);
    }

    // Kadane's algorithm: a negative running sum can only drag down anything appended after it,
    // so it's never beneficial to carry it forward — resetting to 0 is equivalent to "starting a
    // new subarray here" without needing to track subarray boundaries explicitly.
    int solveKadane(vector<int> &arr) {
        int ans = INT_MIN;
        int sum = 0;

        for(int i = 0; i < arr.size(); i++) {
            if(sum < 0) {
                sum = 0; //reset the sum if it becomes negative
            }
            sum += arr[i];
            ans = max(ans, sum);
        }

        return ans;
    }

    // solveRec(index) = max sum of a subarray that STARTS EXACTLY at `index` (not "anywhere from
    // index onward"). The global best (any starting point) is tracked separately via `ans`, updated
    // at every recursion level, so the final answer doesn't depend on which index the top call used.
    int solveRec(int index, vector<int> &arr, int n, int &ans) {
        if(index == n-1) {
            //update the ans with the last element of the array
            ans = max(ans, arr[index]);
            return arr[index];
        }

        //extend current subarray to include the next element
        int extendCurrentSubarray = arr[index] + solveRec(index+1, arr, n, ans);
        //start a new subarray from the next element
        int startNewSubarray = arr[index];

        // currAns = max(arr[index] + solveRec(index+1), arr[index])
        //         = arr[index] + max(solveRec(index+1), 0)
        // i.e. only extend into the suffix's best-starting-here subarray if it's actually positive —
        // otherwise a fresh subarray of just arr[index] alone is at least as good
        int currAns = max(extendCurrentSubarray, startNewSubarray);
        ans = max(ans, currAns);

        return currAns;
    }
};