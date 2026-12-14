#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int maxValue(vector<int> &arr) {
        int n = arr.size();
        sort(arr.begin(), arr.end()); // Sort the array in ascending order
        long long sum = 0; // Use long long to avoid overflow

        for(int i = 0; i < n; i++) {
            sum += (long long)arr[i] * i; // Multiply each element by its index
        }

        return sum; // Return the maximum value of the permutation
    }
};