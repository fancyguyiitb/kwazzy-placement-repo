#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    int longestRepSubseq(string &s) { 
        // int n = s.size();
        // //essentially we have to find the longest common subsequence, but starting from different indexes in the same string
        // vector<vector<int>> dp(n, vector<int>(n, -1));
        return lcsMemo(s);
    }

    // Same recurrence as plain LCS(s, s), with one extra condition: a match only counts if it comes
    // from two DIFFERENT indices (i != j). Without that check, every character would trivially
    // "match itself" at i==j, making the whole string its own LCS — the i!=j guard is what forces
    // the matched subsequence to be a genuinely repeated occurrence, not just the string against itself.
    int lcsTab(string &s) {
        int n = s.size();
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

        for(int i = n - 1; i >= 0; i--) {
            for(int j = n - 1; j >= 0; j--) {
                if(s[i] == s[j] && i != j)
                    dp[i][j] = 1 + dp[i + 1][j + 1];
                else
                    dp[i][j] = max(dp[i + 1][j], dp[i][j + 1]);
            }
        }
        return dp[0][0];
    }

    int lcsMemo(string &s) {
        int n = s.size();
        vector<vector<int>> dp(n, vector<int>(n, -1));
        return lcsMemo(0, 0, s, dp);
    }

    int lcsMemo(int i, int j, string &s, vector<vector<int>> &dp) {
        if(i >= s.size() || j >= s.size()) 
            return 0;

        if(dp[i][j] != -1) 
            return dp[i][j];

        //if current chracters match, and they are not the same index, then we can include this character in our subsequence
        if(s[i] == s[j] && i != j)
            return dp[i][j] = 1 + lcsMemo(i + 1, j + 1, s, dp);

        return dp[i][j] = max(
            lcsMemo(i + 1, j, s, dp),
            lcsMemo(i, j + 1, s, dp)
        );
    }

    int lcsRec(int i, int j, string &s) {
        if(i >= s.size() || j >= s.size()) 
            return 0;

        //if current chracters match, and they are not the same index, then we can include this character in our subsequence
        if(s[i] == s[j] && i != j)
            return 1 + lcsRec(i + 1, j + 1, s);

        return max(
            lcsRec(i + 1, j, s),
            lcsRec(i, j + 1, s)
        );
    }
};