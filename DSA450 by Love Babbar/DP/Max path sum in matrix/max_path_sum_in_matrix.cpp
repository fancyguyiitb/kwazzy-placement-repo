class Solution {
  public:
    int maximumPath(vector<vector<int>>& mat) {
        // int n = mat.size();
        int m = mat[0].size();

        // dp[row][col] =
        // maximum path sum starting from (row,col)
        // and ending somewhere in the last row

        // vector<vector<int>> dp(n, vector<int>(m, -1));

        int maxPathSum = 0;

        // Start from every column in the first row
        for(int col = 0; col < m; col++) {
            maxPathSum = max(maxPathSum, solveSpaceOptimised(0, col, mat));
        }

        return maxPathSum;
    }

    int solveSpaceOptimised(int row, int col, vector<vector<int>>& mat) {
        int n = mat.size();
        int m = mat[0].size();

        // dp[row][col] =
        // maximum path sum starting from (row,col)
        // and ending somewhere in the last row

        vector<int> next(m + 1, 0), curr(m + 1, 0);

        //row traversal from bottom to top, as we are calculating the maximum path sum starting from (row,col) and ending somewhere in the last row
        for(int row = n - 1; row >= 0; row--) {
            //column traversal from left to right, as we are calculating the maximum path sum starting from (row,col) and ending somewhere in the last row
            for(int col = 0; col < m; col++) {
                // Last row: path ends here, so the maximum path sum is the value of the cell itself
                if(row == n - 1) {
                    curr[col] = mat[row][col];
                    //dont process further, as we have reached the last row
                    continue;
                }

                //we can only go diagonally down/up or straight down, 
                //so we dont need a visited array, as we will never visit the same cell again in the same path

                //move diagonally to the left
                int leftDiag = 0;
                if(isValid(row + 1, col - 1, n, m))
                    leftDiag = next[col - 1];

                //move directly down
                int down = 0;
                if(isValid(row + 1, col, n, m))
                    down = next[col];

                //move diagonally to the right
                int rightDiag = 0;
                if(isValid(row + 1, col + 1, n, m))
                    rightDiag = next[col + 1];

                curr[col] = mat[row][col] + max({leftDiag, rightDiag, down});
            }
            next = curr;
        }
        return next[col];
    }

    int solveTab(int row, int col, vector<vector<int>>& mat) {
        int n = mat.size();
        int m = mat[0].size();

        // dp[row][col] =
        // maximum path sum starting from (row,col)
        // and ending somewhere in the last row

        vector<vector<int>> dp(n, vector<int>(m, 0));

        //row traversal from bottom to top, as we are calculating the maximum path sum starting from (row,col) and ending somewhere in the last row
        for(int row = n - 1; row >= 0; row--) {
            //column traversal from left to right, as we are calculating the maximum path sum starting from (row,col) and ending somewhere in the last row
            for(int col = 0; col < m; col++) {
                // Last row: path ends here, so the maximum path sum is the value of the cell itself
                if(row == n-1) {
                    dp[row][col] = mat[row][col];
                    //dont process further, as we have reached the last row
                    continue;
                }

                //we can only go diagonally down/up or straight down, 
                //so we dont need a visited array, as we will never visit the same cell again in the same path

                //move diagonally to the left
                int leftDiag = 0;
                if(isValid(row + 1, col - 1, n, m))
                    leftDiag = dp[row + 1][col - 1];

                //move directly down
                int down = 0;
                if(isValid(row + 1, col, n, m))
                    down = dp[row + 1][col];

                //move diagonally to the right
                int rightDiag = 0;
                if(isValid(row + 1, col + 1, n, m))
                    rightDiag = dp[row + 1][col + 1];

                dp[row][col] = mat[row][col] + max({leftDiag, rightDiag, down});
            }
        }
        return dp[row][col];
    }

    int solveMem(int row, int col, vector<vector<int>>& mat, int n, int m, vector<vector<int>> &dp) {
        // Last row: path ends here
        if(row == n - 1) {
            return mat[row][col];
        }

        if(dp[row][col] != -1)
            return dp[row][col];

        //we can only go diagonally down/up or straight down, so we dont need a visited array, as we will never visit the same cell again in the same path

        //move diagonally to the left
        int leftDiag = 0;
        if(isValid(row + 1, col - 1, n, m))
            leftDiag = solveMem(row + 1, col - 1, mat, n, m, dp);

        //move directly down
        int down = 0;
        if(isValid(row + 1, col, n, m))
            down = solveMem(row + 1, col, mat, n, m, dp);

        //move diagonally to the right
        int rightDiag = 0;
        if(isValid(row + 1, col + 1, n, m))
            rightDiag = solveMem(row + 1, col + 1, mat, n, m, dp);

        return dp[row][col] = mat[row][col] + max({leftDiag, rightDiag, down});
    }

    int solveRec(int row, int col, int currSum, vector<vector<int>>& mat, int &maxSum, int n, int m) {
        //base case: if we reach the last column, just return value of current cell
        if(row == n - 1) {
            return mat[row][col];
        }

        //we can only go diagonally down/up or straight down, so we dont need a visited array, as we will never visit the same cell again in the same path

        //calculate answers for all 3 valid drections

        //move diagonally to the left
        int leftAns = 0;
        if(isValid(row + 1, col - 1, n, m))
            leftAns = solveRec(row + 1, col - 1, currSum, mat, maxSum, n, m);

        //move directly down
        int downAns = 0;
        if(isValid(row + 1, col, n, m))
            downAns = solveRec(row + 1, col, currSum, mat, maxSum, n, m);

        //move diagonally to the right
        int rightAns = 0;
        if(isValid(row + 1, col + 1, n, m))
            rightAns = solveRec(row + 1, col + 1, currSum, mat, maxSum, n, m);

        //return current node value + max of all three possibilities
        return mat[row][col] + max({
            leftAns,
            downAns,
            rightAns
        });
    }

    bool isValid(int newRow, int newCol, int n, int m) {
        return newRow >= 0 && newRow < n && newCol >= 0 && newCol < m;
    }
};