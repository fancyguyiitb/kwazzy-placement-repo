#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Sliding window: relies on array elements being non-negative, which guarantees that growing
    // the window (right++) never decreases `sum` and shrinking it (left++) never increases it —
    // that monotonicity is what makes "shrink from the left as long as we're still over x" valid
    // without ever needing to re-examine a wider window once a narrower one has already worked.
    int smallestSubWithSum(int x, vector<int>& arr) {
        int left = 0, sum = 0, minLength = INT_MAX;

        for(int right = 0; right < arr.size(); right++) {
            sum += arr[right];

            // shrink from the left while the window sum stays > x, recording the window size at
            // each valid (still > x) point before removing the leftmost element and trying to shrink
            // further — this greedily finds the smallest valid window ending at (or before) `right`
            while(sum > x) {
                minLength = min(minLength, right - left + 1);
                sum -= arr[left];
                left++;
            }
        }
        return minLength == INT_MAX ? 0 : minLength; //0 if no subarray's sum ever exceeded x
    }
};