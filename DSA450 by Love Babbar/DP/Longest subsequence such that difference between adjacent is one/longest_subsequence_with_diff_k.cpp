#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    int longestSubseq(vector<int>& arr) {
        // code here
        // k=1 fixed here: "adjacent" picked elements must differ by exactly 1. The helper below is
        // written generically for any k, in case it's reused for other adjacent-difference values.
        return countSubsequencesAdjDiffK(arr, 1);
    }

    int countSubsequencesAdjDiffK(vector<int>& arr, int k) {
        // int n = arr.size();
        // vector<vector<int>> dp(n, vector<int>(n + 1, -1));
        return solveTab(arr, k);
    }

    // Same state/transition shape as the classic LIS DP (see "Longest Increasing Subsequence"),
    // just swapping the "can I include this?" condition from arr[prevIdx] < arr[idx] to
    // abs(arr[idx] - arr[prevIndex]) == k. The condition needn't be monotonic for this pattern to
    // work — it only ever compares the current element against the single last-included element.
    int solveSpaceOpt(vector<int> &arr, int k) {
        int n = arr.size();

        vector<int> next(n + 1, 0), curr(n + 1, 0);

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int prevIndex = idx - 1; prevIndex >= -1; prevIndex--) {
                int incl = 0;
                // prevIndex == -1 means nothing picked yet, so arr[idx] can always start the subsequence
                if(prevIndex == -1 || abs(arr[idx] - arr[prevIndex]) == k)
                    incl = 1 + next[idx + 1];

                int excl = next[prevIndex + 1];

                curr[prevIndex + 1] = max(incl, excl);
            }
            next = curr;
        }
        return next[0];
    }

    // dp[idx][prevIndex+1] = longest valid subsequence achievable from index idx onward, given the
    // last included element was at prevIndex (shifted by +1 so prevIndex = -1 maps to column 0)
    int solveTab(vector<int> &arr, int k) {
        int n = arr.size();
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int prevIndex = idx - 1; prevIndex >= -1; prevIndex--) {
                int incl = 0;
                if(prevIndex == -1 || abs(arr[idx] - arr[prevIndex]) == k)
                    // including arr[idx] makes it the new "last picked", so the next state reads
                    // row idx+1 at column idx+1 (i.e. prevIndex = idx, shifted)
                    incl = 1 + dp[idx + 1][idx + 1];

                int excl = dp[idx + 1][prevIndex + 1];

                dp[idx][prevIndex + 1] = max(incl, excl);
            }
        }
        return dp[0][0];
    }

    int solveMem(int idx, int prevIndex, vector<int> &arr, int n, int k, vector<vector<int>> &dp) {
        if(idx >= n)
            return 0;

        if(dp[idx][prevIndex + 1] != -1)
            return dp[idx][prevIndex + 1];

        int incl = 0;
        if(prevIndex == -1 || abs(arr[idx] - arr[prevIndex]) == k)
            incl = 1 + solveMem(idx + 1, idx, arr, n, k, dp);

        int excl = solveMem(idx + 1, prevIndex, arr, n, k, dp);

        return dp[idx][prevIndex + 1] = max(incl, excl);
    }

    int solveRec(int idx, int prevIndex, vector<int> &arr, int n, int k) {
        if(idx >= n)
            return 0;

        int incl = 0;
        // include arr[idx] only if it's the first pick, or it differs from the last picked element
        // (arr[prevIndex]) by exactly k
        if(prevIndex == -1 || abs(arr[idx] - arr[prevIndex]) == k)
            incl = 1 + solveRec(idx + 1, idx, arr, n, k);

        // skip arr[idx]; the last picked element (prevIndex) stays unchanged
        int excl = solveRec(idx + 1, prevIndex, arr, n, k);

        return max(incl, excl);
    }
};