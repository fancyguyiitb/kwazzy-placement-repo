class Solution {
    public:
      int longCommSubstr(string& s1, string& s2) {
          // code here
        //   int ans = 0;
        //   int n = s1.size();
        //     int m = s2.size();
        // vector<vector<int>> dp(n, vector<int>(m, -1));
        //   solveMem(0, 0, s1, s2, ans, dp);
          return solveSpaceOptimized(s1, s2);
      }

      int solveSpaceOptimized(string& s1, string& s2) {
        int ans = 0;
        int n = s1.size();
        int m = s2.size();
        // vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0)); //dp[i][j] = length of the longest common substring starting at index i in s1 and index j in s2
        vector<int> next(m + 1, 0);
        vector<int> curr(m + 1, 0);

        for(int i = n - 1; i >= 0; i--) {
            for(int j = m - 1; j >= 0; j--) {

                if(s1[i] == s2[j])
                    curr[j] = 1 + next[j + 1];
                
                else
                    curr[j] = 0;

                ans = max(ans, curr[j]);
            }
            next = curr;
        }

        return ans;
      }
      
      int solveTab(string& s1, string& s2) {
        int ans = 0;
        int n = s1.size();
        int m = s2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        
        for(int i = n - 1; i >= 0; i--) {
            for(int j = m - 1; j >= 0; j--) {
                
                int curr = 0;

                if(s1[i] == s2[j])
                    dp[i][j] = 1 + dp[i + 1][j + 1];
                    
                else
                    dp[i][j] = 0;
                    
                ans = max(ans, dp[i][j]);
    
            }
        }
        
        return ans;
        
      }

      int solveMem(int i, int j, string& s1, string& s2, int &ans, vector<vector<int>> &dp) {
        if(i >= s1.size() || j >= s2.size())
            return 0;
        if(dp[i][j] != -1)
            return dp[i][j];

        int curr = 0;

        if(s1[i] == s2[j])
            curr = 1 + solveMem(i + 1, j + 1, s1, s2, ans, dp);

        //use the global answer to update the current answer
        ans = max(ans, curr);

        //explore other indexes
        solveMem(i, j + 1, s1, s2, ans, dp);
        solveMem(i + 1, j, s1, s2, ans, dp);

        dp[i][j] = curr;
        return curr;
      }

      int solveRec(int i, int j, string& s1, string& s2, int &ans) {
          if(i >= s1.size() || j >= s2.size())
            return 0;

        int curr = 0;
        if(s1[i] == s2[j])
            curr = 1 + solveRec(i + 1, j + 1, s1, s2, ans);

        //use the global answer to update the current answer
        ans = max(ans, curr);

        //explore other indexes
        solveRec(i, j + 1, s1, s2, ans);
        solveRec(i + 1, j, s1, s2, ans);

        return curr;
      }
  };