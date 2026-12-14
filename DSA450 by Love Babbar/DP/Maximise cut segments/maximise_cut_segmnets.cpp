#include <bits/stdc++.h>
class Solution {
  public:
    int maximizeCuts(int n, int x, int y, int z) {
        // vector<int> dp(n + 1, -1);
        return solveTab(n, x, y, z);
    }

    int solveTab(int currLen, int x, int y, int z) {
        vector<int> dp(currLen + 1, INT_MIN);
        dp[0] = 0; //base case: if we have a rod of length 0, we can make 0 cuts
        for(int i = 1; i <= currLen; i++) {
            if(i >= x && dp[i - x] != INT_MIN) //check if we can make a cut of length x, also check for invalid answers
                dp[i] = max(dp[i], 1 + dp[i - x]);
            if(i >= y && dp[i - y] != INT_MIN)
                dp[i] = max(dp[i], 1 + dp[i - y]);
            if(i >= z && dp[i - z] != INT_MIN)
                dp[i] = max(dp[i], 1 + dp[i - z]);
        }
        return dp[currLen] == INT_MIN ? 0 : dp[currLen];
    }

    int solveMem(int currLen, int x, int y, int z, vector<int> &dp) {
        if(currLen == 0)
            return 0;
        if(currLen < 0)
            return INT_MIN;

        if(dp[currLen] != -1)
            return dp[currLen];

        int lenx = INT_MIN, leny = INT_MIN, lenz = INT_MIN;
        if(currLen >= x) {
            int temp = solveMem(currLen - x, x, y, z, dp);
            if(temp != INT_MIN)
                lenx = 1 + temp;
        }
        if(currLen >= y) {
            int temp = solveMem(currLen - y, x, y, z, dp);
            if(temp != INT_MIN)
                leny = 1 + temp;
        }
        if(currLen >= z) {
            int temp = solveMem(currLen - z, x, y, z, dp);
            if(temp != INT_MIN)
                lenz = 1 + temp;
        }
        return max({lenx, leny, lenz});
    }

    int solveRec(int currLen, int x, int y, int z) {
        //base case
        if(currLen == 0)
            return 0;

        if(currLen < 0)
            return INT_MIN;


        int lenx = INT_MIN, leny = INT_MIN, lenz = INT_MIN;
        //cut of len x, if possible
        if(currLen >= x) {
            int temp = solveRec(currLen - x, x, y, z);
            if(temp != INT_MIN)
                lenx = 1 + temp;
        }
        //cut of len y, if possible
        if(currLen >= y) {
            int temp = solveRec(currLen - y, x, y, z);
            if(temp != INT_MIN)
                leny = 1 + temp;
        }
        //cut of len z, if possible
        if(currLen >= z) {
            int temp = solveRec(currLen - z, x, y, z);
            if(temp != INT_MIN)
                lenz = 1 + temp;
        }

        return max({lenx, leny, lenz});
    }
};