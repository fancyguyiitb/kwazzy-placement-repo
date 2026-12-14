#include <bits/stdc++.h>
class Solution {
  public:
    int editDistance(string& s1, string& s2) {
        //base case: if one of the string is empty, then we need to insert all the characters of the other string, so the edit distance will be equal to the length of the other string
        if(s1.empty())
            return s2.length();
        if(s2.empty())
            return s1.length();

        // int n = s1.length();
        // int m = s2.length();
        // vector<vector<int>> dp(n+1, vector<int>(m+1, -1));

        return solveSpaceOptimised(s1, s2);
    }

    int solveSpaceOptimised(string &s1, string &s2) {
        int n = s1.length();
        int m = s2.length();
        // vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        vector<int> curr(m + 1, 0), next(m + 1, 0);
        //actual CATCH: how to handle base cases
        //if s1 exhausted
        for(int j=0; j < m; j++) {
            next[j] = m - j;
        }

        for(int i=n-1; i >= 0; i--) {
            for(int j=m-1; j >= 0; j--) {

                //catch here:
                curr[m] = n - i; //if s2 exhausted
                int insert, del, replace;

                if(s1[i] == s2[j])
                    curr[j] = next[j + 1];

                else {
                    insert = 1 + curr[j+1];
                    del = 1 + next[j];
                    replace = 1 + next[j+1];
                    curr[j] = min(insert, min(del, replace));
                }
            }
            next = curr;
        }
        return next[0];
    }

    int solveTab(string &s1, string &s2) {
        int n = s1.length();
        int m = s2.length();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        //adding base cases to dp array
        //if s1 exhausted
        for(int j=0; j < m; j++) {
            dp[n][j] = m - j;
        }
        //if s2 exhausted
        for(int i=0; i < n; i++) {
            dp[i][m] = n - i;
        }

        for(int i=n-1; i >= 0; i--) {
            for(int j=m-1; j >= 0; j--) {
                int insert, del, replace;

                if(s1[i] == s2[j])
                    dp[i][j] = dp[i + 1][j + 1];

                else {
                    insert = 1 + dp[i][j+1];
                    del = 1 + dp[i+1][j];
                    replace = 1 + dp[i+1][j+1];
                    dp[i][j] = min(insert, min(del, replace));
                }
            }
        }
        return dp[0][0];
    }

    int solveMem(int i, int j, string &s1, string &s2, vector<vector<int>> &dp) {
        if(i == s1.length())
            return s2.length() - j;
        if(j == s2.length())
            return s1.length() - i;

        if(dp[i][j] != -1)
            return dp[i][j];

        int insert, del, replace;

        if(s1[i] == s2[j])
            return dp[i][j] = solveMem(i + 1, j + 1, s1, s2, dp);

        else {
            insert = 1 + solveMem(i, j + 1, s1, s2, dp);
            del = 1 + solveMem(i + 1, j, s1, s2, dp);
            replace = 1 + solveMem(i + 1, j + 1, s1, s2, dp);
        }

        return dp[i][j] = min(insert, min(del, replace));

    }

    int solveRec(int i, int j, string &s1, string &s2) {
        //if s1 is exhausted, then we need to insert all the remaining characters of s2 into s1, so the edit distance will be equal to the length of the remaining characters of s2
        if(i == s1.length())
            return s2.length() - j;
        //if s2 is exhausted, then we need to delete all the remaining characters of s1, so the edit distance will be equal to the length of the remaining characters of s1
        if(j == s2.length())
            return s1.length() - i;

        int insert, del, replace;

        //check if current characters are same, if yes, then we don't need to do anything, so we move to the next characters of both strings
        if(s1[i] == s2[j])
            return solveRec(i + 1, j + 1, s1, s2);

        else {
            //insert a new char
            insert = 1 + solveRec(i, j + 1, s1, s2);

            //delte a char
            del = 1 + solveRec(i + 1, j, s1, s2);

            //replace a char
            replace = 1 + solveRec(i + 1, j + 1, s1, s2);
        }
        return min(insert, min(del, replace));
    }
};