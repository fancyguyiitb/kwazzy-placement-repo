#include <bits/stdc++.h>
using namespace std;
class Solution{
    public:
        int lis(vector<int>& arr) {
            //since -1 is an invalid index, we use prevIndex + 1 in the dp array
            // int n = arr.size();
            // vector<vector<int>> dp(n, vector<int>(n + 1, -1));
            return solveTab(arr);
        }

        int solveSpaceOptimised(vector<int>& arr) {
            int n = arr.size();
            vector<int> next(n + 1, 0), curr(n + 1, 0);

            for(int idx = n - 1; idx >= 0; idx--) {
                for(int prevIdx = idx - 1; prevIdx >= -1; prevIdx--) {
                    int incl = 0;
                    if(prevIdx == -1 || arr[prevIdx] < arr[idx])
                        incl = 1 + next[idx + 1];

                    int excl = next[prevIdx + 1];

                    curr[prevIdx + 1] = max(incl, excl);
                }
                next = curr;
            }

            return next[0];
        }

        int solveTab(vector<int>& arr) {
            int n = arr.size();
            vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

            for(int idx = n - 1; idx >= 0; idx--) {
                for(int prevIdx = idx - 1; prevIdx >= -1; prevIdx--) {
                    int incl = 0;
                    if(prevIdx == -1 || arr[prevIdx] < arr[idx])
                        incl = 1 + dp[idx + 1][idx + 1];

                    int excl = dp[idx + 1][prevIdx + 1];

                    dp[idx][prevIdx + 1] = max(incl, excl);
                }
            }

            return dp[0][0];
        }

        int solveMem(int idx, int prevIdx, vector<int>& arr, vector<vector<int>> &dp) {
            if(idx >= arr.size())
                return 0;
            //
            if(dp[idx][prevIdx + 1] != -1)
                return dp[idx][prevIdx + 1];

            int incl = 0;
            //only for dp array we use prevIndex + 1
            if(prevIdx == -1 || arr[prevIdx] < arr[idx])
                incl = 1 + solveMem(idx + 1, idx, arr, dp);

            int excl = solveMem(idx + 1, prevIdx, arr, dp);

            return dp[idx][prevIdx + 1] = max(incl, excl);
        }

        int solveRec(int idx, int prevIdx, vector<int>& arr) {
            if(idx >= arr.size())
                return 0;

            // Take current element: must be either first element or greater than the last element we've pushed 
            int incl = 0;
            if(prevIdx == -1 || arr[prevIdx] < arr[idx])
                incl = 1 + solveRec(idx + 1, idx, arr);

            // Don't take current element
            int excl = solveRec(idx + 1, prevIdx, arr);

            return max(incl, excl);
        }
};

