#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // count subarrays whose sum is exactly 0
    int findSubarray(vector<int> &arr) {
        return findSubarraySumK(arr, 0);
    }

    // Prefix sum + hash map: a subarray sums to k exactly when some earlier prefix sum equals
    // (currentPrefixSum - k). freq[0]=1 seeds the "empty prefix" so a subarray starting at index 0
    // is correctly counted when its own prefix sum equals k.
    int findSubarraySumK(vector<int> &arr, int k) {
        unordered_map<int, int> freq;
        freq[0] = 1; // Initialize the frequency of sum 0 to 1

        int prefixSum = 0, count = 0;
        for(int i = 0; i < arr.size(); i++) {
            prefixSum += arr[i];

            int rem = prefixSum - k; //find the remaining sum needed to reach k

            count += freq[rem]; // Add the frequency of the remaining sum to the count

            // record AFTER counting, not before — this is what keeps the current index from being
            // matched against itself, while still counting every valid earlier prefix
            freq[prefixSum]++; // Increment the frequency of the current prefix sum
        }

        return count; // Return the total count of subarrays with sum k
    }
};