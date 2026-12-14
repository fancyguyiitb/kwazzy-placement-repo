class Solution {
    public:
      bool equalPartition(vector<int>& arr) {
          // check: the overall sum MUST be even, or it wont work
          int totalSum = 0;
          for(int el : arr)
              totalSum += el;
              
          if(totalSum % 2 != 0)
              return false;
              
          //we now just have to find a subset that has value == targetSum / 2
        //   vector<vector<int>> dp(n, vector<int>(target + 1, -1));
        //   return solveMem(0, arr, target, dp);
        return solveTab(arr, totalSum / 2);
      }

      int solveTab(vector<int> &arr, int target) {
        int n = arr.size();
        //dp[i][j] = true if a subset of the first i elements of arr has a sum of j
        vector<vector<int>> dp(n + 1, vector<int>(target + 1, 0));

        //base case: if target is 0, then true
        for(int i = 0; i <= n; i++) {
            dp[i][0] = 1;
        }

        for(int i = n - 1; i >= 0; i--) {
            for(int j = 0; j <= target; j++) {
                //pick current
                int incl = 0;
                if(arr[i] <= j)
                    incl = arr[i] + dp[i + 1][j - arr[i]];
                
                // dont pick current
                int excl = dp[i + 1][j];
                
                dp[i][j] = incl || excl;
            }
        }

        return dp[0][target];
      }
      
      //we use a 2d dp array to store the results of subproblems. dp[i][j] will be true if a subset of the first i elements of arr has a sum of j.
      int solveMem(int idx, vector<int> &arr, int target, vector<vector<int>> &dp) {
          if(idx >= arr.size() || target < 0)
              return false;
              
          if(target == 0)
              return true;
              
          if(dp[idx][target] != -1)
              return dp[idx][target];
              
          //pick current
          int incl = solveMem(idx + 1, arr, target - arr[idx], dp);
          
          // dont pick current
          int excl = solveMem(idx + 1, arr, target, dp);
          
          return dp[idx][target] = incl || excl;
      } 
      
      bool solveRec(int idx, vector<int> &arr, int target) {
          if(idx >= arr.size() || target < 0)
            return false;
              
          if(target == 0)
              return true;
              
          //pick current
          bool incl = solveRec(idx + 1, arr, target - arr[idx]);
          
          // dont pick current
          bool excl = solveRec(idx + 1, arr, target);
          
          return incl || excl;
      }
  };