class Solution {
    public:
      int count(vector<int>& coins, int sum) {
          // at every step, either take the same coin, or take another coin
          int n = coins.size();
          //because idx can go from 0 to n-1, and target can go from 0 to sum
          //so we need a 2D dp array
          //dp[i][j] = number of ways to make sum j using coins[0] to coins[i]

          //note: space optimization is not possible in this case, because we need to access the previous row to calculate the current row

          vector<vector<int>> dp(n + 1, vector<int>(sum + 1, 0));

          //make sure to initialize the first row with 1, because if target is 0, there is 1 way to make it
          for(int i = 0; i <= n; i++) {
            dp[i][0] = 1;
          }
          
          //tabulation: we start from the base case and build up to the target
          for(int i = n - 1; i >= 0; i--) {
            for(int j = 1; j <= sum; j++) {
                //take the same coin
                int sameCoin = 0;
                if(j - coins[i] >= 0)
                    sameCoin = dp[i][j - coins[i]];
                //take another coin
                int anotherCoin = dp[i + 1][j];
                dp[i][j] = sameCoin + anotherCoin;
            }
          }

          return dp[0][sum];
          
      }

      //memoization: idx and target are the changing parameters, so we use a 2D dp array
      int solveMem(int idx, vector<int>& coins, int target, vector<vector<int>> &dp) {
          if(target < 0 || idx >= coins.size())
              return 0;

          if(target == 0) {
              return 1;
          }

          if(dp[idx][target] != -1)
            return dp[idx][target];

          //take same coin
          int sameCoin = solveMem(idx, coins, target - coins[idx], dp);

          //take another coin
          int anotherCoin = solveMem(idx + 1, coins, target, dp);
          
          dp[idx][target] = sameCoin + anotherCoin;
          
          return dp[idx][target]; 
      }

      int solve(int idx, vector<int>& coins, int target) {
          if(target < 0 || idx >= coins.size())
              return 0;

          if(target == 0) {
              return;
          }

          //take same coin
          int sameCoin = solve(idx, coins, target - coins[idx]);

          //take another coin
          int anotherCoin = solve(idx + 1, coins, target);

          return sameCoin + anotherCoin;
      }
  };