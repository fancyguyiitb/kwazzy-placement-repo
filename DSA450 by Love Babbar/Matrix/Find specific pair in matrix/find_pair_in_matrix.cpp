#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Maximize mat[c][d] - mat[a][b] subject to c > a and d > b — i.e. find the best "bottom-right
    // partner cell" for each top-left cell. maxMat[i][j] is precomputed to hold the maximum value
    // anywhere in the submatrix from (i,j) to (n-1,n-1), so that for any candidate (a,b), the best
    // possible (c,d) with c>a, d>b is looked up in O(1) as maxMat[a+1][b+1].
    int findMaxValue(vector<vector<int>>& mat) {
        int n = mat.size();
        //construct the max matrix
        vector<vector<int>> maxMat(n, vector<int>(n));
        //initialise the bottom right cell!
        maxMat[n-1][n-1] = mat[n-1][n-1];

        //construct last column: maxMat[i][n-1] = max value at or below row i, in the last column
        for(int i = n - 2; i >= 0; i--)
            maxMat[i][n - 1] = max(
                                mat[i][n-1],
                                maxMat[i + 1][n-1]
                                );

        //construct last row: maxMat[n-1][j] = max value at or right of column j, in the last row
        for(int j = n - 2; j >= 0; j--)
            maxMat[n-1][j] = max(
                                mat[n-1][j],
                                maxMat[n - 1][j + 1]
                                );

        //populate the rest of max matrix: maxMat[i][j] = max value in the submatrix from (i,j) to
        //(n-1,n-1); no need to also compare against maxMat[i+1][j+1] since that value is already
        //captured transitively through either maxMat[i+1][j] or maxMat[i][j+1]
        for(int i = n-2; i >= 0; i--) {
            for(int j = n-2; j >= 0; j--)
                maxMat[i][j] = max({
                                maxMat[i + 1][j],
                                maxMat[i][j + 1],
                                mat[i][j]
                                });
        }

        int ans = INT_MIN;

        // for every candidate top-left cell (i,j), the best strictly-below-and-right cell's value
        // is maxMat[i+1][j+1] (the max over the whole submatrix starting one row/col further in)
        for(int i = n-2; i >= 0; i--) {
            for(int j = n-2; j >= 0; j--)
                ans = max(
                        ans,
                        maxMat[i+1][j+1] - mat[i][j]
                        );
        }

        return ans;
    }
};