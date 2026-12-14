#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int removals(vector<int>& arr, int k) {
        //sort the array and find the minimum number of elements to remove such that the difference between the maximum and minimum element is less than or equal to k
        // Sorting is what makes a sliding window valid here: once sorted, any set of retained
        // elements whose max-min <= k can always be replaced by the contiguous sorted range between
        // its min and max without losing any elements (everything in between also satisfies the
        // width constraint) — so the optimal kept set is always a contiguous window post-sort.
        sort(arr.begin(), arr.end());
        int n = arr.size();

        //find longest subarray such that the difference between the maximum and minimum element is less than or equal to k
        int left = 0;
        int maxWindowSize = 0;
        for(int right = 0; right < n; right++) {
            // shrink from the left until the window [left, right] satisfies max-min <= k again;
            // since arr is sorted, arr[right] is the window's max and arr[left] is its min
            while (arr[right] - arr[left] > k) {
                left++;
            }

            maxWindowSize = max(maxWindowSize, right - left + 1);
        }

        // keep the largest valid window, remove everything else
        return n - maxWindowSize;
    }
};
