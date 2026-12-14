#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countSubsequences(vector<int>& arr, long long k) {
        int n = arr.size();

        // if k <= 1, no non-empty subsequence (min product achievable is arr[i] >= 1) can ever be < k
        if (k <= 1) return 0;
        // dp[idx][product] caches the answer for state (idx, product); product is always kept < k
        // before being used as an index here, so it safely fits in a [n][k] table
        vector<vector<int>> dp(n, vector<int>(k, -1));
        // start with product = 1 (multiplicative identity, i.e. nothing picked yet)
        return solveMem(0, 1LL, arr, n, k, dp);
    }

    int solveMem(int idx, long long product,
                 vector<int>& arr, int n, long long k, vector<vector<int>>& dp) {
        // ran out of elements, or the running product already hit/exceeded k -> no further valid
        // subsequence can be built from here
        if(idx == n || product >= k)
            return 0;

        if(dp[idx][product] != -1)
            return dp[idx][product];

        int include = 0;
        // avoid multiplication overflow: `product * arr[idx] < k` <=> `product <= (k - 1) / arr[idx]`
        // for positive integers, computed via integer division instead of the (possibly overflowing)
        // multiplication. NOTE: the naive `product < k / arr[idx]` is NOT equivalent — e.g. k=5,
        // arr[idx]=4, product=1 gives 1 < 5/4 (=1) => false, wrongly rejecting 1*4=4 < 5.
        if(product <= (k - 1) / arr[idx])
        {
            long long newProduct = product * arr[idx];

            // Count the subsequence containing arr[idx] alone
            // plus all valid extensions of it.
            include = 1 + solveMem(
                idx + 1, newProduct, arr, n, k, dp
            );
        }
        // skip arr[idx] entirely; product stays unchanged
        int exclude = solveMem(
            idx + 1, product, arr, n, k, dp
        );

        return dp[idx][product] = include + exclude;
    }

    int solveRec(int idx, long long product,
                 vector<int>& arr, int n, long long k) {

        if (idx == n || product >= k)
            return 0;

        int include = 0;

        // Avoid multiplication overflow (see solveMem for why `<=` and `k - 1` are required here)
        if (product <= (k - 1) / arr[idx]) {
            long long newProduct = product * arr[idx];

            // Count the subsequence containing arr[idx] alone
            // plus all valid extensions of it.
            include = 1 + solveRec(
                idx + 1, newProduct, arr, n, k
            );
        }

        int exclude = solveRec(
            idx + 1, product, arr, n, k
        );

        return include + exclude;
    }
};