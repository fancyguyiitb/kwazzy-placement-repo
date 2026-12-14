#include <bits/stdc++.h>
// nCr is calculated as : C(n,r) = n! / r! * (n-r) !
class Solution {
  public:
    int nCr(int n, int r) {
        // vector<vector<int>> dp(n+1, vector<int>(r+1, -1));
        return solveTab(n, r);
    }

    int solveTab(int n, int r) {
        vector<vector<int>> dp(n+1, vector<int>(r+1, 0));
        //base case:
        //wherever r == 0 or r == n, then nCr = 1
        for(int i=0; i <= n; i++) {
            dp[i][0] = 1;
            if(i <= r)
                dp[i][i] = 1;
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
        //nCr = (n/r) * C(n-1, r-1) : although this works mathematically, but gives wrong answer as integer division happens first in c++, so we use the opthr formula: C(n, r) = C(n-1, r-1) + C(n-1, r)
        return solveRec(n-1, r-1) + solveRec(n-1, r);
    }
};