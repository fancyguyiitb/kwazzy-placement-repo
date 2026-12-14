#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    int lcsOf3(string& s1, string& s2, string& s3) {
        // Code here
        // int a = s1.size(), b = s2.size(), c = s3.size();
        // vector<vector<vector<int>>> dp(a, vector<vector<int>>(b, vector<int>(c, -1)));
        return solveSpaceOptimised(s1, s2, s3);
    }

    int solveSpaceOptimised(string &s1, string &s2, string &s3) {
        int a = s1.size(), b = s2.size(), c = s3.size();
        // vector<vector<vector<int>>> dp(a + 1, vector<vector<int>>(b + 1, vector<int>(c + 1, 0)));

        vector<vector<int>> next(b + 1, vector<int>(c + 1, 0));
        vector<vector<int>> curr(b + 1, vector<int>(c + 1, 0));

        for(int i = a - 1; i >= 0; i--) {
            for(int j = b - 1; j >= 0; j--) {
                for(int k = c - 1; k >= 0; k--) {
                    //if current characters match for all three strings
                    if(s1[i] == s2[j] && s2[j] == s3[k])
                        curr[j][k] = 1 + next[j + 1][k + 1];
                    else
                        curr[j][k] = max({
                            //skip s[i]
                            next[j][k],
                            //skip s[j]
                            curr[j + 1][k],
                            //skip s[k]
                            curr[j][k + 1]
                        });
                }
            }
            next = curr;
        }
        //next[0][0] will contain the answer for the whole strings
        return next[0][0];
    }

    int solveTab(string &s1, string &s2, string &s3) {
        int a = s1.size(), b = s2.size(), c = s3.size();
        vector<vector<vector<int>>> dp(a + 1, vector<vector<int>>(b + 1, vector<int>(c + 1, 0)));

        for(int i = a - 1; i >= 0; i--) {
            for(int j = b - 1; j >= 0; j--) {
                for(int k = c - 1; k >= 0; k--) {
                    //if current characters match for all three strings
                    if(s1[i] == s2[j] && s2[j] == s3[k])
                        dp[i][j][k] = 1 + dp[i + 1][j + 1][k + 1];
                    else
                        dp[i][j][k] = max({
                            //skip s[i]
                            dp[i + 1][j][k],
                            //skip s[j]
                            dp[i][j + 1][k],
                            //skip s[k]
                            dp[i][j][k + 1]
                        });
                }
            }
        }
        return dp[0][0][0];
    }

    int solveMem(int i, int j, int k, string &s1, string &s2, string &s3, vector<vector<vector<int>>> &dp) {
         if(i >= s1.size() || j >= s2.size() || k >= s3.size())
            return 0;

        if(dp[i][j][k] != -1)
            return dp[i][j][k];

        //if current characters match for all three strings
        if(s1[i] == s2[j] && s2[j] == s3[k])
            return dp[i][j][k] = 1 + solveRec(i + 1, j + 1, k + 1, s1, s2, s3);

        //if current characters do not match for all three strings
        return dp[i][j][k] = max({
            //skip s1[i]
            solveMem(i  + 1, j, k, s1, s2, s3, dp),
            //skip s2[j]
            solveMem(i, j + 1, k, s1, s2, s3, dp),
            //skip s3[k]
            solveMem(i, j, k + 1, s1, s2, s3, dp)
        });
    }

    int solveRec(int i, int j, int k, string &s1, string &s2, string &s3) {
        if(i >= s1.size() || j >= s2.size() || k >= s3.size())
            return 0;

        //if current characters match for all three strings
        if(s1[i] == s2[j] && s2[j] == s3[k])
            return 1 + solveRec(i + 1, j + 1, k + 1, s1, s2, s3);

        //if current characters do not match for all three strings
        return max({
            //skip s[i]
            solveRec(i + 1, j, k, s1, s2, s3),
            //skip s[j]
            solveRec(i, j + 1, k, s1, s2, s3),
            //skip s[k]
            solveRec(i, j, k + 1, s1, s2, s3)
        });
    }
};
