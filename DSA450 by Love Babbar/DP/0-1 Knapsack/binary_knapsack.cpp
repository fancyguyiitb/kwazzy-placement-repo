class Solution {
    public:
      int knapsack(int W, vector<int> &val, vector<int> &wt) {
          // code here
           
          return solveTab(W, val, wt);
      }
      
      int solveTab(int W, vector<int> &val, vector<int> &wt) {
        //note: space optimization is not possible in this case, because we may need to access any previous row to calculate the current row
          int n = val.size();
          vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
          
          for(int i = n - 1; i >= 0; i--) {
              for(int j = 0; j <= W; j++) {
                  //take current item if it fits
                  int incl = 0;
                  if(wt[i] <= j)
                      incl = val[i] + dp[i + 1][j - wt[i]];
                      
                  //dont take current item
                  int excl = dp[i + 1][j];
                  
                  //return max
                  dp[i][j] = max(incl, excl);
              }
          }
          
          return dp[0][W];
      }
      
      int solveMem(int idx, int maxWt, vector<int> &val, vector<int> &wt, vector<vector<int>> &dp) {
          //base cases: no more items to carry
          if(idx >= val.size())
              return 0;
              
          if(dp[idx][maxWt] != -1)
              return dp[idx][maxWt];
              
          //take current item if it fits
          int incl = 0;
          if(wt[idx] <= maxWt)
              incl = val[idx] + solveMem(idx + 1, maxWt - wt[idx], val, wt, dp);
              
          //dont take current item
          int excl = solveMem(idx + 1, maxWt, val, wt, dp);
          
          //return max
          return dp[idx][maxWt] = max(incl, excl);
      }
      
      
      int solveRec(int idx, int maxWt, vector<int> &val, vector<int> &wt) {
          //base cases: no more items to carry
          if(idx >= val.size())
              return 0;
              
          //take current item if it fits
          int incl = 0;
          //check if the current item can be included in the knapsack
          if(wt[idx] <= maxWt)
            incl = val[idx] + solveRec(idx + 1, maxWt - wt[idx], val, wt);
              
          //dont take current item
          int excl = solveRec(idx + 1, maxWt, val, wt);
          
          //return max
          return max(incl, excl);
      }
  };