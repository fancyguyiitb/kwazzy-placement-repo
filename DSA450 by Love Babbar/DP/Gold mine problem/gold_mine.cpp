#include <bits/stdc++.h>
class Solution {
  public:
    int maxGold(vector<vector<int>>& mat) {
        int n = mat.size();
        int m = mat[0].size();
        // int maxGold = INT_MIN;

        // vector<vector<int>> dp(n, vector<int>(m, -1));
        //start from each row in first column and find the maximum gold we can collect
        
        //calculate max gold we can get sarting from every cell i, j then rreturn the maximum of all the cells in first column
        return solveTab(mat, n, m);
    }

    int solveSpaceOptimisation(vector<vector<int>> &mat, int n, int m) {
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        vector<int> curr(n + 1, 0);
        vector<int> next(n + 1, 0);

        for(int j = m - 1; j >= 0; j--) {

            for(int i = 0; i < n; i++) {

                int upRight = (i > 0) ? next[i - 1] : 0;
                int right = next[i];
                int downRight = (i < n - 1) ? next[i + 1] : 0;

                curr[i] = mat[i][j] + max(upRight, max(right, downRight));
            }

            next = curr;
        }
        
        return *max_element(next.begin(), next.end());
    }

    int solveTab(vector<vector<int>> &mat, int n, int m) {
        //create a dp table to store the maximum gold we can collect starting from each cell i, j
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        //So while calculating dp[i][j], dp[i-1][j+1] may not have been calculated yet.
        //the column loop needs to be the outer loop as all entries depend on the previous column
        for(int j = m - 1; j >= 0; j--) {
            for(int i = 0; i < n; i++) {
                int gold = mat[i][j];

                // Calculate the maximum gold we can collect from the three possible directions
                int upRight = (i - 1 >= 0 && j + 1 < m) ? dp[i - 1][j + 1] : 0;
                int right = (j + 1 < m) ? dp[i][j + 1] : 0;
                int downRight = (i + 1 < n && j + 1 < m) ? dp[i + 1][j + 1] : 0;

                dp[i][j] = gold + max(upRight, max(right, downRight));
            }
        }

        //retunr the max value from the first column of the dp table
        int maxGold = 0;
        for(int i = 0; i < n; i++) {
            maxGold = max(maxGold, dp[i][0]);
        }
        return maxGold;
    }

    int solveMem(vector<vector<int>>& mat, int i, int j, int n, int m, vector<vector<int>> &dp) {
        //base case
        if(i < 0 || i >= n || j < 0 || j >= m)
            return 0;

        int gold = mat[i][j];

        if(dp[i][j] != -1)
            return dp[i][j];

        int upRight = solveMem(mat, i-1, j+1, n, m, dp);
        int right = solveMem(mat, i, j+1, n, m, dp);
        int downRight = solveMem(mat, i+1, j+1, n, m, dp);

        return dp[i][j] = gold + max(upRight, max(right, downRight));
    }

    int solveRec(vector<vector<int>>& mat, int i, int j, int n, int m) {
        //base case: if we are out of bounds, return 0
        if(i < 0 || i >= n || j < 0 || j >= m)
            return 0;

        //get the gold in the current cell
        int gold = mat[i][j];

        //check diagonally up towards right, right and diagonally down towards right
        int upRight = solveRec(mat, i - 1, j + 1, n, m);
        int right = solveRec(mat, i, j + 1, n, m);
        int downRight = solveRec(mat, i + 1, j + 1, n, m);

        return gold + max(upRight, max(right, downRight));
    }
};