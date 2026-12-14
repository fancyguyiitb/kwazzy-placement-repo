#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    int solveRec(int idx, int product,
                 vector<int>& nums, int k) {

        if(idx == nums.size())
            return 1; //count the empty subsequence as well
        int exclude = solveRec(idx + 1, product, nums, k);
        int include = 0;
        if(product * nums[idx] < k) {
            include = solveRec(idx + 1, product * nums[idx], nums, k);
        }
        return include + exclude;
    }

    int solveMem(int idx, int product,
                 vector<int>& nums, int k,
                 vector<vector<int>>& dp) {

        if (idx == nums.size())
            return 1;

        if (dp[idx][product] != -1)
            return dp[idx][product];

        int exclude = solveMem(idx + 1,
                               product,
                               nums, k, dp);

        int include = 0;

        if (product * nums[idx] < k) {
            include = solveMem(idx + 1,
                               product * nums[idx],
                               nums, k, dp);
        }

        return dp[idx][product] = include + exclude;
    }

    int countSubsequences(vector<int>& nums, int k) {

        if (k <= 1)
            return 0;

        int n = nums.size();

        vector<vector<int>> dp(
            n + 1,
            vector<int>(k, 1)
        );

        for (int i = n - 1; i >= 0; i--) {

            for (int product = 0; product < k; product++) {

                // Exclude current element
                int exclude = dp[i + 1][product];

                int include = 0;

                if (product * nums[i] < k) {
                    include = dp[i + 1]
                                  [product * nums[i]];
                }

                dp[i][product] = include + exclude;
            }
        }

        // Remove empty subsequence
        return dp[0][1] - 1;
    }

    int countSubsequences(vector<int>& nums, int k) {

        if (k <= 1)
            return 0;

        int n = nums.size();

        vector<int> next(k, 1);
        vector<int> curr(k, 0);

        for (int i = n - 1; i >= 0; i--) {

            for (int product = 0; product < k; product++) {

                // Exclude current element
                int exclude = next[product];

                int include = 0;

                if (product * nums[i] < k) {
                    include = next[product * nums[i]];
                }

                curr[product] = include + exclude;
            }

            next = curr;
        }

        // Remove empty subsequence
        return next[1] - 1;
    }

    int countSubsequences(vector<int>& nums, int k) {

        if (k <= 1)
            return 0;

        vector<vector<int>> dp(
            n, vector<int>(k, -1)
        );

        // Subtract 1 to exclude empty subsequence
        return solveRec(0, 1, nums, k) - 1;
    }
};