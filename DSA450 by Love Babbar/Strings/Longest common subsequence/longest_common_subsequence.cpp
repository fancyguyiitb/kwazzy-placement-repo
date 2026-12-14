class Solution {
    public:
      int lcs(string &s1, string &s2) {
          // code here
        //   int n = s1.size();
        //   int m = s2.size();
        //   vector<vector<int>> dp(n, vector<int>(m, -1));
          return solveSpaceOptimized(s1, s2);
      }

      int solveSpaceOptimized(string &s1, string &s2) {
        int n = s1.size();
        int m = s2.size();
        vector<int> curr(m + 1, 0);
        vector<int> next(m + 1, 0);

        for(int i = n - 1; i >= 0; i--) {
          for(int j = m - 1; j >= 0; j--) {
              if(s1[i] == s2[j]) {
                  curr[j] = 1 + next[j + 1];
              }
              else {
                  curr[j] = max(
                      next[j],
                      curr[j + 1]
                  );
              }
          }
          next = curr;
        }

        return next[0];
    }

      // dp[i][j] = length of the LCS of s1[i..] and s2[j..]; the extra row/column (size n+1, m+1)
      // stays 0 and serves as the "ran out of characters" base case for i==n or j==m
      int solveTab(string &s1, string &s2) {
          int n = s1.size();
          int m = s2.size();
          vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

          for(int i = n - 1; i >= 0; i--) {
            for(int j = m - 1; j >= 0; j--) {
                if(s1[i] == s2[j]) {
                    dp[i][j] = 1 + dp[i + 1][j + 1];
                }
                else {
                    dp[i][j] = max(
                        dp[i + 1][j],
                        dp[i][j + 1]
                    );
                }
            }
          }

          return dp[0][0];
      }

      int solveMem(int i, int j, string &s1, string &s2, vector<vector<int>> &dp) {
        if(i >= s1.size() || j >= s2.size())
            return 0;

        if(dp[i][j] != -1)
            return dp[i][j];

        //current character matches in both, so move both pointers and add 1 to answer  
        if(s1[i] == s2[j]) {
            return dp[i][j] = 1 + solveMem(i + 1, j + 1, s1, s2, dp);
        }

        //else, we either move i and keep j same and vice-versa
        return dp[i][j] = max(solveMem(i + 1, j, s1, s2, dp), solveMem(i, j + 1, s1, s2, dp));

      }

      // solveRec(i, j) = length of the LCS of the suffixes s1[i..] and s2[j..]
      int solveRec(int i, int j, string &s1, string &s2) {
          if(i >= s1.size() || j >= s2.size())
              return 0;

          //current character matches in both, so move both pointers and add 1 to answer
          if(s1[i] == s2[j]) {
              return 1 + solveRec(i + 1, j + 1, s1, s2);
          }

          //else, we either move i and keep j same and vice-versa
          return max(solveRec(i + 1, j, s1, s2), solveRec(i, j + 1, s1, s2));
      }
  };
