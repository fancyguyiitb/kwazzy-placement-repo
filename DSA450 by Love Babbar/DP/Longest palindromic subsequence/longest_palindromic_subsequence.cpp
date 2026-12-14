#include <bits/stdc++.h>
//we just check for the longest common subsequence between the string and its reversed version
class Solution {
  public:
    int longestPalinSubseq(string &s) {
        // int n = s.size();
        // string revS = s;
        // reverse(revS.begin(), revS.end());
        // vector<vector<int>> dp(n, vector<int>(n, -1)); 
        return solveRec(0, 0, s, revS);
    }

    int solveSO(string &s) {
        int n = s.size();
        string s1 = s;
        string s2 = s;
        reverse(s2.begin(), s2.end());
        // vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0)); 
        vector<int> curr(n+1, 0), next(n + 1, 0);

        for(int i = n - 1; i >= 0; i--) {
            for(int j = n - 1; j >= 0; j--) {
                if(s1[i] == s2[j])
                    curr[j] = 1 + next[j + 1];

                else 
                    curr[j] = max(
                        curr[j + 1],
                        next[j]
                        );
            }
            next = curr;
        }

        return next[0];
    }

    int solveTab(string &s) {
        int n = s.size();
        string s1 = s;
        string s2 = s;
        reverse(s2.begin(), s2.end());
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0)); 

        for(int i = n - 1; i >= 0; i--) {
            for(int j = n - 1; j >= 0; j--) {
                if(s1[i] == s2[j])
                    dp[i][j] = 1 + dp[i + 1][j + 1];

                else 
                    dp[i][j] = max(
                        dp[i][j + 1],
                        dp[i + 1][j]
                        );
            }
        }

        return dp[0][0];
    }

    int solveMem(int i, int j, string &s1, string &s2,  vector<vector<int>> &dp) {
        if(i >= s1.size() || j >= s2.size())
            return 0;
        if(dp[i][j] != -1)
            return dp[i][j];

        if(s1[i] == s2[j])
            return dp[i][j] = 1 + solveMem(i + 1, j + 1, s1, s2, dp);

        return dp[i][j] = max(
            solveMem(i + 1, j, s1, s2, dp),
            solveMem(i, j + 1, s1, s2, dp)
        );
    }

    int solveRec(int i, int j, string &s1, string &s2) {
        if(i >= s1.size() || j >= s2.size())
            return 0;

        if(s1[i] == s2[j])
            return 1 + solveRec(i + 1, j + 1, s1, s2);

        return max(
            solveRec(i + 1, j, s1, s2),
            solveRec(i, j + 1, s1, s2)
        );
    }
};