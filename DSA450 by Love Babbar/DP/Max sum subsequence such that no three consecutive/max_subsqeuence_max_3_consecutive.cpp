#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int findMaxSum(vector<int>& arr) {
        // int n = arr.size();
        // vector<vector<int>> dp(n, vector<int>(3, -1));
        return solveSpaceOpt(arr);
    }

    // dp[idx][consecutive] = best sum from idx onward, given `consecutive` already-included elements
    // immediately precede idx (0, 1, or 2). Skipping arr[idx] always resets that run to 0, since
    // arr[idx] breaks the streak regardless of what came before it.
    int solveSpaceOpt(vector<int> &arr) {
        int n = arr.size();
        vector<int> next(3, 0), curr(3, 0);

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int consecutive = 0; consecutive < 3; consecutive++) {
                // exclude arr[idx]: the streak of consecutive picks is broken, so continue from
                // "0 consecutive" regardless of what `consecutive` was here
                int excl = 0 + next[0];

                // include arr[idx] only if doing so wouldn't make this the 3rd consecutive pick
                int incl = 0;
                if(consecutive < 2)
                    incl = arr[idx] + next[consecutive + 1];

                curr[consecutive] = max(incl, excl);
            }
            next = curr;
        }
        return next[0];
    }

    int solveTab(vector<int> &arr) {
        int n = arr.size();
        vector<vector<int>> dp(n + 1, vector<int>(3, 0));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int consecutive = 0; consecutive < 3; consecutive++) {
                int excl = 0 + dp[idx + 1][0];

                int incl = 0;
                if(consecutive < 2)
                    incl = arr[idx] + dp[idx + 1][consecutive + 1];

                dp[idx][consecutive] = max(incl, excl);
            }
        }
        return dp[0][0];
    }

    int solveMem(int idx, int consecutive, vector<int> &arr, int n, vector<vector<int>> &dp) {
        if(idx >= n)
            return 0;

        if(dp[idx][consecutive] != -1)
            return dp[idx][consecutive];

        // must recurse through solveMem (not solveRec) here so results actually get cached and
        // reused via dp[][] — calling solveRec would still return correct values, but defeats the
        // whole point of memoization (back to exponential-time brute force)
        int excl = 0 + solveMem(idx + 1, 0, arr, n, dp);

        int incl = 0;
        if(consecutive < 2)
            incl = arr[idx] + solveMem(idx + 1, consecutive + 1, arr, n, dp);

        return dp[idx][consecutive] = max(incl, excl);
    }

    int solveRec(int idx, int consecutive, vector<int> &arr, int n) {
        if(idx >= n)
            return 0;

        //dont include current element, consective count resets to 0
        int excl = 0 + solveRec(idx + 1, 0, arr, n);

        //include current element, then we can also include the next element, but not the one after that
        int incl = 0;
        if(consecutive < 2) {
            incl = arr[idx] + solveRec(idx + 1, consecutive + 1, arr, n);
        }
        return max(excl, incl);
    }
};