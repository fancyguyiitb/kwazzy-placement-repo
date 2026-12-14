#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int maxSquare(vector<vector<int>>& mat) {
        // ans is only ever updated when a mat[i][j] == 1 cell is found (see solveSpaceOpt below), so
        // it must start at 0 (not INT_MIN) to correctly report "no square" for an all-zero matrix.
        int ans = INT_MIN;
        solveSpaceOpt(mat, ans);

        return ans == INT_MIN ? 0 : ans;
    }

    // dp[i][j] (rolling here as curr[j]/next[j]) = side length of the largest all-1s square whose
    // TOP-LEFT corner is at (i, j). It can only be as big as the smallest of the 3 squares that
    // could extend it by one row/column: the one starting one cell to the right, one cell down, and
    // one cell diagonally down-right — if any of those is smaller, this square is capped by it too.
    int solveSpaceOpt(vector<vector<int>>& mat, int &ans) {
        int n = mat.size();
        int m = mat[0].size();

        // next = row i+1 (already fully computed), curr = row i being filled; both padded with an
        // extra trailing 0 at index m to act as the "out of bounds" base case
        vector<int> next(m + 1, 0);
        vector<int> curr(m + 1, 0);

        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {

                // curr[j+1] was already computed this same pass (j decreases), so it's valid to read
                int right = curr[j + 1];
                int diagonal = next[j + 1];
                int down = next[j];

                if (mat[i][j] == 1) {
                    int side = 1 + min({right, diagonal, down});

                    ans = max(ans, side);
                    curr[j] = side;
                }
                else {
                    // a 0 cell can't be part of any square, so no square can have its top-left here
                    curr[j] = 0;
                }
            }

            next = curr;
        }

        return next[0];
    }

    int solveTab(vector<vector<int>>& mat, int &ans) {
        int n = mat.size();
        int m = mat[0].size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        for(int i = n-1; i >= 0; i--) {
            for(int j = m - 1; j >= 0; j--) {
                int right = dp[i][j + 1];
                int diagonal = dp[i + 1][j + 1];
                int down = dp[i + 1][j];

                if(mat[i][j] == 1) { //check if the current cell is 1, then only we can form a square
                    int side = 1 + min({right, diagonal, down});
                    ans = max(ans, side);
                    dp[i][j] = side;
                }
            }
        }

        return dp[0][0];
    }

    int solveMem(vector<vector<int>> &mat, int i, int j, int &ans, vector<vector<int>> &dp) {
        if(i >= mat.size() || j >= mat[0].size())
            return 0;

        if(dp[i][j] != -1)
            return dp[i][j];

        int right = solveMem(mat, i, j + 1, ans, dp);
        int diagonal = solveMem(mat, i + 1, j + 1, ans, dp);
        int down = solveMem(mat, i + 1, j, ans, dp);

        if(mat[i][j] == 1) { //check if the current cell is 1, then only we can form a square
            int side = 1 + min(right, min(diagonal, down)); //side will be 1 + minimum of right, diagonal and down because we can only form a square if all three are 1
            ans = max(ans, side);
            return dp[i][j] = side;
        } 
        return dp[i][j] = 0; //if the current cell is 0, then we cannot form a square
    }

    int solveRec(vector<vector<int>> &mat, int i, int j, int &ans) {
        if(i >= mat.size() || j >= mat[0].size())
            return 0;

        int right = solveRec(mat, i, j + 1, ans);
        int diagonal = solveRec(mat, i + 1, j + 1, ans);
        int down = solveRec(mat, i + 1, j, ans);

        if(mat[i][j] == 1) { //check if the current cell is 1, then only we can form a square
            int side = 1 + min(right, min(diagonal, down)); //side will be 1 + minimum of right, diagonal and down because we can only form a square if all three are 1
            ans = max(ans, side);
            return side;
        } 
        return 0; //if the current cell is 0, then we cannot form a square
    }
};