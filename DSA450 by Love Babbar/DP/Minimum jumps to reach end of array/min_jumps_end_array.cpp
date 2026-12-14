class Solution {
  public:
    int minJumps(vector<int>& arr) {
        // base case
        if(arr[0] == 0)
            return -1; //we cant go anywhere from the first index!
            
        // int n = arr.size();
        // //max jumps we can take is n-1
        // vector<int> dp(n, -1);
        
        int ans = solveTab(arr);
        
        return ans == INT_MAX ? -1 : ans;
    }

    //space optimisation is not possible here, as we need to check all the jumps from the current index, and we need to know the minimum jumps needed from all the indices we can jump to, so we need to store the minimum jumps needed from all the indices in a dp array, so we cant optimise space here

    int solveTab(vector<int> &arr) {
        int n = arr.size();
        vector<int> dp(n, INT_MAX);
        
        //base case: we are already at the last index, so no jumps needed, mark it as 0
        dp[n-1] = 0;
        //we now process from n-2 index to 0 index
        for(int idx = n - 2; idx >= 0; idx--) {
            for(int jump = 1; jump <= arr[idx]; jump++) {
                //make sure we dont go out of bounds, if we do, we cant jump to that index, so we dont process it
                if(idx + jump < n) {
                    //check for overflow
                    if(dp[idx + jump] != INT_MAX)
                        dp[idx] = min(dp[idx], 1 + dp[idx + jump]);
                }
            }
        }
        
        return dp[0];
    }
    
    int solveMem(int idx, vector<int> &arr, vector<int> &dp) {
        if(idx >= arr.size() - 1)
            return 0;
        
        if(dp[idx] != -1)
            return dp[idx];
            
        int ans = INT_MAX;
            
        
        for(int jump = 1; jump <= arr[idx]; jump++) {
            int jumps = solveMem(idx + jump, arr, dp);
            
            //overflow check
            if(jumps != INT_MAX)
                ans = min(ans, 1 + jumps);
        }
        
        return dp[idx] = ans;
    }
    
    int solveRec(int idx, vector<int> &arr) {
        //base case: idx goes out of bounds, or reaches end
        if(idx >= arr.size() - 1)
            return 0;
        
        int ans = INT_MAX;
        
        //from current index, try all possible jumps, minimum 1 jump, maximum arr[idx] jumps
        for(int jump = 1; jump <= arr[idx]; jump++) {
            //every size jump is counted as 1 jump!
            int temp = solveRec(idx + jump, arr);

            //check for overflow
            if(temp != INT_MAX)
                ans = min(ans, 1 + temp);
        }

        return ans;
    }
};
