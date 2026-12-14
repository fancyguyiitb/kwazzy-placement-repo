#include <bits/stdc++.h>
class Solution {
  public:
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        // int n = val.size();
        // vector<vector<int>> dp(n, vector<int>(capacity + 1, -1));
        return solveTab(val, wt, capacity);
    }

    int solveTab(vector<int>& val, vector<int>& wt, int capacity) {
        int n = val.size();
        vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, -1));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int cap = 0; cap <= capacity; cap++) {
                int incl = 0;
                if(wt[idx] <= cap)
                    incl = val[idx] + dp[idx][cap - wt[idx]];

                int excl = dp[idx + 1][cap];

                dp[idx][cap] = max(incl, excl);
            }
        }

        return dp[0][capacity];
    }

    int solveMem(int idx, vector<int>& val, vector<int>& wt, int cap, vector<vector<int>> &dp) {
        if(idx >= val.size())
            return 0;

        if(dp[idx][cap] != -1)
            return dp[idx][cap];

        int incl = 0;
        if(wt[idx] <= cap)
            incl = val[idx] + solveMem(idx, val, wt, cap - wt[idx], dp);

        int excl = solveMem(idx + 1, val, wt, cap, dp);

        return dp[idx][cap] = max(incl, excl);
    }

    int solveRec(int idx, vector<int>& val, vector<int>& wt, int cap) {
        //base case
        if(idx >= val.size())
            return 0;

        //if current item can be taken
        int incl = 0;
        if(wt[idx] <= cap)
            incl = val[idx] + solveRec(idx, val, wt, cap - wt[idx]); //can include this again

        //dont take current item
        int excl = solveRec(idx + 1, val, wt, cap);

        return max(incl, excl);
    }
};