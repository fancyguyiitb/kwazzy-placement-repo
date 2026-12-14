class Solution {
  public:
    int maxSubarraySum(vector<int> &arr) {
        return solveRec(arr.size() - 1, arr);
    }
    // int solveMem(int idx, vector<>)
    // solveRec(idx) = maximum sum of a subarray ending exactly at idx
    int solveRec(int idx, vector<int> &arr) {
        if(idx == 0)
            return arr[0];

        //either extend the subarray ending at index - 1
        int extend = arr[idx] + solveRec(idx - 1, arr);
        //or start a new subarray from current index
        int startNew = arr[idx];

        return max(extend, startNew);

    }

    int maxSubarraySumKadane(vector<int> &arr) {
        //solving the question using kadane's algo
        int sum = 0;
        int maxSum = INT_MIN;
        
        for(int el : arr) {
            if(sum < 0)
                sum = 0;
                
            sum += el;
            
            maxSum = max(maxSum, sum);
        }
        
        return maxSum;
    }
};