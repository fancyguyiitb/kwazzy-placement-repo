#include <bits/stdc++.h>
// nPr is calculated as : P(n,r) = n! / (n-r)! 
class Solution {
  public:
    int nPr(int n, int r) {
        // vector<vector<int>> dp(n+1, vector<int>(r+1, -1));
        return solveTab(n, r);
    }

    int solveTab(int n, int r) {
        vector<vector<int>> dp(n+1, vector<int>(r+1, 0));
        //base case:
        //wherever r == 0 or r == n, then nPr = 1
        for(int i=0; i <= n; i++) {
            dp[i][0] = 1;
            if(i <= r)
                dp[i][i] = 1; //if n and r are same, return 1
        }

        for(int i=1; i <= n; i++) {
            for(int j=1; j <= r; j++) {
                if(j > i)
                    dp[i][j] = 0;
                else if(j == 0 || j == i)
                    dp[i][j] = 1;
                else
                    dp[i][j] = dp[i-1][j-1] + dp[i-1][j];
            }
        }
        return dp[n][r];
    }

    int solveMem(int n, int r, vector<vector<int>> &dp) {
        if(r > n)
            return 0;
        if(r == 0 || r == n)
            return 1;
        if(dp[n][r] != -1)
            return dp[n][r];
        return dp[n][r] = solveMem(n-1, r-1, dp) + solveMem(n-1, r, dp);
    }

    int solveRec(int n, int r) {
        //base cases
        if(r > n)
            return 0;
        if(r == 0 || r == n)
            return 1;
        //// nPr is calculated as : P(n,r) = n! / (n-r)!  : although this works mathematically, but gives wrong answer as integer division happens first in c++, so we use the other formula: P(n, r) = n * P(n-1, r-1)
        return n * solveRec(n-1, r-1);
    }
};