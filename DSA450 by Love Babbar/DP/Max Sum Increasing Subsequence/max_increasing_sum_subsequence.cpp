class Solution {
  public:
    int maxSumIS(vector<int>& arr) {
        // int maxSum = 0;
        // int n = arr.size();
        // vector<vector<int>> dp(n, vector<int>(n + 1, -1));
        return solveSpaceOptimised(arr);
    }
    
    int solveSpaceOptimised(vector<int> &arr) {
        int maxSum = 0;
        int n = arr.size();
        
        //curr store the current row and next store the next row of dp array
        vector<int> curr(n + 1, 0);
        vector<int> next(n + 1, 0);
        
        for(int idx = n - 1; idx >= 0; idx--) {
            
            for(int prevIndex = n-1; prevIndex >= -1; prevIndex--) {
                
                //take current element, if it is first or greater than element at prevIndex
                int incl = 0;
                if(prevIndex == -1 || arr[prevIndex] < arr[idx])
                    //only for dp array we use prevIndex + 1, to compensate for -1 index
                    incl = arr[idx] + next[idx + 1];
                    
                //dont include current element
                int excl = next[prevIndex + 1];
                
                int currAns = max(incl, excl);
                
                curr[prevIndex + 1] = currAns;
                
                maxSum = max(maxSum, currAns);
                
            }
            
            next = curr;
            
        }
        
        return maxSum;
    }
    
    int solveTab(vector<int> &arr) {
        int maxSum = 0;
        int n = arr.size();
        //dp[idx][prevIndex + 1] = max sum increasing subsequence from idx to n-1 with prevIndex as previous index
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, -1));
        
        for(int idx = n - 1; idx >= 0; idx--) {
            
            for(int prevIndex = n-1; prevIndex >= -1; prevIndex--) {
                
                //take current element, if it is first or greater than element at prevIndex
                int incl = 0;
                if(prevIndex == -1 || arr[prevIndex] < arr[idx])
                    //only for dp array we use prevIndex + 1, to compensate for -1 index
                    incl = arr[idx] + dp[idx + 1][idx + 1];
                    
                //dont include current element
                int excl = dp[idx + 1][prevIndex + 1];
                
                int curr = max(incl, excl);
                
                dp[idx][prevIndex + 1] = curr;
                
                maxSum = max(maxSum, curr);
                
            }
            
        }
        
        return maxSum;
    }
    
    int solveMem(int idx, vector<int> &arr, int prevIndex, int &maxSum, vector<vector<int>> &dp) {
        //base case
        if(idx >= arr.size())
            return 0;
            
        if(dp[idx][prevIndex + 1] != -1)
            return dp[idx][prevIndex + 1];
            
        //take current element, if it is first or greater than element at prevIndex
        int incl = 0;
        if(prevIndex == -1 || arr[prevIndex] < arr[idx])
            incl = arr[idx] + solveMem(idx + 1, arr, idx, maxSum, dp);
            
        //dont include current element
        int excl = solveMem(idx + 1, arr, prevIndex, maxSum, dp);
        
        int curr = max(incl, excl);
        
        dp[idx][prevIndex + 1] = curr;
        
        maxSum = max(maxSum, curr);
        
        return curr;
    }
    
    int solveRec(int idx, vector<int> &arr, int prevIndex, int &maxSum) {
        //base case
        if(idx >= arr.size())
            return 0;
            
        //take current element, if it is first or greater than element at prevIndex
        int incl = 0;
        if(prevIndex == -1 || arr[prevIndex] < arr[idx])
            incl = arr[idx] + solveRec(idx + 1, arr, idx, maxSum);
            
        //dont include current element
        int excl = solveRec(idx + 1, arr, prevIndex, maxSum);
        
        int curr = max(incl, excl);
        
        maxSum = max(maxSum, curr);
        
        return curr;
    }
};