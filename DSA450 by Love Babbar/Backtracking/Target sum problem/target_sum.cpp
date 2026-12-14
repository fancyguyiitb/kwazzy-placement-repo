#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // BUG FIX: `solve` was defined NESTED INSIDE `targetSumComb`'s body, after its `return ans;`
    // — C++ doesn't support nested function definitions, so this was a straight compile error
    // ("a function-definition is not allowed here", confirmed via g++), and the `solve(...)` call
    // above it couldn't even resolve ("'solve' was not declared in this scope") since the nested
    // definition wasn't in scope yet either. Fixed by moving `solve` out to be its own sibling
    // member function of the class, declared after `targetSumComb` like any other helper.
    vector<vector<int>> targetSumComb(vector<int> &arr, int target) {
        vector<vector<int>> ans;
        vector<int> path;
        solve(0, path, target, arr, ans);
        return ans;
    }

    // Backtracking with UNBOUNDED repetition: an element can be reused any number of times in
    // the same combination, so the "take current element" branch recurses with the SAME `idx`
    // (not idx+1) — only the "don't take it" branch advances to idx+1, permanently moving past
    // this element once skipped.
    void solve(int idx, vector<int> &path, int target, vector<int> &arr, vector<vector<int>> &ans) {
        //first check if the target is 0, if yes then we have found a valid combination
        if(target == 0) {
            ans.push_back(path);
            return;
        }

        //if the target is less than 0 or we have reached the end of the array, then return
        if(target < 0 || idx >= arr.size())
            return;

        //take current element, we can take the same element again, so we don't increment the index
        path.push_back(arr[idx]);
        solve(idx, path, target - arr[idx], arr, ans);
        path.pop_back();

        //don't take current element, move to the next index
        solve(idx + 1, path, target, arr, ans);
    }
};